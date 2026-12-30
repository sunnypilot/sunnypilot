#!/usr/bin/env python3
# ruff: noqa: E501 -- embedded HTML and JavaScript templates contain long lines.
"""Local pre-drive route/speed preview.

The backend owns all credentials.  The browser receives only route geometry, the profile arrays and a status string;
tokens and JWTs never cross the HTTP boundary.  Without routing credentials, custom endpoints use public OSM routing,
and route-way tags are fetched separately from Overpass.
"""
from __future__ import annotations

import json
import os
import http.client
import re
import sys
import threading
import time
import xml.etree.ElementTree as ET
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.error import HTTPError, URLError
from urllib.parse import parse_qs, urlencode, urlparse
from urllib.request import Request, urlopen

import numpy as np

from openpilot.common.constants import CV
from openpilot.selfdrive.navigation.route import cumulative_distance, local_meters
from openpilot.selfdrive.controls.lib.curve_speed import MAX_LAT_ACCEL
from openpilot.selfdrive.navigation.route_profile import (
  OSM_SOURCE, ROUTE_MAX_DECEL_MS2, ROUTE_MAX_JERK_MS3, OsmLiveLimit, build_route_speed_profile,
  parse_maxspeed_annotation,
)
from openpilot.selfdrive.navigation.resolver_projection import project_resolver_values
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.unlimited import UNLIMITED_MAP_KPH, UNLIMITED_TARGET_MS

FIXTURE_PATH = Path(__file__).resolve().parent / "tests" / "fixtures" / "route_fixture.json"
V21_FIXTURE_PATH = Path(__file__).resolve().parent / "tests" / "fixtures" / "route_fixture_v21.json"
KARLSRUHE_FIXTURE_PATH = Path(__file__).resolve().parent / "tests" / "fixtures" / "route_fixture_karlsruhe.json"
DEFAULT_POLICY = "map_data_only"
POLICIES = ("car_state_only", "map_data_only", "car_state_priority", "map_data_priority", "combined")
DEFAULT_CURVE_SPEED_FACTOR = 1.3
MIN_CURVE_SPEED_FACTOR = 0.1
MAX_CURVE_SPEED_FACTOR = 2.0
DEFAULT_CURVE_LOOKAHEAD_FACTOR = 1.0
MIN_CURVE_LOOKAHEAD_FACTOR = 0.5
MAX_CURVE_LOOKAHEAD_FACTOR = 2.0
DEFAULT_CURVE_PREVIEW_DELAY_S = 3.6
MAX_CURVE_PREVIEW_DELAY_S = 8.0
OSM_WAY_CACHE_TTL_S = 300.0
OSM_WAY_FAILURE_CACHE_TTL_S = 60.0
OVERPASS_ENDPOINTS = (
  "https://overpass-api.de/api/interpreter",
  "https://overpass.kumi.systems/api/interpreter",
  "https://overpass.private.coffee/api/interpreter",
)
_OSM_WAY_CACHE: dict[bytes, tuple[float, list[dict], str]] = {}
_OSM_WAY_CACHE_LOCK = threading.Lock()


class PreviewError(RuntimeError):
  pass


def preview_defaults() -> dict:
  """Read the resolver settings when this preview runs on a device; use declared defaults on a PC."""
  defaults = {"lookahead_down": 1.0, "lookahead_up": 2.5, "offset_kph": 0.0,
              "offset_percent": 0.0, "curve_speed_factor": DEFAULT_CURVE_SPEED_FACTOR,
              "curve_lookahead_factor": DEFAULT_CURVE_LOOKAHEAD_FACTOR,
              "curve_preview_delay_s": DEFAULT_CURVE_PREVIEW_DELAY_S,
              "policy": DEFAULT_POLICY, "speed_limits_enabled": True,
              "source": "preview defaults", "offset_note": ""}
  try:
    from openpilot.common.params import Params
    params = Params()
    on_device = bool(params.get("DongleId"))

    def param_text(key: str) -> str:
      value = params.get(key, return_default=True)
      return value.decode() if isinstance(value, bytes) else str(value)

    defaults["lookahead_down"] = int(param_text("SpeedLimitLookaheadFactorDown")) / 100.0
    defaults["lookahead_up"] = int(param_text("SpeedLimitLookaheadFactorUp")) / 100.0
    if on_device:
      try:
        policy_index = int(param_text("SpeedLimitPolicy"))
        if 0 <= policy_index < len(POLICIES):
          defaults["policy"] = POLICIES[policy_index]
      except (TypeError, ValueError):
        pass
      try:
        speed_limit_mode = int(param_text("SpeedLimitMode"))
        defaults["speed_limits_enabled"] = speed_limit_mode in (3, 4)  # Assist or Auto.
      except (TypeError, ValueError):
        pass
    try:
      factor_value = float(param_text("RouteCurveSpeedFactor"))
      if factor_value > 2.0:  # tolerate values written by the old incorrectly scaled control
        factor_value /= 100.0
      defaults["curve_speed_factor"] = float(np.clip(factor_value, MIN_CURVE_SPEED_FACTOR, MAX_CURVE_SPEED_FACTOR))
    except Exception:  # old native Params registries don't know the route curve setting
      pass
    try:
      defaults["curve_lookahead_factor"] = float(np.clip(
        float(param_text("RouteCurveLookaheadFactor")) / 100.0,
        MIN_CURVE_LOOKAHEAD_FACTOR, MAX_CURVE_LOOKAHEAD_FACTOR))
    except Exception:  # old native Params registries don't know the curve lookahead setting
      pass
    try:
      defaults["curve_preview_delay_s"] = float(np.clip(
        float(param_text("RouteCurvePreviewDelay")) / 10.0, 0.0, MAX_CURVE_PREVIEW_DELAY_S))
    except Exception:  # old native Params registries don't know the curve preview distance setting
      pass
    offset_type = int(param_text("SpeedLimitOffsetType"))
    offset_value = float(param_text("SpeedLimitValueOffset"))
    if offset_type == 1:  # fixed offset
      defaults["offset_kph"] = offset_value if params.get_bool("IsMetric") else offset_value * 1.609344
    elif offset_type == 2:
      defaults["offset_percent"] = offset_value
      defaults["offset_note"] = "Device percentage offset is applied per route limit."
    defaults["source"] = "device settings" if on_device else "preview defaults"
  except Exception:
    pass
  return defaults


def load_fixture(path: str | Path | None = None) -> dict:
  fixture_path = Path(path) if path is not None else FIXTURE_PATH
  with open(fixture_path, encoding="utf-8") as fixture_file:
    return json.load(fixture_file)


def preview_scenarios() -> list[dict]:
  scenarios = []
  for scenario_id, path in (("v21-exit", V21_FIXTURE_PATH), ("urban-curves", FIXTURE_PATH),
                            ("karlsruhe-ramp", KARLSRUHE_FIXTURE_PATH)):
    fixture = load_fixture(path)
    scenarios.append({"id": scenario_id, "name": fixture["name"], "description": fixture.get("description", ""),
                      "start": fixture["start"], "end": fixture["end"]})
  return scenarios


def _close(a: float, b: float, tolerance: float = 1e-5) -> bool:
  return abs(float(a) - float(b)) <= tolerance


def fixture_matches(fixture: dict, start: dict, end: dict) -> bool:
  return (_close(fixture["start"]["latitude"], start["latitude"]) and
          _close(fixture["start"]["longitude"], start["longitude"]) and
          _close(fixture["end"]["latitude"], end["latitude"]) and
          _close(fixture["end"]["longitude"], end["longitude"]))


def route_from_fixture(fixture: dict) -> tuple[np.ndarray, dict | None]:
  coordinates = np.asarray(fixture["coordinates"], dtype=np.float64)
  return coordinates, fixture.get("mapbox_annotation")


def _route_credentials() -> tuple[str | None, str | None, str]:
  """Return (host, token, source) without exposing either value to callers that serialize responses."""
  if os.environ.get("MAPBOX_TOKEN"):
    return "https://api.mapbox.com", os.environ["MAPBOX_TOKEN"], "mapbox"
  try:
    # Imported lazily: the fixture path must work on a PC that has no built cereal/msgq modules.
    from openpilot.common.api import API_HOST, Api
    from openpilot.common.params import Params
    dongle_id = Params().get("DongleId")
    if dongle_id:
      return API_HOST.rstrip("/") + "/v1/nav", Api(dongle_id).get_token(), "comma"
  except Exception:  # a missing device token is an expected preview state
    pass
  return None, None, "none"


def fetch_route(start: dict, end: dict, timeout: float = 10.0) -> tuple[np.ndarray, dict | None, str]:
  """Fetch a route in the backend, preferring configured Mapbox and falling back to public OSM routing."""
  host, token, source = _route_credentials()
  coordinates = f"{start['longitude']},{start['latitude']};{end['longitude']},{end['latitude']}"
  if host is None or token is None:
    query = urlencode({"geometries": "geojson", "overview": "full", "steps": "false", "alternatives": "false"})
    url = f"https://routing.openstreetmap.de/routed-car/route/v1/driving/{coordinates}?{query}"
    source = "OpenStreetMap routing"
  else:
    params = {
      "access_token": token,
      "geometries": "geojson",
      "overview": "full",
      "steps": "true",
      "alternatives": "false",
      "annotations": "maxspeed,distance",
    }
    url = f"{host}/directions/v5/mapbox/driving-traffic/{coordinates}?{urlencode(params)}"
  try:
    request = Request(url, headers={"User-Agent": "sunnypilot-route-preview/1.0"})
    with urlopen(request, timeout=timeout) as response:
      payload = json.load(response)
  except (HTTPError, URLError, TimeoutError, ValueError, OSError, http.client.HTTPException) as exc:
    # Never include the request URL: it may carry a Mapbox token.
    raise PreviewError(f"Route service unavailable ({type(exc).__name__}).") from exc
  routes = payload.get("routes") or []
  if not routes:
    raise PreviewError("Route service returned no route.")
  if source == "OpenStreetMap routing":
    points = routes[0].get("geometry", {}).get("coordinates", [])
    return np.asarray(points, dtype=np.float64).reshape((-1, 2)), None, f"live {source} route"
  leg = routes[0]["legs"][0]
  points = [point for step in leg.get("steps", []) for point in step["geometry"]["coordinates"]]
  return np.asarray(points, dtype=np.float64).reshape((-1, 2)), leg.get("annotation"), f"live {source} route"


def _osm_speed_kph(value: str | None) -> float | None:
  if not value:
    return None
  match = re.fullmatch(r"\s*(\d+(?:\.\d+)?)\s*(mph|km/?h|kph)?\s*", value.strip(), re.IGNORECASE)
  if match is None:
    return None
  speed = float(match.group(1))
  return speed * 1.609344 if (match.group(2) or "").lower() == "mph" else speed


def _mapd_osm_speed_kph(way: dict) -> float | None:
  """Convert OSM tags to mapd's numeric representation, including maxspeed=none."""
  if (way.get("maxspeed_tag") or "").strip().lower() == "none":
    return UNLIMITED_MAP_KPH
  return way.get("maxspeed_kph")


def match_osm_ways_to_route(route: np.ndarray, elements: list[dict], max_distance_m: float = 10.0) -> list[dict]:
  """Project route samples onto nearby OSM highway segments and return ordered way intervals."""
  points = np.asarray(route, dtype=np.float64).reshape((-1, 2))
  route_distances = cumulative_distance(points)
  length = float(route_distances[-1]) if len(route_distances) else 0.0
  if len(points) < 2 or length <= 0.0:
    return []

  sample_distances = np.arange(0.0, length, 5.0, dtype=np.float64)
  sample_distances = np.r_[sample_distances, length]
  sample_points = np.column_stack((np.interp(sample_distances, route_distances, points[:, 0]),
                                   np.interp(sample_distances, route_distances, points[:, 1])))
  segment_index = np.minimum(np.searchsorted(route_distances, sample_distances, side="right") - 1, len(points) - 2)
  route_vectors = points[segment_index + 1] - points[segment_index]
  route_vectors[:, 0] *= np.cos(np.radians(sample_points[:, 1]))
  route_norms = np.linalg.norm(route_vectors, axis=1)
  route_vectors /= np.maximum(route_norms[:, None], 1e-12)

  ways = []
  starts, ends, way_indices = [], [], []
  origin = points[0]
  for element in elements:
    tags = element.get("tags", {})
    geometry = element.get("geometry") or []
    if not tags.get("highway") or len(geometry) < 2:
      continue
    coords = np.asarray([[node["lon"], node["lat"]] for node in geometry], dtype=np.float64)
    local = local_meters(coords, origin)
    way_index = len(ways)
    ways.append(element)
    starts.extend(local[:-1])
    ends.extend(local[1:])
    way_indices.extend([way_index] * (len(local) - 1))
  if not starts:
    return []

  starts = np.asarray(starts, dtype=np.float64)
  ends = np.asarray(ends, dtype=np.float64)
  segments = ends - starts
  segment_norm = np.linalg.norm(segments, axis=1)
  unit_segments = segments / np.maximum(segment_norm[:, None], 1e-12)
  way_indices = np.asarray(way_indices, dtype=np.int64)
  local_samples = local_meters(sample_points, origin)
  matched = np.full(len(sample_distances), -1, dtype=np.int64)
  matched_segments = np.full(len(sample_distances), -1, dtype=np.int64)
  for i, sample in enumerate(local_samples):
    relative = sample - starts
    fraction = np.clip(np.sum(relative * segments, axis=1) / np.maximum(segment_norm ** 2, 1e-12), 0.0, 1.0)
    lateral = np.linalg.norm(starts + fraction[:, None] * segments - sample, axis=1)
    # Prefer the road whose shape follows the routed geometry. A small distance-only
    # bias can otherwise jump across a junction to a nearby motorway or frontage road.
    alignment = 1.0 - np.abs(unit_segments @ route_vectors[i])
    score = lateral + alignment * 20.0
    best = int(np.argmin(score))
    if lateral[best] <= max_distance_m:
      matched[i] = way_indices[best]
      matched_segments[i] = best

  out = []
  run_start = 0
  while run_start < len(matched):
    way_index = matched[run_start]
    run_end = run_start + 1
    while run_end < len(matched) and matched[run_end] == way_index:
      run_end += 1
    if way_index >= 0:
      tags = ways[way_index].get("tags", {})
      segment_index = matched_segments[run_start]
      direction = float(np.dot(unit_segments[segment_index], route_vectors[run_start]))
      directional_key = "maxspeed:forward" if direction >= 0.0 else "maxspeed:backward"
      maxspeed_tag = tags.get(directional_key) or tags.get("maxspeed")
      out.append({
        "way_id": ways[way_index].get("id"),
        "start_m": max(0.0, float(sample_distances[run_start] - (2.5 if run_start else 0.0))),
        "end_m": (length if run_end == len(sample_distances) else
                  min(length, float(sample_distances[run_end] - 2.5))),
        "highway": tags.get("highway"), "ref": tags.get("ref"), "lanes": tags.get("lanes"),
        "width_m": _osm_width_m(tags.get("width")), "surface": tags.get("surface"),
        "maxspeed_forward_tag": tags.get("maxspeed:forward"),
        "maxspeed_backward_tag": tags.get("maxspeed:backward"),
        "maxspeed_tag": maxspeed_tag, "maxspeed_kph": _osm_speed_kph(maxspeed_tag),
      })
    run_start = run_end
  return out


def _overpass_error(endpoint: str, exc: Exception) -> str:
  host = urlparse(endpoint).hostname or "Overpass"
  if isinstance(exc, HTTPError):
    detail = exc.read(240).decode("utf-8", errors="replace").strip()
    reason = f"HTTP {exc.code}" + (f" ({detail})" if detail else "")
  elif isinstance(exc, URLError):
    reason = type(exc.reason).__name__
  else:
    reason = type(exc).__name__
  return f"{host}: {reason}"


def fetch_osm_ways_with_status(route: np.ndarray, timeout: float = 20.0) -> tuple[list[dict], str]:
  """Fetch route-corridor OSM highway tags, trying public Overpass endpoints in order."""
  points = np.asarray(route, dtype=np.float64).reshape((-1, 2))
  if len(points) < 2:
    return [], "OSM lookup skipped: route geometry has fewer than two points."
  south, north = float(points[:, 1].min()) - 0.0007, float(points[:, 1].max()) + 0.0007
  west, east = float(points[:, 0].min()) - 0.0007, float(points[:, 0].max()) + 0.0007
  if (north - south) * (east - west) > 0.06:
    return [], "OSM lookup skipped: route corridor is too large for a public Overpass query."
  query = f'[out:json][timeout:15];way["highway"]({south},{west},{north},{east});out tags geom;'
  failures = []
  endpoint_timeout = max(1.0, timeout / len(OVERPASS_ENDPOINTS))
  for endpoint in OVERPASS_ENDPOINTS:
    request = Request(
      endpoint,
      data=urlencode({"data": query}).encode(),
      headers={"User-Agent": "sunnypilot-route-preview/1.0", "Content-Type": "application/x-www-form-urlencoded"},
    )
    try:
      with urlopen(request, timeout=endpoint_timeout) as response:
        payload = json.load(response)
      ways = match_osm_ways_to_route(points, payload.get("elements", []))
      if ways:
        return ways, f"Loaded {len(ways)} route way intervals from {urlparse(endpoint).hostname}."
      return [], f"Overpass query succeeded at {urlparse(endpoint).hostname}, but no route way intervals matched."
    except (HTTPError, URLError, TimeoutError, ValueError, OSError, http.client.HTTPException) as exc:
      failures.append(_overpass_error(endpoint, exc))

  # The standard OSM API is a slower, bounded fallback when public Overpass instances are unavailable.
  endpoint = "https://api.openstreetmap.org/api/0.6/map"
  bbox = f"{west},{south},{east},{north}"
  request = Request(
    f"{endpoint}?{urlencode({'bbox': bbox})}",
    headers={"User-Agent": "sunnypilot-route-preview/1.0"},
  )
  try:
    with urlopen(request, timeout=max(5.0, timeout / 2.0)) as response:
      root = ET.fromstring(response.read())
    nodes = {node.get("id"): {"lon": float(node.get("lon")), "lat": float(node.get("lat"))}
             for node in root.findall("node")}
    elements = []
    for way in root.findall("way"):
      elements.append({
        "id": int(way.get("id")),
        "tags": {tag.get("k"): tag.get("v") for tag in way.findall("tag")},
        "geometry": [nodes[node.get("ref")] for node in way.findall("nd") if node.get("ref") in nodes],
      })
    ways = match_osm_ways_to_route(points, elements)
    if ways:
      return ways, f"Loaded {len(ways)} route way intervals from the OpenStreetMap API fallback."
    return [], "OpenStreetMap API query succeeded, but no route way intervals matched."
  except (HTTPError, URLError, TimeoutError, ValueError, OSError, http.client.HTTPException, ET.ParseError) as exc:
    failures.append(_overpass_error(endpoint, exc))
  return [], "OSM way lookup failed at all Overpass endpoints and the OpenStreetMap API: " + "; ".join(failures)


def fetch_osm_ways(route: np.ndarray, timeout: float = 20.0) -> list[dict]:
  """Fetch route-corridor OSM highway tags for callers that only need the way rows."""
  return fetch_osm_ways_with_status(route, timeout)[0]


def fetch_osm_ways_cached(route: np.ndarray, timeout: float = 20.0) -> tuple[list[dict], str]:
  """Fetch live OSM ways, keeping the last good snapshot available through lookup failures."""
  points = np.asarray(route, dtype=np.float64).reshape((-1, 2))
  key = np.round(points, 6).tobytes()
  now = time.monotonic()
  with _OSM_WAY_CACHE_LOCK:
    cached = _OSM_WAY_CACHE.get(key)
    if cached is not None:
      ttl = OSM_WAY_CACHE_TTL_S if cached[1] else OSM_WAY_FAILURE_CACHE_TTL_S
      if now - cached[0] < ttl:
        return cached[1], cached[2]
  ways, status = fetch_osm_ways_with_status(points, timeout)
  with _OSM_WAY_CACHE_LOCK:
    fetched_at = time.monotonic()
    if not ways and cached is not None and cached[1]:
      # A temporary OSM outage must not replace a usable snapshot with an empty failure result.
      # Reset the TTL to avoid repeating a slow failing lookup on every page refresh.
      stale_status = f"Using cached OSM snapshot after refresh failed: {status}"
      _OSM_WAY_CACHE[key] = (fetched_at, cached[1], stale_status)
      ways, status = cached[1], stale_status
    else:
      _OSM_WAY_CACHE[key] = (fetched_at, ways, status)
    if len(_OSM_WAY_CACHE) > 16:
      oldest = min(_OSM_WAY_CACHE, key=lambda cache_key: _OSM_WAY_CACHE[cache_key][0])
      _OSM_WAY_CACHE.pop(oldest, None)
  return ways, status


def _osm_width_m(value: str | None) -> float | None:
  if value is None:
    return None
  match = re.fullmatch(r"\s*(\d+(?:\.\d+)?)\s*m?\s*", value, re.IGNORECASE)
  return float(match.group(1)) if match else None


def _finite_or_none(values) -> list[float | None]:
  return [round(float(v), 3) if np.isfinite(v) else None for v in values]


# Mirrors isolatedSpeedLimitMaxSeconds in third_party/mapd_pfeiferj/patches/isolated-short-speed-limits.patch.
ISOLATED_SPEED_LIMIT_MAX_S = 3.0


def resolve_osm_way_limits(ways: list[dict]) -> list[float | None]:
  """Per-way limit (km/h) after mapd's isolated short-limit filter.

  A way is normalized to its neighbours only when both neighbours have the same known limit, the way's own limit
  differs, and it takes at most ISOLATED_SPEED_LIMIT_MAX_S at the neighbouring limit (e.g. V-21 100 -> 26 m of 80 -> 100).
  As in mapd, a suppressed way does not become the "previous" limit for the following way.
  """
  resolved: list[float | None] = []
  previous: float | None = None
  for i, way in enumerate(ways):
    speed = _mapd_osm_speed_kph(way)
    following = _mapd_osm_speed_kph(ways[i + 1]) if i + 1 < len(ways) else None
    length = float(way["end_m"]) - float(way["start_m"])
    if (speed is not None and previous is not None and following is not None and previous == following and
        speed != previous and length > 0.0 and length / (previous * CV.KPH_TO_MS) <= ISOLATED_SPEED_LIMIT_MAX_S):
      resolved.append(previous)
      continue
    resolved.append(speed)
    previous = speed
  return resolved


def suppress_short_upward_spikes(ways: list[dict], limits_kph: list[float | None]) -> list[float | None]:
  """Ignore a brief higher-limit island between lower limits in the preview projection.

  Use the slower neighbouring limit for the duration check, so an unequal-neighbour spike
  must still be brief at the more conservative surrounding speed.
  """
  filtered = list(limits_kph)
  for i in range(1, len(limits_kph) - 1):
    speed, previous, following = limits_kph[i], limits_kph[i - 1], limits_kph[i + 1]
    length = float(ways[i]["end_m"]) - float(ways[i]["start_m"])
    if (speed is not None and previous is not None and previous > 0.0 and following is not None and
        following > 0.0 and speed > previous and speed > following and length > 0.0 and
        length / (min(previous, following) * CV.KPH_TO_MS) <= ISOLATED_SPEED_LIMIT_MAX_S):
      filtered[i] = previous
  return filtered


def sample_way_limits(distances: np.ndarray, ways: list[dict], limits_kph: list[float | None]) -> np.ndarray:
  """Sample per-way km/h limits onto route distances as m/s, NaN where OSM has no numeric maxspeed."""
  values = np.full(len(distances), np.nan, dtype=np.float64)
  if not ways:
    return values
  ends = np.asarray([float(way["end_m"]) for way in ways])
  index = np.minimum(np.searchsorted(ends, distances, side="right"), len(ways) - 1)
  for i, j in enumerate(index):
    if limits_kph[j] is not None:
      values[i] = float(limits_kph[j]) * CV.KPH_TO_MS
  return values


def project_resolver_layer(distances: np.ndarray, map_values_ms: np.ndarray | None, source: str, policy: str,
                           assumed_v_ego_ms: float, lookahead_factor: float, offset_ms: float,
                           lookahead_factor_up: float = 0.0, offset_percent: float = 0.0) -> dict:
  """Approximate the existing resolver's effective target along the route.

  This is a projection, not the live resolver: it uses the given map limits, offset and the resolver's own
  adaptation/lookahead formula. Unknown and explicitly unrestricted sections break the projected limit.
  """
  values = project_resolver_values(distances, map_values_ms, policy, assumed_v_ego_ms, lookahead_factor,
                                   offset_ms, lookahead_factor_up, offset_percent)
  if values is None and (policy not in POLICIES or policy == "car_state_only"):
    return {"available": False, "values_ms": [], "reason": "The selected resolver policy does not use map data."}
  if values is None:
    return {"available": False, "values_ms": [], "reason": "No route-wide map speed limits (Mapbox or OSM) for this route."}

  return {
    "available": True,
    "values_ms": _finite_or_none(values),
    "approx": True,
    "source": source,
    "policy": policy,
    "offset_kph": round(offset_ms * CV.MS_TO_KPH, 2),
    "offset_percent": round(offset_percent, 2),
    "lookahead_factor_down": round(lookahead_factor, 4),
    "lookahead_factor_up": round(lookahead_factor_up, 4),
  }


def _round_kph(value_ms: float) -> float:
  return round(float(value_ms) * CV.MS_TO_KPH, 1)


def build_preview_payload(route, annotation: dict | None, v_cruise_kph: float, assumed_v_ego_kph: float,
                          policy: str = DEFAULT_POLICY, lookahead_factor: float = 0.0,
                          offset_ms: float = 0.0, osm: OsmLiveLimit | None = None,
                          start: dict | None = None, end: dict | None = None,
                          status: str = "", credentials: str = "backend only",
                          osm_ways: list[dict] | None = None, lookahead_factor_up: float = 0.0,
                          curve_speed_factor: float = DEFAULT_CURVE_SPEED_FACTOR,
                          elevations_m: list[float] | None = None,
                          elevation_source: str | None = None, terrain_aware: bool = True,
                          offset_percent: float = 0.0, speed_limits_enabled: bool = True,
                          curve_lookahead_factor: float = DEFAULT_CURVE_LOOKAHEAD_FACTOR,
                          curve_preview_delay_s: float = DEFAULT_CURVE_PREVIEW_DELAY_S,
                          osm_lookup_status: str = "") -> dict:
  points = np.asarray(route, dtype=np.float64).reshape((-1, 2))
  v_cruise_ms = max(0.0, float(v_cruise_kph)) * CV.KPH_TO_MS
  route_length = float(cumulative_distance(points)[-1]) if len(points) > 1 else 0.0
  maxspeed = parse_maxspeed_annotation(annotation, route_length=route_length)
  curve_speed_factor = float(np.clip(curve_speed_factor, MIN_CURVE_SPEED_FACTOR, MAX_CURVE_SPEED_FACTOR))
  curve_lookahead_factor = float(np.clip(curve_lookahead_factor, MIN_CURVE_LOOKAHEAD_FACTOR,
                                         MAX_CURVE_LOOKAHEAD_FACTOR))
  curve_preview_delay_s = float(np.clip(curve_preview_delay_s, 0.0, MAX_CURVE_PREVIEW_DELAY_S))
  max_lateral_accel = MAX_LAT_ACCEL * curve_speed_factor ** 2
  profile = build_route_speed_profile(points, v_cruise_ms, maxspeed, osm, max_lateral_accel=max_lateral_accel,
                                      elevations_m=(np.asarray(elevations_m) if terrain_aware and elevations_m is not None
                                                    else None), curve_lookahead_factor=curve_lookahead_factor)
  if profile is None:
    return {"ok": False, "status": status or "Route geometry was empty or invalid.", "credentials": credentials}

  posted = {
    "available": profile.posted.available,
    "complete": profile.posted.complete,
    "source": profile.posted.source,
    "detail": profile.posted.detail,
    "values_ms": profile.posted.to_list(),
    "gaps": profile.posted.gaps,
  }

  # OSM way maxspeed tags along the route (stored snapshot), raw and after mapd's isolated short-limit filter.
  ways = list(osm_ways or [])
  if ways and route_length > 0.0:
    # Way distances come from the routing engine; scale them onto this geometry's length.
    scale = route_length / max(float(ways[-1]["end_m"]), 1e-6)
    ways = [{**way, "start_m": float(way["start_m"]) * scale, "end_m": float(way["end_m"]) * scale} for way in ways]
  osm_raw_kph = [_mapd_osm_speed_kph(way) for way in ways]
  resolved_kph = resolve_osm_way_limits(ways)
  osm_raw_ms = sample_way_limits(profile.distances, ways, osm_raw_kph)
  osm_resolved_ms = sample_way_limits(profile.distances, ways, resolved_kph)
  resolver_kph = suppress_short_upward_spikes(ways, resolved_kph)
  resolver_map_ms = sample_way_limits(profile.distances, ways, resolver_kph)
  matched_way_ms = sample_way_limits(profile.distances, ways, [1.0] * len(ways))
  matched_way_samples = np.isfinite(matched_way_ms)
  tagged_way_samples = np.isfinite(osm_raw_ms)
  osm_raw = {
    "available": bool(np.any(np.isfinite(osm_raw_ms))),
    "source": "osm way maxspeed tags",
    "values_ms": _finite_or_none(osm_raw_ms),
  }
  osm_resolved = {
    "available": bool(np.any(np.isfinite(osm_resolved_ms))),
    "source": "mapd-resolved OSM (isolated short-limit filter)",
    "values_ms": _finite_or_none(osm_resolved_ms),
  }
  way_rows = [{
    "way_id": way.get("way_id"),
    "start_m": round(float(way["start_m"]), 1),
    "end_m": round(float(way["end_m"]), 1),
    "highway": way.get("highway"),
    "ref": way.get("ref"),
    "lanes": way.get("lanes"),
    "width_m": way.get("width_m"),
    "surface": way.get("surface"),
    "tag": way.get("maxspeed_tag"),
    "osm_kph": osm_kph,
    "tagged_kph": way.get("maxspeed_kph"),
    "resolved_kph": resolved,
    "suppressed": resolved != osm_kph,
  } for way, osm_kph, resolved in zip(ways, osm_raw_kph, resolved_kph, strict=True)]

  # Prefer the OSM way snapshot after mapd filtering. Mapbox is a fallback when route OSM ways are unavailable.
  if osm_resolved["available"]:
    map_values, map_source = resolver_map_ms, "route OSM limits with short upward spikes suppressed"
  elif profile.posted.available:
    map_values, map_source = profile.posted.values_ms, "Mapbox route annotation"
  else:
    map_values, map_source = None, ""
  # The preview has no live car speed. Start the resolver projection at the initial final route target,
  # combining the curve target with the current map cap when speed-limit control is enabled.
  assumed_v_ego_ms = float(profile.desired_speeds[0]) if len(profile.desired_speeds) else v_cruise_ms
  if speed_limits_enabled and map_values is not None and len(map_values) and np.isfinite(map_values[0]):
    current_map_ms = float(map_values[0])
    if np.isclose(current_map_ms * CV.MS_TO_KPH, UNLIMITED_MAP_KPH, atol=0.1):
      current_map_ms = UNLIMITED_TARGET_MS
    current_map_ms += current_map_ms * (offset_percent / 100.0) + offset_ms
    assumed_v_ego_ms = min(assumed_v_ego_ms, current_map_ms)
  assumed_v_ego_kph = assumed_v_ego_ms * CV.MS_TO_KPH
  preview_distance_m = assumed_v_ego_ms * curve_preview_delay_s
  curve_values = np.interp(profile.distances + preview_distance_m, profile.distances, profile.desired_speeds)
  resolver_layer = project_resolver_layer(profile.distances, map_values, map_source, policy, assumed_v_ego_ms,
                                          lookahead_factor, offset_ms, lookahead_factor_up, offset_percent)
  if speed_limits_enabled and resolver_layer.get("available"):
    resolver_values = np.asarray([np.nan if v is None else v for v in resolver_layer["values_ms"]], dtype=np.float64)
    effective_values = np.where(np.isfinite(resolver_values), np.minimum(curve_values, resolver_values), curve_values)
    # Upward SLC lookahead can promote the resolver projection to a future higher limit before this
    # segment ends. Keep the route target under the limit that applies at each route position.
    current_map_cap = np.asarray(resolver_map_ms if osm_resolved["available"] else
                                 (profile.posted.values_ms if profile.posted.available else
                                  np.full(len(profile.distances), np.nan)), dtype=np.float64).copy()
    unlimited_map_cap = np.isfinite(current_map_cap) & np.isclose(
      current_map_cap * CV.MS_TO_KPH, UNLIMITED_MAP_KPH, atol=0.1)
    current_map_cap[unlimited_map_cap] = UNLIMITED_TARGET_MS
    current_map_cap += current_map_cap * (offset_percent / 100.0) + offset_ms
    effective_values = np.where(np.isfinite(current_map_cap), np.minimum(effective_values, current_map_cap),
                                effective_values)
  else:
    effective_values = curve_values.copy()
  osm_points = []
  if osm is not None and osm.fresh:
    if osm.current_valid:
      osm_points.append({"distance_m": 0.0, "speed_ms": round(float(osm.current_ms), 3), "label": "OSM current"})
    if osm.ahead_valid:
      osm_points.append({"distance_m": round(float(osm.ahead_distance_m), 2), "speed_ms": round(float(osm.ahead_ms), 3),
                         "label": "OSM upcoming"})

  kph = CV.MS_TO_KPH
  assumptions = [
    ("Curve speed uses 2D route geometry curvature over smoothed distance windows; no elevation, road banking, "
     + f"width or grip input. Modifier {curve_speed_factor:.2f}x (1.00x baseline) sets lateral acceleration limit "
     + f"{max_lateral_accel:.2f} m/s^2; the braking envelope uses "
     + f"{ROUTE_MAX_DECEL_MS2 * kph:.1f} km/h/s deceleration and {ROUTE_MAX_JERK_MS3 * kph:.1f} km/h/s\u00b2 jerk "
     + "(existing planner limits). The curve cap releases after its minimum so the model can handle acceleration."),
    (f"Curve braking lookahead {curve_lookahead_factor:.2f}x scales the backward envelope's effective distance: "
     + "2.0x starts curve braking about twice as far before a bend; 0.5x about half as far. It is separate from SLC lookahead."),
    (f"Curve target lead time is {curve_preview_delay_s:.1f} s; at the initial final target of "
     + f"{assumed_v_ego_kph:.1f} km/h this advances the curve profile by {preview_distance_m:.0f} m. "
     + "After each minimum the curve cap releases to the mapd/resolver limit."),
    (f"mapd normalizes a way between two equal known limits when it lasts at most {ISOLATED_SPEED_LIMIT_MAX_S:g} s at "
     + "the neighbouring limit; ways without a numeric maxspeed tag are gaps."),
    (f"B projects the speed-limit resolver: policy={policy}, starting speed is the initial final route target "
     + f"({assumed_v_ego_kph:g} km/h), "
     + f"down/up lookahead factors {lookahead_factor:g}/{lookahead_factor_up:g}, "
     + f"offset {offset_ms * kph:g} km/h; missing maxspeed tags remain unknown, while maxspeed=none maps to the 130 km/h advisory target."),
    ("Preview target includes resolver limits only when Speed Limit mode is Assist or Auto; "
     + "otherwise it follows the curve target and cruise ceiling."),
  ]
  return {
    "ok": True,
    "status": status,
    "credentials": credentials,
    "v_cruise_kph": round(float(v_cruise_kph), 1),
    "curve_speed_factor": round(curve_speed_factor, 2),
    "curve_lookahead_factor": round(curve_lookahead_factor, 2),
    "curve_preview_delay_s": round(curve_preview_delay_s, 1),
    "route": {
      "length_m": round(profile.length_m, 2),
      "coordinates": [[round(float(lon), 8), round(float(lat), 8)] for lon, lat in points.tolist()],
      "start": start,
      "end": end,
    },
    "terrain": {
      "enabled": terrain_aware,
      "available": profile.grade_percent is not None,
      "source": elevation_source if profile.grade_percent is not None else None,
      "grade_percent": None if profile.grade_percent is None else _finite_or_none(profile.grade_percent * 100.0),
    },
    "distances_m": [round(float(v), 2) for v in profile.distances],
    "layers": {
      "A_posted": posted,
      "OSM_raw": osm_raw,
      "OSM_resolved": osm_resolved,
      "B_resolver": resolver_layer,
      "C_desired": {
        "available": True,
        "source": "curve profile advanced by initial final target speed × lead time",
        "values_ms": _finite_or_none(curve_values),
      },
      "C_curve_cap": {
        "available": True,
        "source": "raw curvature target capped by manual cruise",
        "values_ms": _finite_or_none(profile.curve_speeds),
      },
      "D_effective": {
        "available": True,
        "source": "min of available resolver projection and curve target",
        "values_ms": _finite_or_none(effective_values),
      },
    },
    "osm": {
      "source": OSM_SOURCE,
      "points": osm_points,
      "ways": way_rows,
      "numeric_way_count": sum(way.get("maxspeed_kph") is not None for way in ways),
      "unlimited_way_count": sum((way.get("maxspeed_tag") or "").strip().lower() == "none" for way in ways),
      "non_numeric_way_count": sum(way.get("maxspeed_kph") is None for way in ways),
      "known_coverage_percent": round(100.0 * float(np.count_nonzero(np.isfinite(osm_raw_ms))) /
                                       max(1, len(osm_raw_ms)), 1),
      "tagged_coverage_percent": round(100.0 * float(np.count_nonzero(np.isfinite(osm_raw_ms))) /
                                        max(1, len(osm_raw_ms)), 1),
      "matched_coverage_percent": round(100.0 * float(np.count_nonzero(matched_way_samples)) /
                                         max(1, len(matched_way_samples)), 1),
      "untagged_coverage_percent": round(100.0 * float(np.count_nonzero(matched_way_samples & ~tagged_way_samples)) /
                                          max(1, len(matched_way_samples)), 1),
      "detail": ("Stored OSM way snapshot along the route." if way_rows else profile.osm_route_gaps()),
      "lookup_status": osm_lookup_status or ("Stored route OSM snapshot loaded." if way_rows else
                                               "No stored route OSM snapshot is available."),
    },
    "assumptions": assumptions,
  }


def route_for_request(start: dict, end: dict, v_cruise_kph: float, assumed_v_ego_kph: float,
                      policy: str, lookahead_factor: float, offset_ms: float, lookahead_factor_up: float = 0.0,
                      curve_speed_factor: float = DEFAULT_CURVE_SPEED_FACTOR, terrain_aware: bool = True,
                      offset_percent: float = 0.0, speed_limits_enabled: bool = True,
                      refresh_osm: bool = False,
                      curve_lookahead_factor: float = DEFAULT_CURVE_LOOKAHEAD_FACTOR,
                      curve_preview_delay_s: float = DEFAULT_CURVE_PREVIEW_DELAY_S) -> dict:
  credentials = "backend only (not sent to the page)"
  for fixture_path in (FIXTURE_PATH, V21_FIXTURE_PATH, KARLSRUHE_FIXTURE_PATH):
    fixture = load_fixture(fixture_path)
    if not fixture_matches(fixture, start, end):
      continue
    route, annotation = route_from_fixture(fixture)
    osm_data = fixture.get("osm_live") or {}
    osm = OsmLiveLimit(
      current_ms=float(osm_data.get("current_ms", 0.0)), current_valid=bool(osm_data.get("current_valid", False)),
      ahead_ms=float(osm_data.get("ahead_ms", 0.0)), ahead_distance_m=float(osm_data.get("ahead_distance_m", 0.0)),
      ahead_valid=bool(osm_data.get("ahead_valid", False)), ages_s=0.0,
    )
    osm_ways = fixture.get("osm_ways") or []
    route_status = f"Stored {fixture['name']} route (no live route request)."
    osm_lookup_status = "Stored route OSM snapshot loaded." if osm_ways else "No stored route OSM snapshot is available."
    if refresh_osm:
      live_ways, osm_lookup_status = fetch_osm_ways_cached(route)
      if live_ways:
        osm_ways = live_ways
        route_status += f" Live OSM ways: {len(live_ways)} matched intervals."
      else:
        route_status += f" {osm_lookup_status} Showing stored way snapshot."
    return build_preview_payload(route, annotation, v_cruise_kph, assumed_v_ego_kph, policy, lookahead_factor,
                                 offset_ms, osm, start, end,
                                 status=route_status, credentials=credentials,
                                 osm_ways=osm_ways, lookahead_factor_up=lookahead_factor_up,
                                 curve_speed_factor=curve_speed_factor,
                                 elevations_m=fixture.get("elevations_m"), elevation_source=fixture.get("elevation_source"),
                                 terrain_aware=terrain_aware, offset_percent=offset_percent,
                                 speed_limits_enabled=speed_limits_enabled,
                                 curve_lookahead_factor=curve_lookahead_factor,
                                 curve_preview_delay_s=curve_preview_delay_s,
                                 osm_lookup_status=osm_lookup_status)
  try:
    route, annotation, live_status = fetch_route(start, end)
  except PreviewError as exc:
    return {"ok": False, "status": str(exc), "credentials": credentials}
  osm_ways, osm_lookup_status = fetch_osm_ways_cached(route)
  if osm_ways:
    live_status += f"; matched {len(osm_ways)} OSM way intervals"
  else:
    live_status += f"; {osm_lookup_status}"
  return build_preview_payload(route, annotation, v_cruise_kph, assumed_v_ego_kph, policy, lookahead_factor,
                               offset_ms, None, start, end, status=live_status, credentials=credentials,
                               osm_ways=osm_ways,
                               lookahead_factor_up=lookahead_factor_up, curve_speed_factor=curve_speed_factor,
                               terrain_aware=terrain_aware, offset_percent=offset_percent,
                               speed_limits_enabled=speed_limits_enabled,
                               curve_lookahead_factor=curve_lookahead_factor,
                               curve_preview_delay_s=curve_preview_delay_s,
                               osm_lookup_status=osm_lookup_status)


def _parse_start_end(query: dict) -> tuple[dict, dict]:
  try:
    start = {"latitude": float(query["start_lat"][0]), "longitude": float(query["start_lon"][0])}
    end = {"latitude": float(query["end_lat"][0]), "longitude": float(query["end_lon"][0])}
  except (KeyError, TypeError, ValueError) as exc:
    raise PreviewError("Start and end latitude/longitude are required.") from exc
  for point in (start, end):
    if not (-90.0 <= point["latitude"] <= 90.0 and -180.0 <= point["longitude"] <= 180.0):
      raise PreviewError("Coordinates are outside the valid latitude/longitude range.")
  return start, end


class PreviewHandler(BaseHTTPRequestHandler):
  def do_GET(self):
    parsed = urlparse(self.path)
    if parsed.path == "/":
      self._send(200, HTML_PAGE.encode(), "text/html; charset=utf-8")
      return
    tile_match = re.fullmatch(r"/tiles/(\d+)/(\d+)/(\d+)\.png", parsed.path)
    if tile_match:
      zoom, tile_x, tile_y = map(int, tile_match.groups())
      max_tile = (1 << zoom) - 1 if zoom <= 19 else -1
      if not (0 <= zoom <= 19 and 0 <= tile_x <= max_tile and 0 <= tile_y <= max_tile):
        self._send(404, b"invalid tile", "text/plain; charset=utf-8")
        return
      tile_url = f"https://tile.openstreetmap.org/{zoom}/{tile_x}/{tile_y}.png"
      headers = {
        "User-Agent": "sunnypilot-route-preview/1.0 (OpenStreetMap route preview)",
        "Accept": "image/avif,image/webp,image/apng,image/svg+xml,image/*,*/*;q=0.8",
      }
      referer = self.headers.get("Referer")
      if referer:
        headers["Referer"] = referer
      try:
        with urlopen(Request(tile_url, headers=headers), timeout=15.0) as response:
          body = response.read()
          self.send_response(200)
          self.send_header("Content-Type", response.headers.get("Content-Type", "image/png"))
          self.send_header("Content-Length", str(len(body)))
          self.send_header("Cache-Control", response.headers.get("Cache-Control", "public, max-age=604800"))
          self.end_headers()
          self.wfile.write(body)
      except (HTTPError, URLError, TimeoutError, OSError, http.client.HTTPException) as exc:
        self._send(502, f"map tile unavailable: {type(exc).__name__}".encode(), "text/plain; charset=utf-8")
      return
    if parsed.path == "/api/defaults":
      self._send(200, json.dumps(preview_defaults()).encode(), "application/json")
      return
    if parsed.path == "/api/scenarios":
      self._send(200, json.dumps(preview_scenarios()).encode(), "application/json")
      return
    if parsed.path != "/api/route":
      self._send(404, b"not found", "text/plain")
      return
    try:
      query = parse_qs(parsed.query)
      start, end = _parse_start_end(query)
      payload = route_for_request(
        start, end,
        float(query.get("cruise_kph", ["145"])[0]),
        float(query.get("assumed_kph", ["45"])[0]),
        query.get("policy", [DEFAULT_POLICY])[0],
        float(query.get("lookahead_down", query.get("lookahead", ["0"]))[0]),
        float(query.get("offset_kph", ["0"])[0]) * CV.KPH_TO_MS,
        float(query.get("lookahead_up", ["0"])[0]),
        float(query.get("curve_speed_factor", [str(DEFAULT_CURVE_SPEED_FACTOR)])[0]),
        query.get("terrain_aware", ["true"])[0].lower() in ("true", "1", "yes", "on"),
        float(query.get("offset_percent", ["0"])[0]),
        query.get("speed_limits_enabled", ["true"])[0].lower() in ("true", "1", "yes", "on"),
        refresh_osm=True,
        curve_lookahead_factor=float(query.get("curve_lookahead_factor", [str(DEFAULT_CURVE_LOOKAHEAD_FACTOR)])[0]),
        curve_preview_delay_s=float(query.get("curve_preview_delay_s", [str(DEFAULT_CURVE_PREVIEW_DELAY_S)])[0]),
      )
    except (PreviewError, ValueError) as exc:
      payload = {"ok": False, "status": str(exc)}
    except Exception as exc:
      payload = {"ok": False, "status": f"Preview calculation failed: {type(exc).__name__}: {exc}"}
    self._send(200, json.dumps(payload, allow_nan=False).encode(), "application/json")

  def _send(self, code: int, body: bytes, content_type: str):
    self.send_response(code)
    self.send_header("Content-Type", content_type)
    self.send_header("Content-Length", str(len(body)))
    self.end_headers()
    try:
      self.wfile.write(body)
    except BrokenPipeError:
      pass

  def log_message(self, format: str, *args) -> None:  # noqa: A002 - stdlib signature
    # Request logs can include query strings; keep them out of the console and any captured logs.
    pass


HTML_PAGE = """<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Route speed preview</title>
<script src="https://cdn.tailwindcss.com"></script>
<style>
:root { color-scheme: dark; --bg:#11161c; --panel:#1a222b; --text:#e8eef5; --muted:#9aa8b6; --a:#c8d1da; --osm:#8a96a3; --res:#c792ea; --b:#f2a43a; --c:#42d392; --d:#5bc0eb; }
[hidden] { display:none !important; }
.sub { color:var(--muted); font-size:13px; }
.loading-spinner { animation: route-preview-spin .8s linear infinite; flex:none; }
@keyframes route-preview-spin { to { transform:rotate(360deg); } }
.loading-badge { display:inline-flex; align-items:center; gap:8px; flex:none; border:1px solid #344250; border-radius:999px;
  background:#1a222b; padding:7px 12px; color:#c4ced8; font-size:13px; }
.field-label { display:inline-flex; align-items:center; }
.help-control { position:relative; display:inline-flex; vertical-align:middle; margin-left:5px; }
.help-button { all:unset; display:inline-grid; place-items:center; width:18px; height:18px; box-sizing:border-box;
  border:1px solid #718293; border-radius:50%; color:#c4ced8; background:#26323c; font-size:12px;
  font-weight:700; line-height:1; cursor:pointer; }
.help-button:focus-visible { outline:2px solid #5bc0eb; outline-offset:2px; }
.help-popup { position:absolute; z-index:60; top:calc(100% + 6px); left:0; width:min(280px, 72vw); padding:9px 11px;
  border:1px solid #4b5b69; border-radius:7px; background:#0d1319; color:#e8eef5; box-shadow:0 8px 24px #0009;
  font-size:12px; font-weight:400; line-height:1.45; }
.status { white-space:pre-wrap; }
.status.ok { border-left:3px solid var(--c); }
.status.error { border-left:3px solid #ef5350; color:#ffb4b0; }
.legend { display:flex; flex-wrap:wrap; gap:12px; font-size:12px; color:var(--muted); margin:6px 0 4px; }
.swatch { display:inline-block; width:22px; height:3px; vertical-align:middle; margin-right:5px; }
#map { position:relative; height:260px; min-height:180px; max-height:75vh; resize:vertical; overflow:hidden; }
#chart { height:300px; }
.chart-controls { display:flex; align-items:end; gap:8px; margin:10px 0 6px; }
.chart-controls label { flex:1; }
.map-layer-controls { align-items:center; flex-wrap:wrap; gap:8px 12px; margin:12px 0 8px; }
.distance-range { display:block; flex:1; min-width:0; }
.distance-range-inputs { position:relative; display:block; width:100%; height:28px; }
.chart-range-tooltip { position:absolute; z-index:5; bottom:calc(100% + 2px); left:clamp(106px, var(--tooltip-position, 50%), calc(100% - 106px));
  transform:translateX(-50%); padding:3px 8px; border:1px solid #4b5b69; border-radius:6px; background:#0d1319;
  color:#e8eef5; font-size:12px; line-height:18px; white-space:nowrap; box-shadow:0 4px 12px #0008; pointer-events:none; }
.distance-range-inputs::before, .distance-range-inputs::after { content:""; position:absolute; top:12px; height:4px; border-radius:999px; pointer-events:none; }
.distance-range-inputs::before { left:0; right:0; background:#344250; }
.distance-range-inputs::after { left:var(--range-start, 0%); width:calc(var(--range-end, 100%) - var(--range-start, 0%)); background:#42d392; }
.distance-range-inputs input[type=range] { position:absolute; inset:0; width:100%; height:28px; margin:0; padding:0; background:transparent; pointer-events:none; appearance:none; -webkit-appearance:none; }
.distance-range-inputs input[type=range]::-webkit-slider-runnable-track { height:4px; border-radius:999px; background:transparent; }
.distance-range-inputs input[type=range]::-moz-range-track { height:4px; border-radius:999px; background:transparent; }
.distance-range-inputs input[type=range]::-webkit-slider-thumb { width:18px; height:18px; margin-top:-7px; border:2px solid #e8eef5; border-radius:50%; background:#42d392; pointer-events:auto; appearance:none; -webkit-appearance:none; cursor:grab; }
.distance-range-inputs input[type=range]::-moz-range-thumb { width:14px; height:14px; border:2px solid #e8eef5; border-radius:50%; background:#42d392; pointer-events:auto; cursor:grab; }
.distance-range-inputs input[type=range]:focus-visible { outline:2px solid #5bc0eb; outline-offset:3px; }
.map-layer-label { display:flex; flex:0 1 280px !important; min-width:220px; align-items:center; gap:10px; color:#c4ced8; font-size:14px; }
.map-layer-label > span { flex:none; white-space:nowrap; }
.map-layer-label select { flex:1; width:auto; min-width:0; margin-top:0; }
.map-layer-status { flex:1 1 220px; min-width:0; overflow-wrap:anywhere; }
.map-speed-legend { display:flex; flex:1 0 100%; align-items:center; gap:8px; color:var(--muted); font-size:12px; }
.map-speed-gradient { flex:1; max-width:360px; height:7px; border-radius:999px; background:linear-gradient(90deg,#ef5350 0%,#f2a43a 33%,#facc15 53%,#42d392 76%,#5bc0eb 100%); }
#scenario_delete, #scenario_add { width:42px; height:42px; min-width:42px; flex:none; padding:0; line-height:1; font-size:20px; }
@media (max-width:640px) {
  .map-layer-controls { align-items:stretch; flex-direction:column; }
  .map-layer-label { flex:auto !important; width:100%; }
  .map-layer-status { flex:none; }
  .map-speed-legend { flex:none; width:100%; }
}
.ways { font-size:12px; font-variant-numeric:tabular-nums; }
.ways th, .ways td { border-bottom:1px solid #2b3743; text-align:left; }
.ways th { color:var(--muted); font-weight:500; }
.ways td.num { text-align:right; }
.ways tr.suppressed td { color:var(--res); }
.ways tr.gap td { color:#6b7886; }
</style>
</head>
<body class="min-h-screen bg-[#11161c] text-[#e8eef5] font-sans text-[15px] leading-relaxed">
<header class="flex flex-col items-start gap-2 border-b border-[#2b3743] px-6 py-4 sm:flex-row sm:items-center sm:justify-between">
  <h1 class="m-0 text-[22px] font-semibold">Route-aware speed preview</h1>
  <div id="global_loading" class="loading-badge" role="status" aria-live="polite"><svg class="loading-spinner h-4 w-4" viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="9" fill="none" stroke="currentColor" stroke-width="3" stroke-dasharray="42 15"/></svg><span id="global_loading_text">Loading route…</span></div>
</header>
<main class="grid grid-cols-1 gap-[18px] p-4 md:grid-cols-[minmax(320px,1fr)_minmax(420px,1.5fr)] md:px-6">
  <section class="rounded-xl border border-[#2b3743] bg-[#1a222b] p-4">
    <form id="form" class="grid grid-cols-1 gap-3 sm:grid-cols-2">
      <div class="col-span-full flex items-end gap-2">
        <label class="flex-1">Scenario<select id="scenario">
          <option value="v21-exit">V-21 filtered short limit + exit</option>
          <option value="urban-curves">Urban curves + Mapbox limits</option>
          <option value="karlsruhe-ramp" selected>Karlsruhe A5 ramp + urban exit</option>
        </select></label>
        <button id="scenario_delete" class="shrink-0 px-3" type="button" aria-label="Delete selected custom scenario" title="Delete selected custom scenario" hidden>×</button>
        <button id="scenario_add" class="shrink-0 px-3" type="button" aria-label="Add custom scenario" title="Add custom scenario">+</button>
      </div>
      <div id="scenario_description" hidden></div>
      <div id="custom_route_editor" class="col-span-full grid grid-cols-1 gap-3" hidden>
        <label>Custom route name<input id="custom_route_name" type="text" placeholder="Name this route"></label>
        <div class="grid grid-cols-[minmax(0,1fr)_auto] items-end gap-3">
          <label>Routing link<input id="route_url" type="url" placeholder="Paste a routing.openstreetmap.de route link"></label>
          <button id="route_save" class="whitespace-nowrap" type="button">Add scenario</button>
        </div>
      </div>
      <input id="start_lat" type="hidden" value="49.000549">
      <input id="start_lon" type="hidden" value="8.446598">
      <input id="end_lat" type="hidden" value="49.004434">
      <input id="end_lon" type="hidden" value="8.419218">
      <div class="col-span-full mt-2 border-t border-[#344250] pt-3">
        <h3 class="m-0 text-sm font-semibold text-[#e8eef5]">On-device settings</h3>
      </div>
      <h4 class="col-span-full m-0 mt-1 text-xs font-semibold uppercase tracking-wide text-[#9aa8b6]">Speed limit control</h4>
      <label>Downward lookahead factor<input id="lookahead_down" value="0" step="any"></label>
      <label>Upward lookahead factor<input id="lookahead_up" value="0" step="any"></label>
      <label>Fixed offset (km/h)<input id="offset_kph" value="0" step="any"></label>
      <label>Percentage offset<input id="offset_percent" value="0" step="any"></label>
      <h4 class="col-span-full m-0 mt-2 text-xs font-semibold uppercase tracking-wide text-[#9aa8b6]">Curve control</h4>
      <label><span class="field-label">Curve speed modifier<span class="help-control"><button class="help-button" type="button" aria-label="Help: curve speed modifier" aria-expanded="false">?</button><span class="help-popup" role="tooltip" hidden>1.0× is the baseline. Lower values reduce target speeds through curves.</span></span></span><input id="curve_factor" type="number" min="0.1" max="2" step="0.05" value="1.30"></label>
      <label><span class="field-label">Curve braking lookahead<span class="help-control"><button class="help-button" type="button" aria-label="Help: curve braking lookahead" aria-expanded="false">?</button><span class="help-popup" role="tooltip" hidden>Higher values start braking for curves farther ahead.</span></span></span><input id="curve_lookahead" type="number" min="0.5" max="2" step="0.1" value="1.00"></label>
      <label><span class="field-label">Curve target lead time (s)<span class="help-control"><button class="help-button" type="button" aria-label="Help: curve target lead time" aria-expanded="false">?</button><span class="help-popup" role="tooltip" hidden>Advances the curve profile by current speed × this delay. The curve cap releases after its minimum to the mapd limit.</span></span></span><input id="curve_preview_delay" type="number" min="0" max="8" step="0.1" value="3.6"></label>
      <div id="settings_source" class="sub col-span-full"></div>
    </form>
    <div id="status" role="status" aria-live="polite" class="mt-3 rounded-lg bg-[#0d1319] p-3 text-[13px] text-[#9aa8b6]" hidden></div>
  </section>
  <section class="rounded-xl border border-[#2b3743] bg-[#1a222b] p-4">
    <div id="map" class="w-full rounded-lg bg-[#0d1319]"></div>
    <div class="chart-controls map-layer-controls">
      <label class="map-layer-label"><span>Map overlay</span><select id="map_layer"><option value="raw">OSM tagged limits</option><option value="resolved">mapd-resolved limits</option><option value="final_target">Final route target</option></select></label>
      <span id="map_layer_status" class="sub map-layer-status"></span>
      <div class="map-speed-legend" aria-label="Map speed color scale"><span>0 km/h</span><span class="map-speed-gradient"></span><span>150+ km/h</span></div>
    </div>
    <div class="chart-controls">
      <div class="distance-range-inputs" aria-label="Chart distance range">
        <input id="chart_from" type="range" min="0" max="1" step="1" value="0" aria-label="Chart start distance">
        <input id="chart_to" type="range" min="1" max="1" step="1" value="1" aria-label="Chart end distance">
        <span id="chart_range_tooltip" class="chart-range-tooltip" role="tooltip" hidden></span>
      </div>
    </div>
    <div id="chart" class="w-full rounded-lg bg-[#0d1319]"></div>
    <div id="chart_hover" class="mt-2 min-h-10 rounded-lg bg-[#0d1319] px-3 py-2 text-sm text-[#c4ced8]" aria-live="polite">Hover over the chart to read target values.</div>
  </section>
</main>
<section class="mx-4 mb-4 rounded-xl border border-[#2b3743] bg-[#1a222b] p-4 md:mx-6">
  <details id="ways_details">
    <summary id="ways_summary" class="cursor-pointer font-medium text-[#c4ced8]">OSM way details · loading</summary>
    <table id="ways" class="ways mt-3 w-full border-collapse"></table>
  </details>
</section>
<script src="https://cdn.jsdelivr.net/npm/chart.js@4.6.4/dist/chart.umd.min.js"></script>
<script>
document.querySelectorAll('#form label').forEach(label => {
  label.classList.add('block', 'text-xs', 'text-[#9aa8b6]');
  label.querySelectorAll('input:not([type=checkbox]), select').forEach(control => control.classList.add('mt-1', 'w-full', 'rounded-md', 'border', 'border-[#344250]', 'bg-[#0d1319]', 'px-2', 'py-2', 'text-sm', 'text-[#e8eef5]', 'focus:border-sky-400', 'focus:outline-none', 'focus:ring-1', 'focus:ring-sky-400'));
  label.querySelectorAll('input[type=checkbox]').forEach(control => control.classList.add('mr-2', 'accent-emerald-400'));
  if (label.querySelector('input[type=checkbox]')) label.classList.add('flex', 'items-center', 'gap-1.5', 'py-2');
});
document.querySelectorAll('button:not(.help-button)').forEach(button => button.classList.add('cursor-pointer', 'rounded-md', 'bg-blue-600', 'px-3', 'py-2.5', 'font-semibold', 'text-white', 'hover:bg-blue-500', 'disabled:cursor-wait', 'disabled:opacity-50'));
document.querySelectorAll('.chart-controls button').forEach(button => button.classList.add('shrink-0', 'bg-[#344250]', 'hover:bg-[#425364]'));
document.querySelectorAll('.chart-controls select, .chart-controls input:not([type=range])').forEach(control => control.classList.add('mt-1', 'w-full', 'rounded-md', 'border', 'border-[#344250]', 'bg-[#0d1319]', 'px-2', 'py-1.5', 'text-sm', 'text-[#e8eef5]'));
function closeHelpPopups() {
  document.querySelectorAll('.help-button').forEach(button => {
    button.setAttribute('aria-expanded', 'false');
    button.nextElementSibling.hidden = true;
  });
}
document.addEventListener('click', event => {
  const button = event.target.closest('.help-button');
  if (!button) { closeHelpPopups(); return; }
  event.preventDefault();
  event.stopPropagation();
  const popup = button.nextElementSibling;
  const shouldOpen = popup.hidden;
  closeHelpPopups();
  popup.hidden = !shouldOpen;
  button.setAttribute('aria-expanded', String(shouldOpen));
});
document.addEventListener('keydown', event => {
  if (event.key === 'Escape') closeHelpPopups();
});

const $ = id => document.getElementById(id);
const SVG_NS = 'http://www.w3.org/2000/svg';
let current = null;
let chartInstance = null;
let updateMapCursor = null;
let previewSettings = null;
let loadTimer = null;
let mapPan = {x: 0, y: 0};
let mapZoomFactor = 1;
let mapRenderTimer = null;
let mapRenderId = 0;
let applyMapTransform = null;
let mapTileSummary = '';
let builtInScenarios = [];
let savedCustomRoutes = [];
let selectedCustomRouteId = null;
const CUSTOM_ROUTES_STORAGE_KEY = 'sunnypilot.routePreview.customRoutes';

function scheduleMapRender() {
  clearTimeout(mapRenderTimer);
  mapRenderTimer = setTimeout(() => {
    if (!current) return;
    renderMap(current.route, current.osm.ways, $('map_layer').value, mapZoomFactor,
      {distances_m: current.distances_m, target_ms: current.layers.D_effective.values_ms});
    updateMapLayerStatus();
  }, 140);
}
const REMOVED_SCENARIOS_STORAGE_KEY = 'sunnypilot.routePreview.removedScenarios';
let removedBuiltInScenarioIds = readRemovedBuiltInScenarioIds();

function readRemovedBuiltInScenarioIds() {
  try {
    const value = JSON.parse(localStorage.getItem(REMOVED_SCENARIOS_STORAGE_KEY) || '[]');
    return Array.isArray(value) ? value.filter(id => typeof id === 'string') : [];
  } catch (_) {
    return [];
  }
}

function readSavedCustomRoutes() {
  try {
    const value = JSON.parse(localStorage.getItem(CUSTOM_ROUTES_STORAGE_KEY) || '[]');
    return Array.isArray(value) ? value.filter(route => route && route.id && route.name && route.url) : [];
  } catch (_) {
    return [];
  }
}

function populateScenarioOptions(selectedValue) {
  const select = $('scenario');
  select.innerHTML = '';
  for (const scenario of builtInScenarios.filter(item => !removedBuiltInScenarioIds.includes(item.id))) {
    const option = document.createElement('option');
    option.value = scenario.id;
    option.textContent = scenario.name;
    select.appendChild(option);
  }
  for (const route of savedCustomRoutes) {
    const option = document.createElement('option');
    option.value = `custom:${route.id}`;
    option.textContent = route.name;
    select.appendChild(option);
  }
  if (!select.options.length) {
    const option = document.createElement('option');
    option.value = '';
    option.textContent = 'No scenarios saved';
    select.appendChild(option);
  }
  select.value = [...select.options].some(option => option.value === selectedValue)
    ? selectedValue : (select.options[0]?.value || '');
  $('scenario_delete').hidden = !select.value;
}

function syncScenarioToUrl() {
  const url = new URL(window.location.href);
  const selected = $('scenario').value;
  if (selected) url.searchParams.set('scenario', selected);
  else url.searchParams.delete('scenario');
  window.history.replaceState(null, '', url);
}

function parseRoutingLink(rawUrl) {
  const url = new URL(rawUrl);
  let locations = url.searchParams.getAll('loc').map(value => value.split(',').map(Number));
  if (!locations.length && ['openstreetmap.org', 'www.openstreetmap.org'].includes(url.hostname)) {
    locations = (url.searchParams.get('route') || '').split(';').filter(Boolean).map(value => value.split(',').map(Number));
  }
  if (!['routing.openstreetmap.de', 'openstreetmap.org', 'www.openstreetmap.org'].includes(url.hostname) || locations.length < 2 ||
      locations.some(point => point.length !== 2 || !point.every(Number.isFinite))) {
    throw new Error('Paste a routing.openstreetmap.de link with loc= points or an openstreetmap.org directions link with route= points.');
  }
  return locations;
}

function applyCustomRoute(rawUrl, actionButton = null) {
  const locations = parseRoutingLink(rawUrl);
  const first = locations[0], last = locations[locations.length - 1];
  $('start_lat').value = first[0]; $('start_lon').value = first[1];
  $('end_lat').value = last[0]; $('end_lon').value = last[1];
  $('scenario_description').textContent = locations.length > 2
    ? `Loaded the first and last of ${locations.length} points. Intermediate waypoints are not supported yet.`
    : 'Loaded route endpoints from the routing link.';
  load(null, actionButton, 'Loading route from link…');
}

function showScenarioSelection() {
  const selected = $('scenario').value;
  syncScenarioToUrl();
  const editor = $('custom_route_editor');
  $('scenario_delete').hidden = !selected.startsWith('custom:');
  if (selected.startsWith('custom:')) {
    const route = savedCustomRoutes.find(item => `custom:${item.id}` === selected);
    if (!route) return;
    selectedCustomRouteId = route.id;
    editor.hidden = true;
    $('scenario_delete').hidden = false;
    $('scenario_description').textContent = 'Saved custom route.';
    applyCustomRoute(route.url);
    return;
  }
  selectedCustomRouteId = null;
  editor.hidden = true;
  const scenario = builtInScenarios.find(item => item.id === selected);
  if (!scenario) return;
  $('start_lat').value = scenario.start.latitude;
  $('start_lon').value = scenario.start.longitude;
  $('end_lat').value = scenario.end.latitude;
  $('end_lon').value = scenario.end.longitude;
  $('scenario_description').textContent = scenario.description;
  load();
}

function saveCustomRoute() {
  try {
    const name = $('custom_route_name').value.trim();
    const url = $('route_url').value.trim();
    parseRoutingLink(url);
    if (!name) throw new Error('Enter a name for this custom route before saving.');
    const id = selectedCustomRouteId || `${Date.now().toString(36)}-${Math.random().toString(36).slice(2, 8)}`;
    const saved = {id, name, url};
    savedCustomRoutes = [...savedCustomRoutes.filter(route => route.id !== id), saved];
    localStorage.setItem(CUSTOM_ROUTES_STORAGE_KEY, JSON.stringify(savedCustomRoutes));
    selectedCustomRouteId = id;
    populateScenarioOptions(`custom:${id}`);
    syncScenarioToUrl();
    $('custom_route_editor').hidden = true;
    $('scenario_delete').hidden = false;
    $('scenario_description').textContent = 'Saved in this browser’s custom route list.';
    applyCustomRoute(url);
  } catch (error) {
    $('status').textContent = error.message;
    $('status').className = 'mt-3 rounded-lg bg-[#0d1319] p-3 text-[13px] text-[#9aa8b6] border-l-[3px] border-[#ef5350] text-[#ffb4b0]';
  }
}

function startNewCustomRoute() {
  selectedCustomRouteId = null;
  $('custom_route_editor').hidden = false;
  $('custom_route_name').value = '';
  $('route_url').value = '';
  $('scenario_delete').hidden = true;
  $('scenario_description').textContent = 'Paste a routing link, load it, then save it as a custom scenario.';
  $('custom_route_name').focus();
}

function removeSelectedScenario() {
  const selected = $('scenario').value;
  if (!selected) return;
  if (selected.startsWith('custom:')) {
    const routeId = selected.slice('custom:'.length);
    savedCustomRoutes = savedCustomRoutes.filter(route => route.id !== routeId);
    selectedCustomRouteId = null;
  } else {
    removedBuiltInScenarioIds = [...new Set([...removedBuiltInScenarioIds, selected])];
  }
  try {
    localStorage.setItem(CUSTOM_ROUTES_STORAGE_KEY, JSON.stringify(savedCustomRoutes));
    localStorage.setItem(REMOVED_SCENARIOS_STORAGE_KEY, JSON.stringify(removedBuiltInScenarioIds));
  } catch (_) {
    $('status').textContent = 'Could not update scenarios in browser storage.';
  }
  populateScenarioOptions('');
  syncScenarioToUrl();
  if ($('scenario').value) showScenarioSelection();
  else {
    $('custom_route_editor').hidden = true;
    $('scenario_delete').hidden = true;
    $('scenario_description').textContent = 'No scenarios saved. Use + to add a custom route.';
  }
}

function fmt(v, digits=0) { return v === null || v === undefined ? '--' : Number(v).toFixed(digits); }

function speedColor(kph) {
  const stops = [
    [0, [239, 83, 80]], [50, [242, 164, 58]], [80, [250, 204, 21]],
    [115, [66, 211, 146]], [150, [91, 192, 235]],
  ];
  const value = Math.max(0, Math.min(150, Number(kph) || 0));
  let upper = stops.findIndex(stop => stop[0] >= value);
  if (upper <= 0) upper = 1;
  const [lowValue, lowColor] = stops[upper - 1];
  const [highValue, highColor] = stops[upper];
  const t = (value - lowValue) / (highValue - lowValue);
  return `rgb(${lowColor.map((channel, i) => Math.round(channel + (highColor[i] - channel) * t)).join(',')})`;
}

function renderSpeedSigns(svg, ways, atDistance, x, y, layer, zoomFactor) {
  const key = layer === 'raw' ? 'osm_kph' : 'resolved_kph';
  let previousLabel = null;
  let previousMarker = null;
  for (const way of ways) {
    const kph = way[key];
    if (kph === null || kph === undefined || !Number.isFinite(Number(kph))) continue;
    const unlimited = way.tag?.trim().toLowerCase() === 'none' || Number(kph) === 145;
    const label = unlimited ? '∞' : `${Math.round(Number(kph))}`;
    if (label === previousLabel) continue;
    const point = atDistance(way.start_m);
    const markerX = x(point[0]), markerY = y(point[1]);
    // Drop labels that would collide on screen. Zooming in naturally makes more room for signs.
    if (previousMarker && Math.hypot(markerX - previousMarker.x, markerY - previousMarker.y) * zoomFactor < 36) continue;
    previousLabel = label;
    previousMarker = {x: markerX, y: markerY};
    const group = document.createElementNS(SVG_NS, 'g');
    group.setAttribute('data-map-fixed-x', `${markerX}`);
    group.setAttribute('data-map-fixed-y', `${markerY}`);
    // Keep sign glyphs readable at a constant screen size while their route positions zoom with the map.
    group.setAttribute('transform', `translate(${markerX} ${markerY}) scale(${1 / zoomFactor})`);
    if (unlimited) {
      // German sign 282, matching SpeedLimitRenderer._render_unlimited in the on-road UI.
      const radius = 12;
      const disc = document.createElementNS(SVG_NS, 'circle');
      disc.setAttribute('r', `${radius}`); disc.setAttribute('fill', '#fff');
      group.appendChild(disc);
      const ring = document.createElementNS(SVG_NS, 'circle');
      ring.setAttribute('r', `${radius * 0.91}`); ring.setAttribute('fill', 'none');
      ring.setAttribute('stroke', '#11161c'); ring.setAttribute('stroke-width', `${radius * 0.06}`);
      group.appendChild(ring);
      for (const offset of [-0.12, -0.06, 0, 0.06, 0.12]) {
        const normal = offset * radius;
        const halfChord = Math.sqrt((radius * 0.88) ** 2 - normal ** 2);
        const cx = normal / Math.sqrt(2), cy = normal / Math.sqrt(2), delta = halfChord / Math.sqrt(2);
        const stripe = document.createElementNS(SVG_NS, 'line');
        stripe.setAttribute('x1', `${cx - delta}`); stripe.setAttribute('y1', `${cy + delta}`);
        stripe.setAttribute('x2', `${cx + delta}`); stripe.setAttribute('y2', `${cy - delta}`);
        stripe.setAttribute('stroke', '#11161c'); stripe.setAttribute('stroke-width', `${radius * 0.06}`);
        group.appendChild(stripe);
      }
    } else {
      const sign = document.createElementNS(SVG_NS, 'circle');
      sign.setAttribute('r', '12'); sign.setAttribute('fill', '#fff');
      sign.setAttribute('stroke', '#d83b42'); sign.setAttribute('stroke-width', '3');
      group.appendChild(sign);
      const text = document.createElementNS(SVG_NS, 'text');
      text.setAttribute('x', '0'); text.setAttribute('y', '3.5'); text.setAttribute('fill', '#11161c');
      text.setAttribute('font-size', label.length > 2 ? '8' : '10'); text.setAttribute('font-weight', '800');
      text.setAttribute('text-anchor', 'middle'); text.textContent = label;
      group.appendChild(text);
    }
    const tip = document.createElementNS(SVG_NS, 'title');
    tip.textContent = `${layer === 'raw' ? 'OSM tagged' : 'mapd-resolved'} speed limit: ${unlimited ? 'unlimited' : `${label} km/h`}`;
    group.appendChild(tip);
    svg.appendChild(group);
  }
}

function renderMap(route, ways=[], layer='raw', zoomFactor=1, speedProfile=null) {
  const renderId = ++mapRenderId;
  const box = $('map');
  box.innerHTML = '';
  if (!route || route.coordinates.length < 2) { box.textContent = 'Route map unavailable.'; return; }
  const pts = route.coordinates;
  const lons = pts.map(p => p[0]), lats = pts.map(p => p[1]);
  const minLon = Math.min(...lons), maxLon = Math.max(...lons), minLat = Math.min(...lats), maxLat = Math.max(...lats);
  const w = Math.max(320, Math.round(box.clientWidth || 640));
  const h = Math.max(180, Math.round(box.clientHeight || 260));
  const pad = Math.min(36, Math.round(Math.min(w, h) * 0.14)), tileSize = 256;
  const mercX = lon => (lon + 180) / 360;
  const mercY = lat => (1 - Math.asinh(Math.tan(Math.max(-85, Math.min(85, lat)) * Math.PI / 180)) / Math.PI) / 2;
  const midLat = (minLat + maxLat) / 2;
  const spanMetersX = Math.max((maxLon - minLon) * 111320 * Math.cos(midLat * Math.PI / 180), 10);
  const spanMetersY = Math.max((maxLat - minLat) * 111320, 10);
  const metersPerPixel = Math.max(spanMetersX / (w - 2 * pad), spanMetersY / (h - 2 * pad));
  // Keep the source tile level stable while the user zooms. Scaling the cached level avoids
  // cancelling in-flight tile requests on every wheel event, which leaves blank map patches.
  const zoom = Math.max(2, Math.min(19, Math.ceil(
    Math.log2(156543.03392 * Math.max(0.05, Math.cos(midLat * Math.PI / 180)) / metersPerPixel))));
  const world = tileSize * 2 ** zoom;
  const projected = pts.map(p => [mercX(p[0]) * world, mercY(p[1]) * world]);
  const minX = Math.min(...projected.map(p => p[0])), maxX = Math.max(...projected.map(p => p[0]));
  const minY = Math.min(...projected.map(p => p[1])), maxY = Math.max(...projected.map(p => p[1]));
  const scale = Math.min((w - 2*pad) / Math.max(maxX-minX, 1), (h - 2*pad) / Math.max(maxY-minY, 1));
  const viewMinX = (minX + maxX) / 2 - w / (2 * scale);
  const viewMinY = (minY + maxY) / 2 - h / (2 * scale);
  const x = lon => (mercX(lon) * world - viewMinX) * scale;
  const y = lat => (mercY(lat) * world - viewMinY) * scale;
  const metersPerDegree = 2 * Math.PI * 6371008.8 / 360;
  const routeDistances = [0];
  for (let i = 1; i < pts.length; i++) {
    const latMid = (pts[i - 1][1] + pts[i][1]) / 2 * Math.PI / 180;
    const dx = (pts[i][0] - pts[i - 1][0]) * Math.cos(latMid) * metersPerDegree;
    const dy = (pts[i][1] - pts[i - 1][1]) * metersPerDegree;
    routeDistances.push(routeDistances[i - 1] + Math.hypot(dx, dy));
  }
  const atDistance = d => {
    let i = routeDistances.findIndex(v => v >= d);
    if (i < 0) return pts[pts.length - 1];
    if (i === 0) return pts[0];
    const t = (d - routeDistances[i - 1]) / Math.max(routeDistances[i] - routeDistances[i - 1], 1e-6);
    return [pts[i - 1][0] + t * (pts[i][0] - pts[i - 1][0]), pts[i - 1][1] + t * (pts[i][1] - pts[i - 1][1])];
  };
  const svg = document.createElementNS(SVG_NS, 'svg');
  svg.setAttribute('viewBox', `0 0 ${w} ${h}`); svg.setAttribute('width', '100%'); svg.setAttribute('height', '100%');
  svg.style.position = 'absolute'; svg.style.inset = '0'; svg.style.zIndex = '1';
  const tileLayer = document.createElement('div');
  tileLayer.style.cssText = 'position:absolute;inset:0;overflow:hidden;pointer-events:none';
  box.appendChild(tileLayer);
  const maxTile = 2 ** zoom - 1;
  const tileMinX = Math.max(0, Math.floor(viewMinX / tileSize));
  const tileMaxX = Math.min(maxTile, Math.floor((viewMinX + w / scale) / tileSize));
  const tileMinY = Math.max(0, Math.floor(viewMinY / tileSize));
  const tileMaxY = Math.min(maxTile, Math.floor((viewMinY + h / scale) / tileSize));
  const tiles = [];
  for (let tx = tileMinX; tx <= tileMaxX; tx++) for (let ty = tileMinY; ty <= tileMaxY; ty++) {
    const tile = document.createElement('img');
    tile.alt = '';
    tile.decoding = 'async';
    tile.referrerPolicy = 'strict-origin-when-cross-origin';
    tile.style.cssText = `position:absolute;left:${(tx * tileSize - viewMinX) * scale}px;top:${(ty * tileSize - viewMinY) * scale}px;width:${tileSize * scale}px;height:${tileSize * scale}px;max-width:none`;
    tileLayer.appendChild(tile);
    tiles.push({image: tile, url: `/tiles/${zoom}/${tx}/${ty}.png`, retries: 0});
  }
  // Keep tile traffic bounded. Starting every tile request together can cause public tile
  // servers or browser privacy filters to drop most of a route's map at once.
  let nextTile = 0, activeTiles = 0, loadedTiles = 0, failedTiles = 0;
  const maxConcurrentTiles = 4;
  const setTileSummary = () => {
    if (renderId !== mapRenderId) return;
    mapTileSummary = `Map tiles: ${loadedTiles}/${tiles.length} loaded${failedTiles ? `, ${failedTiles} failed` : ''}.`;
    updateMapLayerStatus();
  };
  const loadTile = item => {
    item.image.onload = () => {
      if (renderId !== mapRenderId) return;
      activeTiles--;
      loadedTiles++;
      setTileSummary();
      pumpTiles();
    };
    item.image.onerror = () => {
      if (renderId !== mapRenderId) return;
      if (item.retries < 1) {
        item.retries++;
        setTimeout(() => {
          if (renderId === mapRenderId) loadTile(item);
        }, 500);
        return;
      }
      activeTiles--;
      failedTiles++;
      setTileSummary();
      pumpTiles();
    };
    item.image.src = item.url;
  };
  const pumpTiles = () => {
    while (activeTiles < maxConcurrentTiles && nextTile < tiles.length) {
      activeTiles++;
      loadTile(tiles[nextTile++]);
    }
    setTileSummary();
  };
  if (tiles.length) pumpTiles();
  else mapTileSummary = 'No map tiles in view.';
  const path = document.createElementNS(SVG_NS, 'polyline');
  path.setAttribute('points', pts.map(p => `${x(p[0]).toFixed(1)},${y(p[1]).toFixed(1)}`).join(' '));
  path.setAttribute('fill', 'none'); path.setAttribute('stroke', '#8ea6bb'); path.setAttribute('stroke-width', '5');
  path.setAttribute('vector-effect', 'non-scaling-stroke');
  path.setAttribute('stroke-linecap', 'round'); path.setAttribute('stroke-linejoin', 'round');
  svg.appendChild(path);
  if (layer === 'final_target' && speedProfile?.distances_m?.length && speedProfile?.target_ms?.length) {
    const sampleSpeed = distance => {
      const ds = speedProfile.distances_m, values = speedProfile.target_ms;
      let lo = 0, hi = ds.length - 1;
      while (lo < hi) {
        const mid = Math.floor((lo + hi) / 2);
        if (ds[mid] < distance) lo = mid + 1; else hi = mid;
      }
      if (lo === 0) return Number.isFinite(values[0]) ? values[0] * 3.6 : null;
      const a = lo - 1, b = lo;
      if (!Number.isFinite(values[a]) || !Number.isFinite(values[b])) return null;
      const t = (distance - ds[a]) / Math.max(ds[b] - ds[a], 1e-6);
      return (values[a] + t * (values[b] - values[a])) * 3.6;
    };
    for (let i = 1; i < pts.length; i++) {
      const speedA = sampleSpeed(routeDistances[i - 1]), speedB = sampleSpeed(routeDistances[i]);
      if (speedA === null || speedB === null) continue;
      const line = document.createElementNS(SVG_NS, 'polyline');
      line.setAttribute('points', `${x(pts[i - 1][0]).toFixed(1)},${y(pts[i - 1][1]).toFixed(1)} ${x(pts[i][0]).toFixed(1)},${y(pts[i][1]).toFixed(1)}`);
      line.setAttribute('fill', 'none'); line.setAttribute('stroke', speedColor((speedA + speedB) / 2));
      line.setAttribute('stroke-width', '8'); line.setAttribute('stroke-linecap', 'round');
      line.setAttribute('vector-effect', 'non-scaling-stroke');
      line.setAttribute('stroke-linejoin', 'round'); line.setAttribute('opacity', '0.96'); svg.appendChild(line);
      const tip = document.createElementNS(SVG_NS, 'title');
      tip.textContent = `Final route target: ${Math.round((speedA + speedB) / 2)} km/h`;
      line.appendChild(tip);
    }
  } else {
    const layerKey = layer === 'resolved' ? 'resolved_kph' : 'osm_kph';
    for (const way of ways) {
      if (way[layerKey] === null || way[layerKey] === undefined) continue;
      const segment = [atDistance(way.start_m)];
      for (let i = 1; i < pts.length - 1; i++) {
        if (routeDistances[i] > way.start_m && routeDistances[i] < way.end_m) segment.push(pts[i]);
      }
      segment.push(atDistance(way.end_m));
      const line = document.createElementNS(SVG_NS, 'polyline');
      line.setAttribute('points', segment.map(p => `${x(p[0]).toFixed(1)},${y(p[1]).toFixed(1)}`).join(' '));
      line.setAttribute('fill', 'none'); line.setAttribute('stroke', speedColor(way[layerKey])); line.setAttribute('stroke-width', '8');
      line.setAttribute('vector-effect', 'non-scaling-stroke');
      line.setAttribute('stroke-linecap', 'round'); line.setAttribute('stroke-linejoin', 'round');
      line.setAttribute('opacity', '0.95'); svg.appendChild(line);
      const tip = document.createElementNS(SVG_NS, 'title');
      tip.textContent = `OSM way ${way.way_id}: ${way.tag === 'none' ? 'unlimited' : (way.osm_kph ?? 'unknown') + ' km/h'}; ` +
        `mapd resolved ${way.resolved_kph === 145 ? 'unlimited marker (145) → recommended 130 km/h' : (way.resolved_kph ?? 'unknown') + ' km/h'}`;
      line.appendChild(tip);
    }
  }
  const marker = (p, color, label) => {
    const markerX = x(p[0]), markerY = y(p[1]);
    const group = document.createElementNS(SVG_NS, 'g');
    group.setAttribute('data-map-fixed-x', `${markerX}`);
    group.setAttribute('data-map-fixed-y', `${markerY}`);
    group.setAttribute('transform', `translate(${markerX} ${markerY}) scale(${1 / mapZoomFactor})`);
    const c = document.createElementNS(SVG_NS, 'circle');
    c.setAttribute('r', '6'); c.setAttribute('fill', color);
    group.appendChild(c);
    const t = document.createElementNS(SVG_NS, 'text');
    t.setAttribute('x', '18'); t.setAttribute('y', '18'); t.setAttribute('fill', '#e8eef5'); t.setAttribute('font-size', '13');
    t.textContent = label; group.appendChild(t);
    svg.appendChild(group);
  };
  marker(pts[0], '#e8eef5', 'start'); marker(pts[pts.length - 1], '#e8eef5', 'end');
  renderSpeedSigns(svg, ways, atDistance, x, y, layer === 'final_target' ? 'resolved' : layer, mapZoomFactor);
  const cursorHalo = document.createElementNS(SVG_NS, 'circle');
  cursorHalo.setAttribute('r', `${11 / mapZoomFactor}`); cursorHalo.setAttribute('fill', '#11161c'); cursorHalo.setAttribute('stroke', '#fff');
  cursorHalo.setAttribute('stroke-width', `${3 / mapZoomFactor}`); cursorHalo.style.display = 'none'; svg.appendChild(cursorHalo);
  const cursor = document.createElementNS(SVG_NS, 'circle');
  cursor.setAttribute('r', `${5 / mapZoomFactor}`); cursor.setAttribute('fill', '#ef5350'); cursor.style.display = 'none'; svg.appendChild(cursor);
  updateMapCursor = distance => {
    if (distance === null || distance === undefined) {
      cursorHalo.style.display = 'none'; cursor.style.display = 'none'; return;
    }
    const point = atDistance(Math.max(0, Math.min(distance, routeDistances[routeDistances.length - 1])));
    for (const dot of [cursorHalo, cursor]) {
      dot.setAttribute('cx', x(point[0])); dot.setAttribute('cy', y(point[1])); dot.style.display = '';
    }
  };
  const title = document.createElementNS(SVG_NS, 'text');
  title.setAttribute('x', '14'); title.setAttribute('y', '20'); title.setAttribute('fill', '#9aa8b6'); title.setAttribute('font-size', '12');
  title.textContent = '© OpenStreetMap contributors';
  title.setAttribute('style', 'paint-order:stroke;stroke:#11161c;stroke-width:3px');

  // Pan the map and every overlay together so the route, speed tags, and hover marker stay aligned.
  const mapContent = document.createElementNS(SVG_NS, 'g');
  while (svg.firstChild) mapContent.appendChild(svg.firstChild);
  svg.appendChild(mapContent);
  svg.appendChild(title);
  const applyPan = () => {
    const zoomOffsetX = w * (1 - mapZoomFactor) / 2;
    const zoomOffsetY = h * (1 - mapZoomFactor) / 2;
    const tx = mapPan.x + zoomOffsetX, ty = mapPan.y + zoomOffsetY;
    mapContent.setAttribute('transform', `translate(${tx} ${ty}) scale(${mapZoomFactor})`);
    mapContent.querySelectorAll('[data-map-fixed-x]').forEach(group => {
      group.setAttribute('transform', `translate(${group.dataset.mapFixedX} ${group.dataset.mapFixedY}) scale(${1 / mapZoomFactor})`);
    });
    cursorHalo.setAttribute('r', `${11 / mapZoomFactor}`);
    cursorHalo.setAttribute('stroke-width', `${3 / mapZoomFactor}`);
    cursor.setAttribute('r', `${5 / mapZoomFactor}`);
    tileLayer.style.transformOrigin = '0 0';
    tileLayer.style.transform = `translate(${tx}px, ${ty}px) scale(${mapZoomFactor})`;
  };
  applyMapTransform = applyPan;
  applyPan();
  svg.style.cursor = 'grab';
  svg.style.touchAction = 'none';
  let drag = null;
  svg.addEventListener('pointerdown', event => {
    if (event.button !== 0) return;
    const rect = svg.getBoundingClientRect();
    drag = {id: event.pointerId, x: event.clientX, y: event.clientY,
      panX: mapPan.x, panY: mapPan.y, sx: w / rect.width, sy: h / rect.height};
    svg.setPointerCapture(event.pointerId);
    svg.style.cursor = 'grabbing';
  });
  svg.addEventListener('pointermove', event => {
    if (!drag || event.pointerId !== drag.id) return;
    mapPan = {x: drag.panX + (event.clientX - drag.x) * drag.sx,
      y: drag.panY + (event.clientY - drag.y) * drag.sy};
    applyPan();
  });
  const stopDrag = event => {
    if (drag && event.pointerId === drag.id) {
      drag = null;
      svg.style.cursor = 'grab';
    }
  };
  svg.addEventListener('pointerup', stopDrag);
  svg.addEventListener('pointercancel', stopDrag);
  svg.addEventListener('wheel', event => {
    event.preventDefault();
    const next = Math.max(1, Math.min(4, mapZoomFactor + (event.deltaY < 0 ? 0.2 : -0.2)));
    if (next !== mapZoomFactor) {
      mapZoomFactor = next;
      if (applyMapTransform) applyMapTransform();
    }
  }, {passive: false});
  box.appendChild(svg);
}

function renderChart(data) {
  const box = $('chart');
  const distances = data.distances_m;
  const routeEnd = Number(data.route?.length_m) || (distances.length ? Number(distances[distances.length - 1]) : 0) || 1;
  const maxInputDistance = Math.max(1, Math.floor(routeEnd));
  $('chart_from').max = maxInputDistance; $('chart_to').max = maxInputDistance;
  let distanceMin = Number($('chart_from').value);
  let distanceMax = Number($('chart_to').value);
  if (!Number.isFinite(distanceMin)) distanceMin = 0;
  if (!Number.isFinite(distanceMax) || distanceMax <= 0) distanceMax = routeEnd;
  if (distanceMax >= maxInputDistance) distanceMax = routeEnd;
  distanceMin = Math.max(0, Math.min(distanceMin, Math.max(0, routeEnd - 1)));
  distanceMax = Math.max(distanceMin + 1, Math.min(distanceMax, routeEnd));
  $('chart_from').value = Math.floor(distanceMin);
  $('chart_to').value = Math.floor(distanceMax);
  const rangeTrack = document.querySelector('.distance-range-inputs');
  rangeTrack.style.setProperty('--range-start', `${distanceMin / routeEnd * 100}%`);
  rangeTrack.style.setProperty('--range-end', `${distanceMax / routeEnd * 100}%`);
  updateChartRangeTooltip();
  if (chartInstance) chartInstance.destroy();
  box.innerHTML = '<canvas aria-label="Speed targets by route distance"></canvas>';
  const canvas = box.querySelector('canvas');
  const series = [
    {key: 'OSM_raw', label: 'OSM limits', color: '#8a96a3', order: 4, dash: [3, 3]},
    {key: 'OSM_resolved', label: 'mapd limits', color: '#c792ea', order: 3, width: 3},
    {key: 'C_desired', label: 'Curve target', color: '#42d392', order: 2},
    {key: 'D_effective', label: 'Final target', color: '#5bc0eb', order: 1, width: 4, dash: [10, 4]},
  ];
  const points = values => distances.map((x, i) => ({x, y: Number.isFinite(values[i]) ? values[i] * 3.6 : null}));
  const allValues = series.flatMap(s => data.layers[s.key].values_ms.filter(Number.isFinite).map(v => v * 3.6));
  const yMin = Math.max(0, Math.floor(Math.min(...allValues) / 10) * 10);
  const yMax = Math.max(yMin + 10, Math.ceil(Math.max(...allValues) / 10) * 10);
  chartInstance = new Chart(canvas, {
    type: 'line',
    data: {datasets: series.map(s => ({
      label: s.label, data: points(data.layers[s.key].values_ms), borderColor: s.color, backgroundColor: s.color,
      borderWidth: s.width || 2, borderDash: s.dash || [], order: s.order, pointRadius: 0, pointHoverRadius: 4,
      tension: 0, spanGaps: false, parsing: false,
    }))},
    options: {
      responsive: true, maintainAspectRatio: false, animation: false,
      interaction: {mode: 'nearest', axis: 'x', intersect: false},
      plugins: {
        legend: {display: true, position: 'bottom', labels: {color: '#c4ced8', usePointStyle: true, boxWidth: 18},
          onClick: Chart.defaults.plugins.legend.onClick},
        tooltip: {enabled: false},
      },
      scales: {
        x: {type: 'linear', min: distanceMin, max: distanceMax,
          ticks: {color: '#9aa8b6', callback: value => `${Math.round(value)} m`}, grid: {color: '#2b3743'}},
        y: {min: yMin, max: yMax,
          ticks: {color: '#9aa8b6', callback: value => `${value} km/h`}, grid: {color: '#2b3743'}},
      },
      onHover: (event, _active, chart) => {
        const distance = chart.scales.x.getValueForPixel(event.x);
        if (!Number.isFinite(distance)) return;
        if (updateMapCursor) updateMapCursor(distance);
        let lo = 0, hi = distances.length - 1;
        while (lo < hi) {
          const mid = Math.floor((lo + hi) / 2);
          if (distances[mid] < distance) lo = mid + 1; else hi = mid;
        }
        if (lo > 0 && Math.abs(distances[lo - 1] - distance) < Math.abs(distances[lo] - distance)) lo--;
        const values = series.map(item => {
          const value = data.layers[item.key].values_ms[lo];
          return `${item.label}: ${Number.isFinite(value) ? `${(value * 3.6).toFixed(1)} km/h` : 'no data'}`;
        });
        $('chart_hover').textContent = `${Math.round(distance)} m · ${values.join(' · ')}`;
      },
    },
  });
  canvas.addEventListener('mouseleave', () => {
    if (updateMapCursor) updateMapCursor(null);
    $('chart_hover').textContent = 'Hover over the chart to read target values.';
  });
}

function renderWays(ways) {
  const esc = v => String(v ?? '').replaceAll('&','&amp;').replaceAll('<','&lt;');
  if (!ways.length) {
    $('ways_summary').textContent = 'OSM way details · no matched ways';
    $('ways').innerHTML = '';
    return;
  }
  const numeric = ways.filter(w => w.osm_kph !== null);
  const changes = numeric.filter((w, i) => i === 0 || w.resolved_kph !== numeric[i - 1].resolved_kph).length;
  const gaps = ways.length - numeric.length;
  $('ways_summary').textContent = `OSM way details · ${ways.length} matched ways · ${changes} speed changes · ${gaps} unknown`;
  $('ways').innerHTML = '<tr><th>From–to (m)</th><th>OSM way</th><th>Road</th><th class="num">OSM</th><th class="num">mapd</th></tr>' +
    ways.map(w => `<tr class="${w.suppressed ? 'suppressed' : (w.osm_kph === null ? 'gap' : '')}">` +
      `<td>${Math.round(w.start_m)}–${Math.round(w.end_m)}</td>` +
      `<td><a href="https://www.openstreetmap.org/way/${esc(w.way_id)}" target="_blank" rel="noopener" style="color:inherit">${esc(w.way_id)}</a></td>` +
      `<td>${esc([w.ref, w.highway, w.lanes ? `${w.lanes} lanes` : '', w.width_m ? `${fmt(w.width_m, 1)} m` : '', w.surface].filter(Boolean).join(' · '))}</td>` +
      `<td class="num">${w.tag === 'none' ? 'none (unlimited)' : (w.tag && w.tag !== String(w.tagged_kph) ? esc(w.tag) :
        (w.osm_kph === null ? esc(w.tag || '—') : fmt(w.osm_kph) + ' km/h'))}</td>` +
      `<td class="num">${w.resolved_kph === null ? '—' : fmt(w.resolved_kph) + ' km/h'}</td></tr>`).join('');
}

function showLoadingStatus(message) {
  $('global_loading_text').textContent = message;
  $('global_loading').hidden = false;
  $('status').hidden = true;
}

async function load(event, actionButton = null, loadingMessage = 'Loading route…') {
  if (event) event.preventDefault();
  const actionLabel = actionButton?.textContent;
  if (actionButton) {
    actionButton.disabled = true;
    actionButton.setAttribute('aria-busy', 'true');
    actionButton.innerHTML = '<span class="inline-flex items-center gap-2"><svg class="loading-spinner h-4 w-4" viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="9" fill="none" stroke="currentColor" stroke-width="3" stroke-dasharray="42 15"/></svg>Loading…</span>';
  }
  showLoadingStatus(loadingMessage);
  const q = new URLSearchParams({
    start_lat: $('start_lat').value, start_lon: $('start_lon').value,
    end_lat: $('end_lat').value, end_lon: $('end_lon').value,
    cruise_kph: 145,
    policy: previewSettings?.policy || 'map_data_only',
    lookahead_down: $('lookahead_down').value, lookahead_up: $('lookahead_up').value,
    offset_kph: $('offset_kph').value, offset_percent: $('offset_percent').value,
    speed_limits_enabled: previewSettings?.speed_limits_enabled ?? true,
    curve_speed_factor: $('curve_factor').value,
    curve_lookahead_factor: $('curve_lookahead').value,
    curve_preview_delay_s: $('curve_preview_delay').value,
    terrain_aware: true,
  });
  try {
    const res = await fetch('/api/route?' + q.toString());
    const data = await res.json();
    if (!data.ok) {
      $('status').textContent = data.status + '\\nCredentials: ' + (data.credentials || 'backend only');
      $('status').hidden = false;
      $('status').className = 'mt-3 rounded-lg bg-[#0d1319] p-3 text-[13px] text-[#9aa8b6] border-l-[3px] border-[#ef5350] text-[#ffb4b0]';
      $('map').innerHTML = '<div style="color:#9aa8b6;padding:18px">No route to draw.</div>';
      $('chart').innerHTML = '';
      $('ways').innerHTML = '';
      return;
    }
    current = data;
    const routeEnd = Math.max(1, Math.floor(data.route.length_m));
    $('chart_from').max = routeEnd;
    $('chart_to').max = routeEnd;
    $('chart_from').value = 0;
    $('chart_to').value = routeEnd;
    $('status').textContent = data.status;
    $('status').hidden = false;
    $('status').className = 'mt-3 rounded-lg bg-[#0d1319] p-3 text-[13px] text-[#9aa8b6] border-l-[3px] border-emerald-400';
    mapPan = {x: 0, y: 0};
    renderMap(data.route, data.osm.ways, $('map_layer').value, mapZoomFactor,
      {distances_m: data.distances_m, target_ms: data.layers.D_effective.values_ms});
    renderChart(data);
    renderWays(data.osm.ways);
    updateMapLayerStatus();
  } catch (err) {
    $('status').textContent = 'Preview request failed: ' + err;
    $('status').hidden = false;
    $('status').className = 'mt-3 rounded-lg bg-[#0d1319] p-3 text-[13px] text-[#9aa8b6] border-l-[3px] border-[#ef5350] text-[#ffb4b0]';
  } finally {
    $('global_loading').hidden = true;
    if (actionButton) {
      actionButton.disabled = false;
      actionButton.removeAttribute('aria-busy');
      actionButton.textContent = actionLabel;
    }
  }
}

$('form').addEventListener('submit', load);
$('form').addEventListener('input', event => {
  if (['scenario', 'route_url', 'custom_route_name'].includes(event.target.id)) return;
  clearTimeout(loadTimer);
  loadTimer = setTimeout(() => load(), 450);
});
$('scenario').addEventListener('change', showScenarioSelection);
$('scenario_add').addEventListener('click', startNewCustomRoute);
$('route_save').addEventListener('click', saveCustomRoute);
$('scenario_delete').addEventListener('click', removeSelectedScenario);
$('curve_preview_delay').addEventListener('input', () => {
  clearTimeout(loadTimer);
  loadTimer = setTimeout(() => load(), 450);
});
function updateMapLayerStatus() {
  const layer = $('map_layer').value;
  const layerStatus = layer === 'final_target' ?
    `Preview target · ${current.layers.D_effective.source}.` : current.osm.lookup_status;
  $('map_layer_status').textContent = [layerStatus, mapTileSummary].filter(Boolean).join(' ');
}
$('map_layer').addEventListener('change', () => {
  if (!current) return;
  renderMap(current.route, current.osm.ways, $('map_layer').value, mapZoomFactor,
    {distances_m: current.distances_m, target_ms: current.layers.D_effective.values_ms});
  updateMapLayerStatus();
});
if (window.ResizeObserver) {
  new ResizeObserver(() => {
    if (!current) return;
    mapPan = {x: 0, y: 0};
    scheduleMapRender();
  }).observe($('map'));
}
let activeRangeHandle = null;
let rangePointerOver = false;
let rangeDragging = false;
function updateChartRangeTooltip() {
  const from = $('chart_from'), to = $('chart_to'), tooltip = $('chart_range_tooltip');
  const start = Math.floor(Number(from.value)), end = Math.floor(Number(to.value));
  const text = `${start}–${end} m`;
  from.title = `Chart start: ${start} m; chart end: ${end} m`;
  to.title = `Chart start: ${start} m; chart end: ${end} m`;
  tooltip.textContent = text;
  const handle = activeRangeHandle || from;
  const min = Number(handle.min), max = Number(handle.max);
  const position = (Number(handle.value) - min) / Math.max(1, max - min) * 100;
  tooltip.parentElement.style.setProperty('--tooltip-position', `${position}%`);
}
function showChartRangeTooltip(handle) {
  activeRangeHandle = handle;
  updateChartRangeTooltip();
  $('chart_range_tooltip').hidden = false;
}
function hideChartRangeTooltip() {
  if (!rangePointerOver && !rangeDragging && !['chart_from', 'chart_to'].includes(document.activeElement?.id)) {
    $('chart_range_tooltip').hidden = true;
  }
}
for (const handle of [$('chart_from'), $('chart_to')]) {
  handle.setAttribute('aria-describedby', 'chart_range_tooltip');
  handle.addEventListener('pointerenter', () => { rangePointerOver = true; showChartRangeTooltip(handle); });
  handle.addEventListener('pointerleave', () => { rangePointerOver = false; hideChartRangeTooltip(); });
  handle.addEventListener('pointerdown', () => { rangeDragging = true; showChartRangeTooltip(handle); });
  handle.addEventListener('focus', () => showChartRangeTooltip(handle));
  handle.addEventListener('blur', hideChartRangeTooltip);
}
document.addEventListener('pointerup', () => { rangeDragging = false; hideChartRangeTooltip(); });
const updateChartRange = event => {
  if (!current) return;
  showChartRangeTooltip(event.target);
  const from = $('chart_from'), to = $('chart_to');
  if (event.target === from && Number(from.value) >= Number(to.value)) {
    from.value = Math.max(Number(from.min), Number(to.value) - Number(from.step));
  } else if (event.target === to && Number(to.value) <= Number(from.value)) {
    to.value = Math.min(Number(to.max), Number(from.value) + Number(to.step));
  }
  renderChart(current);
};
$('chart_from').addEventListener('input', updateChartRange);
$('chart_to').addEventListener('input', updateChartRange);
async function initializePreview() {
  try {
    const response = await fetch('/api/defaults');
    previewSettings = await response.json();
    $('lookahead_down').value = previewSettings.lookahead_down;
    $('lookahead_up').value = previewSettings.lookahead_up;
    $('offset_kph').value = previewSettings.offset_kph;
    $('offset_percent').value = previewSettings.offset_percent;
    $('curve_factor').value = previewSettings.curve_speed_factor;
    $('curve_lookahead').value = previewSettings.curve_lookahead_factor;
    $('curve_preview_delay').value = previewSettings.curve_preview_delay_s;
    $('settings_source').textContent = `Resolver settings source: ${previewSettings.source}.`;
  } catch (_) {
    $('settings_source').textContent = 'Using preview defaults; device resolver settings could not be read.';
  }
  let scenarioLoaded = false;
  try {
    const response = await fetch('/api/scenarios');
    builtInScenarios = await response.json();
    savedCustomRoutes = readSavedCustomRoutes();
    const requestedScenario = new URLSearchParams(window.location.search).get('scenario');
    populateScenarioOptions(requestedScenario || $('scenario').value);
    syncScenarioToUrl();
    if ($('scenario').value) {
      showScenarioSelection();
      scenarioLoaded = true;
    }
  } catch (_) {
    $('scenario_description').textContent = 'Stored fixture routes';
  }
  if (!scenarioLoaded) load();
}
initializePreview();
</script>
</body>
</html>
"""


def main(port: int = 8765):
  server = ThreadingHTTPServer(("127.0.0.1", port), PreviewHandler)
  navigation_dir = Path(__file__).resolve().parent
  openpilot_dir = navigation_dir.parents[1]
  watched_files = (
    navigation_dir / "route_preview.py",
    navigation_dir / "route_profile.py",
    navigation_dir / "resolver_projection.py",
    navigation_dir / "route.py",
    openpilot_dir / "selfdrive/controls/lib/curve_speed.py",
    openpilot_dir / "sunnypilot/selfdrive/controls/lib/speed_limit/unlimited.py",
  )
  source_mtimes = {path: path.stat().st_mtime_ns for path in watched_files if path.exists()}
  server_thread = threading.Thread(target=server.serve_forever, daemon=True)
  server_thread.start()
  print(f"Route preview: http://127.0.0.1:{port}/ (fixture: {FIXTURE_PATH}; watching preview and route modules)")
  try:
    while server_thread.is_alive():
      time.sleep(0.5)
      changed_files = []
      for path in watched_files:
        try:
          updated_mtime = path.stat().st_mtime_ns
        except OSError:
          continue
        if path not in source_mtimes:
          source_mtimes[path] = updated_mtime
        elif updated_mtime != source_mtimes[path]:
          changed_files.append(path.name)
          source_mtimes[path] = updated_mtime
      if changed_files:
        print(f"Route preview source changed ({', '.join(changed_files)}); restarting server.", flush=True)
        server.shutdown()
        server.server_close()
        os.execv(sys.executable, getattr(sys, "orig_argv", [sys.executable, *sys.argv]))
  except KeyboardInterrupt:
    server.shutdown()
    server.server_close()


if __name__ == "__main__":
  main()
