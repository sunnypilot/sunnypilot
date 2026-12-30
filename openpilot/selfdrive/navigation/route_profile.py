"""Route-wide curve-aware speed profile.

This module is deliberately free of messaging/UI imports so navd, the longitudinal planner and the pre-drive preview
all run the same distance sampling, curvature, braking-envelope and posted-limit association code.
"""
from __future__ import annotations

import hashlib
from dataclasses import dataclass, field

import numpy as np

from openpilot.common.constants import CV
from openpilot.selfdrive.controls.lib.curve_speed import MAX_LAT_ACCEL
from openpilot.selfdrive.controls.lib.longitudinal_limits import MAX_COMFORT_ACCEL
from openpilot.selfdrive.navigation.route import cumulative_distance, local_meters

MAPBOX_SOURCE = "mapbox"
OSM_SOURCE = "osm"

SAMPLE_SPACING_M = 2.0
CURVATURE_WINDOW_M = 80.0
CURVATURE_SMOOTHING_M = 80.0
MIN_CURVE_EVENT_LENGTH_M = 100.0
MIN_CURVE_REDUCTION_MS = 1.0  # Ignore sub-3.6 km/h dips when measuring whether a curve is sustained.
MIN_SHORT_CURVE_TURN_RAD = float(np.deg2rad(60.0))
CURVATURE_EPS = 1e-6  # 1/m; tighter than any road vehicle can follow
MAX_CURVE_SPEED_MS = 60.0  # 216 km/h; effectively the no-curvature cap before the driver's cruise ceiling
MIN_CURVE_SPEED_MS = 2.0
# Match the existing map curve controller / longitudinal planner limits.
ROUTE_MAX_DECEL_MS2 = 1.2
ROUTE_MAX_JERK_MS3 = 0.6
ROUTE_MAX_ACCEL_MS2 = MAX_COMFORT_ACCEL
ROUTE_MATCH_MAX_LATERAL_M = 30.0
GRAVITY_MS2 = 9.80665
GRADE_SMOOTHING_M = 80.0


def _clean_route(route) -> np.ndarray:
  points = np.asarray(route, dtype=np.float64).reshape((-1, 2))
  if len(points) < 2:
    return np.empty((0, 2), dtype=np.float64)
  keep = np.r_[True, np.any(np.abs(np.diff(points, axis=0)) > 1e-10, axis=1)]
  return points[keep]


def route_id(route) -> str:
  """Stable id for the exact coordinates navd publishes on navRoute.

  navRoute stores float32 coordinates, so hash the same representation on both sides.
  """
  points = np.asarray(route, dtype=np.float64).reshape((-1, 2)).astype(np.float32)
  return hashlib.sha256(points.tobytes()).hexdigest()


def sample_route(route, spacing: float = SAMPLE_SPACING_M) -> tuple[np.ndarray, np.ndarray, np.ndarray]:
  """Resample a (longitude, latitude) route by distance with linear interpolation between vertices."""
  points = _clean_route(route)
  if len(points) == 0:
    empty = np.empty(0, dtype=np.float64)
    return empty, np.empty((0, 2)), empty
  distance = cumulative_distance(points)
  total = float(distance[-1])
  if total <= 0.0:
    empty = np.empty(0, dtype=np.float64)
    return empty, np.empty((0, 2)), empty
  sample_distance = np.arange(0.0, total, spacing, dtype=np.float64)
  if not len(sample_distance) or sample_distance[-1] < total:
    sample_distance = np.r_[sample_distance, total]
  lon = np.interp(sample_distance, distance, points[:, 0])
  lat = np.interp(sample_distance, distance, points[:, 1])
  return sample_distance, np.column_stack((lon, lat)), points


def compute_curvature(coordinates: np.ndarray, distances: np.ndarray, window_m: float = CURVATURE_WINDOW_M) -> np.ndarray:
  """Estimate sustained road curvature from net heading change across a distance window.

  Net heading change suppresses short S-shaped lateral route shifts (such as a lane transition) whose
  entry and exit bends largely cancel, while retaining a sustained road bend across the same window.
  """
  n = len(coordinates)
  curvature = np.zeros(n, dtype=np.float64)
  if n < 3:
    return curvature
  local = local_meters(coordinates, coordinates[0])
  half = max(1, int(round(window_m / max(float(np.median(np.diff(distances))), 1e-6) / 2)))
  for i in range(half, n - half):
    a = local[i - half]
    b = local[i]
    c = local[i + half]
    ab = np.linalg.norm(b - a)
    bc = np.linalg.norm(c - b)
    np.linalg.norm(a - c)
    if ab <= 1e-6 or bc <= 1e-6:
      continue
    incoming = (b - a) / ab
    outgoing = (c - b) / bc
    cross = incoming[0] * outgoing[1] - incoming[1] * outgoing[0]
    dot = float(np.clip(np.dot(incoming, outgoing), -1.0, 1.0))
    heading_change = abs(float(np.arctan2(cross, dot)))
    # Segment chord headings are centered halfway into each leg, so their separation is half the combined span.
    curvature[i] = 2.0 * heading_change / (ab + bc)
  # Route geometry can have vertex noise, so smooth curvature over a distance tied to road scale rather than a
  # handful of 2 m samples. This prevents isolated vertices from briefly lifting the curve speed cap.
  if n >= 3:
    spacing = max(float(np.median(np.diff(distances))), 1e-6)
    smooth_samples = max(3, int(round(CURVATURE_SMOOTHING_M / spacing)))
    if smooth_samples % 2 == 0:
      smooth_samples += 1
    curvature = np.convolve(curvature, np.ones(smooth_samples) / smooth_samples, mode="same")
  return curvature


def curve_speed_limit(curvature: np.ndarray, max_lateral_accel: float = MAX_LAT_ACCEL) -> np.ndarray:
  """Maximum speed that keeps lateral acceleration at or below the existing comfort limit."""
  safe = np.maximum(np.asarray(curvature, dtype=np.float64), CURVATURE_EPS)
  speed = np.sqrt(max_lateral_accel / safe)
  return np.clip(np.where(np.asarray(curvature) > CURVATURE_EPS, speed, MAX_CURVE_SPEED_MS), MIN_CURVE_SPEED_MS, MAX_CURVE_SPEED_MS)


def filter_short_curve_events(speeds: np.ndarray, distances: np.ndarray, cruise_ms: float,
                              min_length_m: float = MIN_CURVE_EVENT_LENGTH_M,
                              min_reduction_ms: float = MIN_CURVE_REDUCTION_MS,
                              curvature: np.ndarray | None = None) -> np.ndarray:
  """Ignore short route wiggles while retaining compact, substantial turns such as roundabouts."""
  curve = np.asarray(speeds, dtype=np.float64).copy()
  route_distances = np.asarray(distances, dtype=np.float64)
  if len(curve) < 2 or len(curve) != len(route_distances) or min_length_m <= 0.0:
    return curve
  route_curvature = None if curvature is None else np.asarray(curvature, dtype=np.float64)
  if route_curvature is not None and len(route_curvature) != len(curve):
    route_curvature = None

  active = curve < float(cruise_ms) - max(0.0, float(min_reduction_ms))
  indices = np.flatnonzero(active)
  if not len(indices):
    return curve
  groups = np.split(indices, np.flatnonzero(np.diff(indices) > 1) + 1)
  spacing = float(np.median(np.diff(route_distances))) if len(route_distances) > 1 else 0.0
  for group in groups:
    if len(group) == 0:
      continue
    event_length = float(route_distances[group[-1]] - route_distances[group[0]] + spacing)
    turn_angle = 0.0
    if route_curvature is not None:
      turn_start = max(0, int(group[0]) - 1)
      turn_end = min(len(curve), int(group[-1]) + 2)
      turn_distances = np.diff(route_distances[turn_start:turn_end])
      turn_curvature = np.maximum(route_curvature[turn_start:turn_end], 0.0)
      if len(turn_distances):
        turn_angle = float(np.sum(0.5 * (turn_curvature[:-1] + turn_curvature[1:]) * turn_distances))
    if event_length < min_length_m and turn_angle < MIN_SHORT_CURVE_TURN_RAD:
      curve[group[0]:group[-1] + 1] = cruise_ms
  return curve


def release_curve_caps_after_minima(speeds: np.ndarray, cruise_ms: float) -> np.ndarray:
  """Keep each curve cap through its minimum, then release it until the next curve begins."""
  curve = np.asarray(speeds, dtype=np.float64).copy()
  active = np.flatnonzero(curve < float(cruise_ms) - MIN_CURVE_REDUCTION_MS)
  if not len(active):
    return curve
  groups = np.split(active, np.flatnonzero(np.diff(active) > 1) + 1)
  events = [(int(group[0]), int(group[np.argmin(curve[group])])) for group in groups if len(group)]
  for i, (_start, minimum) in enumerate(events):
    release_end = events[i + 1][0] if i + 1 < len(events) else len(curve)
    if release_end > minimum + 1:
      curve[minimum + 1:release_end] = cruise_ms
  return curve


def smooth_route_grade(elevations_m: np.ndarray, distances: np.ndarray,
                       window_m: float = GRADE_SMOOTHING_M) -> np.ndarray:
  """Estimate longitudinal grade from route elevations after smoothing DEM cell noise by distance."""
  elevations = np.asarray(elevations_m, dtype=np.float64)
  if len(elevations) < 3 or len(elevations) != len(distances):
    return np.zeros(len(distances), dtype=np.float64)
  spacing = max(float(np.median(np.diff(distances))), 1e-6)
  samples = max(3, int(round(window_m / spacing)))
  if samples % 2 == 0:
    samples += 1
  half = samples // 2
  smoothed = np.convolve(np.pad(elevations, (half, half), mode="edge"), np.ones(samples) / samples, mode="valid")
  return np.clip(np.gradient(smoothed, distances), -0.15, 0.15)


def slow_distance(v_start: float, v_end: float, decel: float = ROUTE_MAX_DECEL_MS2, jerk: float = ROUTE_MAX_JERK_MS3) -> float:
  """Distance for a symmetric jerk-limited deceleration from v_start to v_end."""
  if v_start <= v_end:
    return 0.0
  dv = v_start - v_end
  if dv <= decel * decel / jerk:
    duration = 2.0 * np.sqrt(dv / jerk)  # triangular deceleration profile
  else:
    duration = dv / decel + decel / jerk  # trapezoidal profile, including both jerk ramps
  return float(0.5 * (v_start + v_end) * duration)


def max_start_speed(v_end: float, distance: float, decel: float = ROUTE_MAX_DECEL_MS2,
                    jerk: float = ROUTE_MAX_JERK_MS3) -> float:
  """Largest speed that can slow to v_end within distance using one jerk-limited deceleration."""
  if distance <= 0.0:
    return float(v_end)
  if v_end >= MAX_CURVE_SPEED_MS:
    return MAX_CURVE_SPEED_MS
  # Trapezoidal profile (dv >= decel^2 / jerk) has a closed form:
  # distance = (2 v_end + dv) / 2 * (dv / decel + decel / jerk)
  b = 2.0 * v_end / decel + decel / jerk
  c = 2.0 * v_end * decel / jerk - 2.0 * distance
  dv = 0.5 * decel * (-b + np.sqrt(b * b - 4.0 * c / decel))
  if dv >= decel * decel / jerk:
    return float(min(v_end + dv, MAX_CURVE_SPEED_MS))
  # Short triangular profile: bisection on the small remaining range.
  lo, hi = float(v_end), float(v_end + decel * decel / jerk)
  for _ in range(28):
    mid = 0.5 * (lo + hi)
    if slow_distance(mid, v_end, decel, jerk) <= distance:
      lo = mid
    else:
      hi = mid
  return min(lo, MAX_CURVE_SPEED_MS)


def apply_braking_envelope(speeds: np.ndarray, distances: np.ndarray, decel: float = ROUTE_MAX_DECEL_MS2,
                           jerk: float = ROUTE_MAX_JERK_MS3, grades: np.ndarray | None = None,
                           lookahead_factor: float = 1.0) -> np.ndarray:
  """Backward pass so every lower target ahead is reached with one jerk-limited deceleration.

  Each sample is limited against all lower targets ahead, not only the next sample: a deceleration whose jerk ramp
  restarted at every sample would gain almost no speed per sample and pull the whole route down.  A target is dropped
  once a nearer, equal-or-lower target dominates it, or once it can be reached from above the route's highest speed.
  lookahead_factor scales available braking distance; values above 1.0 start slowing earlier.
  """
  desired = np.asarray(speeds, dtype=np.float64).copy()
  if len(desired) < 2:
    return desired
  lookahead_factor = float(np.clip(lookahead_factor, 0.5, 2.0))
  envelope_distances = np.asarray(distances, dtype=np.float64) / lookahead_factor
  cap = float(np.max(desired))
  # Ordered nearest first; each farther target is strictly lower than the nearer ones.
  segment_decel = np.full(len(desired) - 1, decel, dtype=np.float64)
  if grades is not None and len(grades) == len(desired):
    grade_segments = 0.5 * (np.asarray(grades[:-1]) + np.asarray(grades[1:]))
    # Uphill gravity helps braking; downhill gravity uses some of it. Keep a floor for uncertain DEM grades.
    segment_decel = np.clip(decel + GRAVITY_MS2 * grade_segments, 0.5, 3.0)
  decel_integral = np.r_[0.0, np.cumsum(segment_decel * np.diff(envelope_distances))]
  targets: list[tuple[float, float, int]] = []
  for i in range(len(desired) - 1, -1, -1):
    d = float(envelope_distances[i])
    own = float(desired[i])
    limits = []
    for target_speed, target_d, target_i in targets:
      distance = target_d - d
      if grades is not None and target_i > i and distance > 0.0:
        effective_decel = (decel_integral[target_i] - decel_integral[i]) / distance
      else:
        effective_decel = decel
      limits.append(max_start_speed(target_speed, distance, float(effective_decel), jerk))
    if limits:
      desired[i] = min(own, *limits)
    targets = [target for target, limit in zip(targets, limits, strict=True) if limit < cap and target[0] < own]
    targets.insert(0, (own, d, i))
  return desired


def _accelerate_over_distance(v_start: float, distance: float, initial_accel: float,
                              accel_limit: float, jerk_limit: float) -> tuple[float, float]:
  """Integrate a jerk-limited acceleration ramp over one route sample interval."""
  speed, accel, remaining = float(v_start), max(0.0, float(initial_accel)), max(0.0, float(distance))
  while remaining > 1e-6 and speed < MAX_CURVE_SPEED_MS:
    dt = min(0.05, remaining / max(speed, 1.0))
    next_accel = min(accel_limit, accel + jerk_limit * dt)
    avg_accel = 0.5 * (accel + next_accel)
    step_distance = speed * dt + 0.5 * avg_accel * dt * dt
    if step_distance >= remaining:
      # Shorten the final integration step so the result lands on the requested distance.
      lo, hi = 0.0, dt
      for _ in range(16):
        mid = 0.5 * (lo + hi)
        mid_accel = min(accel_limit, accel + jerk_limit * mid)
        mid_avg_accel = 0.5 * (accel + mid_accel)
        if speed * mid + 0.5 * mid_avg_accel * mid * mid < remaining:
          lo = mid
        else:
          hi = mid
      dt = hi
      next_accel = min(accel_limit, accel + jerk_limit * dt)
      speed += 0.5 * (accel + next_accel) * dt
      accel = next_accel
      remaining = 0.0
    else:
      speed += avg_accel * dt
      accel = next_accel
      remaining -= step_distance
  return min(speed, MAX_CURVE_SPEED_MS), accel


def apply_acceleration_envelope(speeds: np.ndarray, distances: np.ndarray, accel: float = ROUTE_MAX_ACCEL_MS2,
                                jerk: float = ROUTE_MAX_JERK_MS3, grades: np.ndarray | None = None) -> np.ndarray:
  """Forward pass to avoid an abrupt speed increase after a curve."""
  desired = np.asarray(speeds, dtype=np.float64).copy()
  accel_state = 0.0
  for i in range(1, len(desired)):
    ds = float(distances[i] - distances[i - 1])
    if ds <= 0.0:
      continue
    start_speed = float(desired[i - 1])
    if desired[i] <= start_speed:
      accel_state = 0.0
      continue
    interval_accel = accel
    if grades is not None and len(grades) == len(desired):
      grade = 0.5 * (float(grades[i - 1]) + float(grades[i]))
      interval_accel = float(np.clip(accel - GRAVITY_MS2 * grade, 0.3, 3.0))
    reachable, accel_state = _accelerate_over_distance(start_speed, ds, accel_state, interval_accel, jerk)
    if reachable < desired[i]:
      desired[i] = reachable
    else:
      # The target cap is reached; the next rise starts with zero acceleration.
      accel_state = 0.0
  return desired


@dataclass(frozen=True)
class ParsedMapboxRoute:
  steps: list[dict]
  step_geometry: list[np.ndarray]
  coordinates: np.ndarray
  annotation: dict | None


def parse_mapbox_route(payload: dict) -> ParsedMapboxRoute | None:
  """Parse a Mapbox Directions response, keeping the optional leg annotation intact."""
  routes = payload.get("routes") if isinstance(payload, dict) else None
  if not routes:
    return None
  route = routes[0]
  legs = route.get("legs") or []
  if not legs:
    return None
  leg = legs[0]
  steps = leg.get("steps") or []
  if not steps:
    return None
  step_geometry = [np.asarray(step["geometry"]["coordinates"], dtype=np.float64).reshape((-1, 2)) for step in steps]
  coordinates = np.concatenate(step_geometry) if step_geometry else np.empty((0, 2), dtype=np.float64)
  annotation = leg.get("annotation") if isinstance(leg.get("annotation"), dict) else None
  return ParsedMapboxRoute(steps, step_geometry, coordinates, annotation)


@dataclass
class MapboxMaxSpeed:
  """Mapbox's optional route-wide maxspeed annotation, kept separate from OSM live data."""
  distances_m: np.ndarray  # cumulative end distance of each annotation segment
  speeds_ms: np.ndarray  # NaN where Mapbox returned no value
  source: str = MAPBOX_SOURCE
  scaled: bool = False

  @property
  def complete(self) -> bool:
    return bool(len(self.speeds_ms) and np.all(np.isfinite(self.speeds_ms)))

  @property
  def available(self) -> bool:
    return bool(len(self.speeds_ms) and np.any(np.isfinite(self.speeds_ms)))


def parse_maxspeed_annotation(annotation: dict | None, route_length: float | None = None) -> MapboxMaxSpeed | None:
  """Convert Mapbox's per-segment annotation arrays into cumulative distances and m/s values."""
  if not isinstance(annotation, dict):
    return None
  speeds = annotation.get("maxspeed")
  segment_distance = annotation.get("distance")
  if speeds is None:
    return None
  if not isinstance(speeds, list | tuple) or not len(speeds):
    return None
  speed_values = np.full(len(speeds), np.nan, dtype=np.float64)
  for i, value in enumerate(speeds):
    unit = "km/h"
    if isinstance(value, dict):
      # Directions API returns objects such as {"speed": 50, "unit": "km/h"},
      # {"unknown": true}, or {"none": true}. Unknown/unrestricted segments do
      # not provide a numeric cap, so leave those as NaN for the posted layer.
      if value.get("none"):
        # Explicitly unrestricted: break the preceding cap instead of carrying it forward.
        speed_values[i] = np.inf
        continue
      if value.get("unknown"):
        continue
      unit = value.get("unit")
      value = value.get("speed")
      if unit not in ("km/h", "mph"):
        continue
    try:
      value = float(value)
    except (TypeError, ValueError):
      continue
    if np.isfinite(value) and value > 0.0:
      speed_values[i] = value * (CV.KPH_TO_MS if unit == "km/h" else 0.44704)
  if segment_distance is None or len(segment_distance) != len(speeds):
    # Without matching distances Mapbox cannot be associated with route geometry.  Treat it as unavailable
    # rather than spreading a single value across the route.
    return None
  lengths = np.asarray([float(v) if v is not None else 0.0 for v in segment_distance], dtype=np.float64)
  lengths = np.maximum(lengths, 0.0)
  total = float(lengths.sum())
  scaled = False
  if route_length and total > 0.0 and abs(total - route_length) > max(1.0, 0.02 * route_length):
    lengths *= route_length / total
    scaled = True
  distances = np.cumsum(lengths)
  if len(distances) and route_length and distances[-1] > 0.0:
    distances = np.minimum(distances, route_length)
  return MapboxMaxSpeed(distances, speed_values, scaled=scaled)


@dataclass(frozen=True)
class OsmLiveLimit:
  """Only the live current/upcoming OSM points are known; there is no route-wide OSM query."""
  current_ms: float = 0.0
  current_valid: bool = False
  ahead_ms: float = 0.0
  ahead_distance_m: float = 0.0
  ahead_valid: bool = False
  ages_s: float = 0.0
  max_age_s: float = 3.0

  @property
  def fresh(self) -> bool:
    return self.ages_s <= self.max_age_s

  @property
  def has_any(self) -> bool:
    return self.fresh and (self.current_valid or self.ahead_valid)


@dataclass
class PostedLimitLayer:
  """Posted legal limits sampled along the route, with explicit gaps."""
  values_ms: np.ndarray
  source: str | None = None
  available: bool = False
  complete: bool = False
  detail: str = ""

  @property
  def gaps(self) -> list[tuple[int, int]]:
    if not len(self.values_ms):
      return []
    missing = ~np.isfinite(self.values_ms)
    gaps: list[tuple[int, int]] = []
    start = None
    for i, value in enumerate(missing):
      if value and start is None:
        start = i
      elif not value and start is not None:
        gaps.append((start, i))
        start = None
    if start is not None:
      gaps.append((start, len(missing)))
    return gaps

  def to_list(self) -> list[float | None]:
    return [round(float(v), 3) if np.isfinite(v) else None for v in self.values_ms]


def _empty_posted(n: int, detail: str) -> PostedLimitLayer:
  return PostedLimitLayer(np.full(n, np.nan), None, False, False, detail)


def associate_posted_limits(distances: np.ndarray, annotation: MapboxMaxSpeed | None,
                            osm: OsmLiveLimit | None = None) -> PostedLimitLayer:
  """Associate Mapbox route-wide limits with samples, leaving real gaps as NaN.

  OSM is never spread across the route.  It is exposed separately by the profile/UI as live current/upcoming data.
  """
  n = len(distances)
  if annotation is None or not annotation.available:
    return _empty_posted(n, "Mapbox maxspeed annotation was not returned; route-wide posted limits are unavailable.")
  values = np.full(n, np.nan, dtype=np.float64)
  end = annotation.distances_m
  for i, d in enumerate(distances):
    j = int(np.searchsorted(end, d, side="right"))
    if j >= len(annotation.speeds_ms):
      j = len(annotation.speeds_ms) - 1
    if j >= 0:
      values[i] = annotation.speeds_ms[j]
  layer = PostedLimitLayer(values, MAPBOX_SOURCE, bool(np.any(np.isfinite(values))), bool(np.all(np.isfinite(values))),
                           "Mapbox route-wide maxspeed annotation." + (" Distances were scaled to the route length." if annotation.scaled else ""))
  return layer


@dataclass
class RouteSpeedProfile:
  coordinates: np.ndarray
  distances: np.ndarray
  curvatures: np.ndarray
  curve_speeds: np.ndarray
  desired_speeds: np.ndarray
  posted: PostedLimitLayer
  v_cruise: float
  osm: OsmLiveLimit | None = None
  assumptions: list[str] = field(default_factory=list)
  grade_percent: np.ndarray | None = None

  @property
  def length_m(self) -> float:
    return float(self.distances[-1]) if len(self.distances) else 0.0

  @property
  def valid(self) -> bool:
    return bool(len(self.distances) >= 2 and len(self.desired_speeds) == len(self.distances))

  def speed_at(self, distance: float, preview_delay_s: float = 0.0,
               current_speed_ms: float = 0.0) -> float | None:
    if not self.valid or distance < 0.0 or distance > self.length_m + 1e-6:
      return None
    preview_distance = max(0.0, float(current_speed_ms)) * max(0.0, float(preview_delay_s))
    return float(np.interp(distance + preview_distance, self.distances, self.desired_speeds))

  def curvature_at(self, distance: float) -> float:
    if not self.valid:
      return 0.0
    return float(np.interp(distance, self.distances, self.curvatures))

  def posted_at(self, distance: float) -> float | None:
    if not self.valid:
      return None
    value = float(np.interp(distance, self.distances, np.where(np.isfinite(self.posted.values_ms), self.posted.values_ms, np.nan)))
    return value if np.isfinite(value) else None

  def osm_route_gaps(self) -> str:
    if self.osm is None or not self.osm.has_any:
      return "OSM route-wide limits unavailable; no route-wide OSM query exists."
    return "OSM is live current/upcoming only; the rest of the route is a gap."

  def to_dict(self) -> dict:
    return {
      "length_m": round(self.length_m, 2),
      "v_cruise_ms": round(float(self.v_cruise), 3),
      "distances_m": [round(float(v), 2) for v in self.distances],
      "curvatures": [round(float(v), 7) for v in self.curvatures],
      "grade_percent": None if self.grade_percent is None else [round(float(v) * 100.0, 2) for v in self.grade_percent],
      "curve_speeds_ms": [round(float(v), 3) for v in self.curve_speeds],
      "desired_speeds_ms": [round(float(v), 3) for v in self.desired_speeds],
      "posted_limits_ms": self.posted.to_list(),
      "posted_source": self.posted.source,
      "posted_available": self.posted.available,
      "posted_complete": self.posted.complete,
      "posted_detail": self.posted.detail,
      "osm": None if self.osm is None else {
        "source": OSM_SOURCE,
        "current_ms": round(float(self.osm.current_ms), 3),
        "current_valid": self.osm.current_valid,
        "ahead_ms": round(float(self.osm.ahead_ms), 3),
        "ahead_distance_m": round(float(self.osm.ahead_distance_m), 2),
        "ahead_valid": self.osm.ahead_valid,
        "fresh": self.osm.fresh,
        "detail": self.osm_route_gaps(),
      },
      "assumptions": list(self.assumptions),
    }


def build_route_speed_profile(route, v_cruise: float, annotation: MapboxMaxSpeed | None = None,
                              osm: OsmLiveLimit | None = None, sample_spacing: float = SAMPLE_SPACING_M,
                              max_lateral_accel: float = MAX_LAT_ACCEL, decel: float = ROUTE_MAX_DECEL_MS2,
                              jerk: float = ROUTE_MAX_JERK_MS3, elevations_m: np.ndarray | None = None,
                              curve_lookahead_factor: float = 1.0) -> RouteSpeedProfile | None:
  """Sample the full route by distance and build the curve-aware desired-speed profile."""
  points = _clean_route(route)
  if len(points) < 2 or not np.isfinite(v_cruise) or v_cruise <= 0.0:
    return None
  distances, coordinates, _ = sample_route(points, sample_spacing)
  if len(distances) < 2:
    return None
  grades = None
  if elevations_m is not None and len(elevations_m) == len(points):
    route_distances = cumulative_distance(points)
    sampled_elevation = np.interp(distances, route_distances, np.asarray(elevations_m, dtype=np.float64))
    grades = smooth_route_grade(sampled_elevation, distances)
  curvature = compute_curvature(coordinates, distances)
  curve = curve_speed_limit(curvature, max_lateral_accel)
  curve = np.minimum(curve, float(v_cruise))
  curve = filter_short_curve_events(curve, distances, float(v_cruise), curvature=curvature)
  model_curve = release_curve_caps_after_minima(curve, float(v_cruise))
  curve_lookahead_factor = float(np.clip(curve_lookahead_factor, 0.5, 2.0))
  # The profile is a speed cap for the model, not a commanded acceleration profile.
  # The separate model lead time is applied at lookup using live vehicle speed.
  desired = apply_braking_envelope(model_curve, distances, decel, jerk, grades, curve_lookahead_factor)
  posted = associate_posted_limits(distances, annotation, osm)
  assumptions = [
    (f"Curvature is estimated over {CURVATURE_WINDOW_M:g} m windows and smoothed across "
     + f"{CURVATURE_SMOOTHING_M:g} m to reduce route-vertex noise."),
    (f"Curve reductions greater than {MIN_CURVE_REDUCTION_MS * CV.MS_TO_KPH:g} km/h must persist for at least "
     + f"{MIN_CURVE_EVENT_LENGTH_M:g} m, unless accumulated turning exceeds 60 degrees; this keeps short roundabouts "
     + "while removing lane-change wiggles."),
    (f"Curve speed uses {max_lateral_accel:g} m/s^2 lateral acceleration; the braking envelope uses "
     + f"{decel:g} m/s^2 deceleration and {jerk:g} m/s^3 jerk (existing planner limits)."),
    f"Curve braking lookahead is {curve_lookahead_factor:.2f}x; values above 1.00x start slowing earlier.",
    (f"Elevation grades are smoothed over {GRADE_SMOOTHING_M:g} m and adjust the braking envelope."
     if grades is not None else "No route elevation profile; longitudinal envelopes use flat-road assumptions."),
    "Mapbox maxspeed is route-wide and optional; OSM is live current/upcoming only and is not spread along the route.",
  ]
  return RouteSpeedProfile(coordinates, distances, curvature, curve, desired, posted, float(v_cruise), osm, assumptions, grades)


def osm_from_live_map_data(map_data, ages_s: float, gps_service_ages_s: float = 0.0,
                           max_age_s: float = 3.0) -> OsmLiveLimit:
  """Snapshot liveMapDataSP without turning a single current/upcoming point into a route-wide limit."""
  current_valid = bool(getattr(map_data, "speedLimitValid", False))
  ahead_valid = bool(getattr(map_data, "speedLimitAheadValid", False))
  return OsmLiveLimit(
    current_ms=float(getattr(map_data, "speedLimit", 0.0) or 0.0),
    current_valid=current_valid,
    ahead_ms=float(getattr(map_data, "speedLimitAhead", 0.0) or 0.0),
    ahead_distance_m=float(getattr(map_data, "speedLimitAheadDistance", 0.0) or 0.0),
    ahead_valid=ahead_valid,
    ages_s=max(float(ages_s), float(gps_service_ages_s)),
    max_age_s=max_age_s,
  )
