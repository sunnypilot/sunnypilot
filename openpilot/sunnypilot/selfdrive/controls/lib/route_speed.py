"""Planner-side route speed state.

The navigation stack publishes geometry, the route profile projects resolver limits and curve targets along it, and
the longitudinal planner consumes their minimum as one route target.
"""
from __future__ import annotations

import time
from concurrent.futures import Future, ThreadPoolExecutor
from dataclasses import dataclass
from typing import TYPE_CHECKING

import numpy as np

from openpilot.common.constants import CV
from openpilot.common.params import UnknownKeyName
from openpilot.selfdrive.navigation.route import PROJECTION_WINDOW, RouteTracker
from openpilot.selfdrive.navigation.route_profile import (
  MAPBOX_SOURCE, ROUTE_MAX_DECEL_MS2, ROUTE_MATCH_MAX_LATERAL_M, MapboxMaxSpeed, OsmLiveLimit,
  RouteSpeedProfile, build_route_speed_profile, route_id,
)
from openpilot.selfdrive.navigation.resolver_projection import project_resolver_values
from openpilot.selfdrive.controls.lib.curve_speed import MAX_LAT_ACCEL
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode as SpeedLimitMode
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.unlimited import (
  UNLIMITED_MAP_KPH, UNLIMITED_TARGET_MS,
)

if TYPE_CHECKING:
  from openpilot.common.params import Params

ROUTE_REBUILD_CRUISE_DELTA_MS = 0.25
ROUTE_STALE_S = 30.0  # navd resends every 10 s; a much older route must not keep capping speed
ROUTE_SETTINGS_REFRESH_S = 0.5
ROUTE_ANNOTATION_REFRESH_S = 1.0
ROUTE_PROFILE_RETRY_S = 10.0
ROUTE_CURVE_SPEED_FACTOR_DEFAULT = 1.3
ROUTE_CURVE_SPEED_FACTOR_MIN = 0.1
ROUTE_CURVE_SPEED_FACTOR_MAX = 2.0
ROUTE_CURVE_LOOKAHEAD_DEFAULT = 1.0
ROUTE_CURVE_LOOKAHEAD_MIN = 0.5
ROUTE_CURVE_LOOKAHEAD_MAX = 2.0
ROUTE_CURVE_PREVIEW_DELAY_DEFAULT_S = 3.6
ROUTE_CURVE_PREVIEW_DELAY_MAX_S = 8.0
ROUTE_GAP_SEARCH_MAX_M = 2000.0
ROUTE_GAP_SPEED_MARGIN = 1.5
_PROFILE_EXECUTOR = ThreadPoolExecutor(max_workers=1, thread_name_prefix="route-speed-profile")
_PROJECTION_EXECUTOR = ThreadPoolExecutor(max_workers=1, thread_name_prefix="route-speed-projection")


@dataclass(frozen=True)
class RouteSpeedTarget:
  active: bool
  v_target: float = 0.0
  a_target: float = 0.0
  progress_m: float = 0.0
  posted_limit_ms: float | None = None
  posted_source: str | None = None
  posted_available: bool = False
  status: str = "cleared"
  osm: OsmLiveLimit | None = None
  profile: RouteSpeedProfile | None = None
  curve_target_ms: float | None = None
  resolver_target_ms: float | None = None


class RouteSpeedController:
  def __init__(self, params: Params | None = None):
    if params is None:
      from openpilot.common.params import Params
      params = Params()
    self.params = params
    self.route: np.ndarray | None = None
    self.route_id: str | None = None
    self.tracker: RouteTracker | None = None
    self.profile: RouteSpeedProfile | None = None
    self.v_cruise: float | None = None
    self.status = "cleared"
    self._last_target = RouteSpeedTarget(False)
    self._annotations: MapboxMaxSpeed | None = None
    self._annotations_read_at = 0.0
    self._last_route_update = 0.0
    self._last_route_match_at = None
    self._last_route_match_speed = 0.0
    self._route_gap_max_speed = 0.0
    self._profile_future: Future | None = None
    self._profile_request_route_id: str | None = None
    self._profile_request_cruise: float | None = None
    self._profile_request_curve_factor: float | None = None
    self._profile_request_curve_lookahead: float | None = None
    self._profile_curve_factor: float | None = None
    self._profile_curve_lookahead: float | None = None
    self._profile_retry_after = 0.0
    self._resolver_projection_key = None
    self._resolver_projection_context = None
    self._resolver_projection: np.ndarray | None = None
    self._resolver_projection_future: Future | None = None
    self._resolver_projection_request_key = None
    self._settings_read_at = 0.0
    self._curve_factor_cached = ROUTE_CURVE_SPEED_FACTOR_DEFAULT
    self._curve_lookahead_cached = ROUTE_CURVE_LOOKAHEAD_DEFAULT
    self._curve_preview_delay_cached = ROUTE_CURVE_PREVIEW_DELAY_DEFAULT_S
    self._resolver_settings_cached = ("map_data_priority", 0.0, 0.0, 0.0, 0.0, False)
    self._route_enabled_cached = False

  def reset(self, status: str = "cleared") -> None:
    if self._profile_future is not None:
      self._profile_future.cancel()
    self.route = None
    self.route_id = None
    self.tracker = None
    self.profile = None
    self.v_cruise = None
    self._profile_future = None
    self._profile_request_route_id = None
    self._profile_request_cruise = None
    self._profile_request_curve_factor = None
    self._profile_request_curve_lookahead = None
    self._profile_curve_factor = None
    self._profile_curve_lookahead = None
    self._profile_retry_after = 0.0
    self._resolver_projection_key = None
    self._resolver_projection_context = None
    self._resolver_projection = None
    if self._resolver_projection_future is not None:
      self._resolver_projection_future.cancel()
    self._resolver_projection_future = None
    self._resolver_projection_request_key = None
    self._annotations = None
    self._annotations_read_at = 0.0
    self._last_route_update = 0.0
    self._last_route_match_at = None
    self._last_route_match_speed = 0.0
    self._route_gap_max_speed = 0.0
    self.status = status
    self._last_target = RouteSpeedTarget(False, status=status)

  @property
  def active(self) -> bool:
    return self._last_target.active

  @property
  def target(self) -> RouteSpeedTarget:
    return self._last_target

  def _read_annotations(self, route_id_value: str) -> MapboxMaxSpeed | None:
    try:
      raw = self.params.get("NavRouteSpeedLimits")
    except Exception:  # key may be absent in an older params library during a rolling upgrade
      return None
    if not isinstance(raw, dict) or raw.get("source") != MAPBOX_SOURCE:
      return None
    if raw.get("route_id") != route_id_value:
      return None
    distances = raw.get("distances_m")
    speeds = raw.get("maxspeed_ms")
    if not isinstance(distances, list | tuple) or not isinstance(speeds, list | tuple) or not len(speeds):
      return None
    if len(distances) != len(speeds):
      return None
    try:
      distance_values = np.asarray(distances, dtype=np.float64)
      speed_values = np.asarray([np.nan if v is None else float(v) for v in speeds], dtype=np.float64)
    except (TypeError, ValueError):
      return None
    annotation = MapboxMaxSpeed(distance_values, speed_values, scaled=bool(raw.get("scaled", False)))
    return annotation if annotation.available else None

  def _param_number(self, key: str, default: float) -> float:
    try:
      raw = self.params.get(key, return_default=True)
      if isinstance(raw, bytes):
        raw = raw.decode()
      return float(raw)
    except Exception:
      return default

  def _curve_factor(self) -> float:
    return float(np.clip(self._param_number("RouteCurveSpeedFactor", 130.0) / 100.0,
                         ROUTE_CURVE_SPEED_FACTOR_MIN, ROUTE_CURVE_SPEED_FACTOR_MAX))

  def _curve_lookahead(self) -> float:
    return float(np.clip(self._param_number("RouteCurveLookaheadFactor", 100.0) / 100.0,
                         ROUTE_CURVE_LOOKAHEAD_MIN, ROUTE_CURVE_LOOKAHEAD_MAX))

  def _curve_preview_delay(self) -> float:
    # Stored in deciseconds to keep the Params value an integer while exposing 0.1 s steps.
    return float(np.clip(self._param_number("RouteCurvePreviewDelay", ROUTE_CURVE_PREVIEW_DELAY_DEFAULT_S * 10.0) / 10.0,
                         0.0, ROUTE_CURVE_PREVIEW_DELAY_MAX_S))

  def _resolver_settings(self) -> tuple[str, float, float, float, float, bool]:
    policies = ("car_state_only", "map_data_only", "car_state_priority", "map_data_priority", "combined")
    policy_index = int(self._param_number("SpeedLimitPolicy", 3.0))
    policy = policies[policy_index] if 0 <= policy_index < len(policies) else "map_data_priority"
    lookahead_down = self._param_number("SpeedLimitLookaheadFactorDown", 0.0) / 100.0
    lookahead_up = self._param_number("SpeedLimitLookaheadFactorUp", 0.0) / 100.0
    offset_type = int(self._param_number("SpeedLimitOffsetType", 0.0))
    offset_value = self._param_number("SpeedLimitValueOffset", 0.0)
    is_metric = bool(getattr(self.params, "get_bool", lambda _key: True)("IsMetric"))
    # Match the preview projection: percentage offsets are not converted to a fixed route-wide offset.
    offset_ms = offset_value * (1.0 / 3.6 if is_metric else 0.44704) if offset_type == 1 else 0.0
    offset_percent = offset_value if offset_type == 2 else 0.0
    mode = int(self._param_number("SpeedLimitMode", float(SpeedLimitMode.information)))
    limits_enabled = mode in (SpeedLimitMode.assist, SpeedLimitMode.auto)
    return policy, lookahead_down, lookahead_up, offset_ms, offset_percent, limits_enabled

  def _refresh_settings(self, now: float) -> None:
    if now - self._settings_read_at >= ROUTE_SETTINGS_REFRESH_S:
      self._curve_factor_cached = self._curve_factor()
      self._curve_lookahead_cached = self._curve_lookahead()
      self._curve_preview_delay_cached = self._curve_preview_delay()
      self._resolver_settings_cached = self._resolver_settings()
      try:
        self._route_enabled_cached = bool(self.params.get_bool("SmartCruiseControlRoute"))
      except UnknownKeyName:
        self._route_enabled_cached = False
      self._settings_read_at = now

  def _build(self, v_cruise: float, osm: OsmLiveLimit | None, curve_factor: float,
             curve_lookahead: float, keep_current: bool = False) -> None:
    assert self.route is not None
    # Route geometry may span tens of thousands of 2 m samples. Build away from
    # the planner's 20 Hz loop. A new route invalidates the old profile, while a
    # same-route cruise update can keep using the old profile under the current
    # manual ceiling until its replacement is ready.
    if not keep_current:
      self.profile = None
    if self._profile_future is not None:
      self._profile_future.cancel()
    self._profile_request_route_id = self.route_id
    self._profile_request_cruise = v_cruise
    self._profile_request_curve_factor = curve_factor
    self._profile_request_curve_lookahead = curve_lookahead
    self._resolver_projection_key = None
    self._resolver_projection_context = None
    self._resolver_projection = None
    if self._resolver_projection_future is not None:
      self._resolver_projection_future.cancel()
    self._resolver_projection_future = None
    self._resolver_projection_request_key = None
    self._profile_future = _PROFILE_EXECUTOR.submit(
      build_route_speed_profile, self.route.copy(), v_cruise, self._annotations, osm,
      max_lateral_accel=MAX_LAT_ACCEL * curve_factor ** 2,
      curve_lookahead_factor=curve_lookahead,
    )

  def _project_resolver(self, key, context, projection_speed, policy, lookahead_down, offset_ms, lookahead_up,
                        offset_percent, limits_enabled, resolver_is_car_source):
    if self._resolver_projection_future is not None and self._resolver_projection_future.done():
      future = self._resolver_projection_future
      completed_key = self._resolver_projection_request_key
      self._resolver_projection_future = None
      self._resolver_projection_request_key = None
      try:
        self._resolver_projection = future.result()
        self._resolver_projection_key = completed_key
        self._resolver_projection_context = completed_key[:-1]
      except Exception:
        self._resolver_projection = None
        self._resolver_projection_key = None
        self._resolver_projection_context = None

    should_project = limits_enabled and not (policy == "car_state_priority" and resolver_is_car_source)
    if not should_project:
      return None
    if (self._resolver_projection_future is None and key != self._resolver_projection_key):
      self._resolver_projection_request_key = key
      self._resolver_projection_future = _PROJECTION_EXECUTOR.submit(
        project_resolver_values, self.profile.distances, self.profile.posted.values_ms, policy,
        projection_speed, lookahead_down, offset_ms, lookahead_up, offset_percent,
      ) if self.profile is not None and self.profile.posted.values_ms is not None else None
    return self._resolver_projection if self._resolver_projection_context == context else None

  def _collect_profile(self) -> None:
    future = self._profile_future
    if future is None or not future.done():
      return
    self._profile_future = None
    if self._profile_request_route_id != self.route_id or self.route is None:
      return
    try:
      self.profile = future.result()
      self.v_cruise = self._profile_request_cruise
      self._profile_curve_factor = self._profile_request_curve_factor
      self._profile_curve_lookahead = self._profile_request_curve_lookahead
      self._profile_retry_after = 0.0
    except Exception as exc:
      self.v_cruise = None
      try:
        from openpilot.common.swaglog import cloudlog
        cloudlog.error(f"route speed profile build failed: {exc!r}")
      except Exception:
        import logging
        logging.getLogger(__name__).exception("route speed profile build failed", exc_info=(type(exc), exc, exc.__traceback__))
      self._profile_curve_factor = self._profile_request_curve_factor
      self._profile_curve_lookahead = self._profile_request_curve_lookahead
      self._profile_retry_after = time.monotonic() + ROUTE_PROFILE_RETRY_S
    self._profile_request_cruise = None
    self._profile_request_curve_factor = None
    self._profile_request_curve_lookahead = None

  def update(self, nav_route, route_updated: bool, gps: tuple[float, float] | None, v_ego: float,
             v_cruise: float, osm: OsmLiveLimit | None = None,
             resolver_speed_ms: float | None = None, resolver_is_car_source: bool = False,
             resolver_active: bool = False) -> RouteSpeedTarget:
    """Update from the current navRoute and GPS fix.

    nav_route is (longitude, latitude) pairs.  route_updated says the planner received a fresh navRoute message.
    """
    now = time.monotonic()
    self._refresh_settings(now)
    curve_factor = self._curve_factor_cached
    curve_lookahead = self._curve_lookahead_cached
    curve_preview_delay = self._curve_preview_delay_cached
    route_enabled = self._route_enabled_cached
    if route_updated:
      self._last_route_update = now
      if nav_route is None or len(nav_route) < 2:
        self.reset("unavailable")
        return self._last_target
      new_route = np.asarray(nav_route, dtype=np.float64).reshape((-1, 2))
      new_id = route_id(new_route)
      if new_id != self.route_id:
        self.route = new_route
        self.route_id = new_id
        self.tracker = RouteTracker(new_route)
        self._last_route_match_at = None
        self._last_route_match_speed = 0.0
        self._route_gap_max_speed = 0.0
        self._annotations = self._read_annotations(new_id)
        self._annotations_read_at = now
        if route_enabled:
          self._build(v_cruise, osm, curve_factor, curve_lookahead)
      elif route_enabled and self._profile_future is None and now >= self._profile_retry_after and (self.profile is None or self.v_cruise is None or
                                             abs(self.v_cruise - v_cruise) > ROUTE_REBUILD_CRUISE_DELTA_MS):
        self._build(v_cruise, osm, curve_factor, curve_lookahead,
                    keep_current=self.profile is not None)
      elif route_enabled and self._profile_future is not None and self._profile_request_cruise is not None and \
          abs(self._profile_request_cruise - v_cruise) > ROUTE_REBUILD_CRUISE_DELTA_MS:
        self._build(v_cruise, osm, curve_factor, curve_lookahead,
                    keep_current=self.profile is not None)

    if (self.route_id is not None and self._annotations is None and
        now - self._annotations_read_at >= ROUTE_ANNOTATION_REFRESH_S):
      self._annotations_read_at = now
      annotations = self._read_annotations(self.route_id)
      if annotations is not None:
        self._annotations = annotations
        if route_enabled:
          self._build(v_cruise, osm, curve_factor, curve_lookahead, keep_current=self.profile is not None)

    if (route_enabled and self.route is not None and self._profile_future is None and now >= self._profile_retry_after and
        (self._profile_curve_factor != curve_factor or self._profile_curve_lookahead != curve_lookahead)):
      self._build(v_cruise, osm, curve_factor, curve_lookahead,
                  keep_current=self.profile is not None)
    if (route_enabled and self.route is not None and self.profile is None and
        self._profile_future is None and now >= self._profile_retry_after):
      self._build(v_cruise, osm, curve_factor, curve_lookahead)

    if not route_enabled and self._profile_future is not None:
      self._profile_future.cancel()
      self._profile_future = None
      self._profile_request_route_id = None
      self._profile_request_cruise = None
      self._profile_request_curve_factor = None
      self._profile_request_curve_lookahead = None

    self._collect_profile()

    if self.profile is not None and now - self._last_route_update > ROUTE_STALE_S:
      self.reset("stale route")
      self._last_target = RouteSpeedTarget(False, status="stale route", osm=osm)
      return self._last_target

    if not route_enabled:
      self.status = "disabled"
      self._last_target = RouteSpeedTarget(False, status=self.status, osm=osm, profile=self.profile)
      return self._last_target

    if self.route is None or self.tracker is None or self.profile is None or not self.profile.valid:
      self.status = "unavailable" if self.route is not None or route_updated else "cleared"
      self._last_target = RouteSpeedTarget(False, status=self.status, osm=osm, profile=self.profile)
      return self._last_target

    if gps is None:
      # Without a position there is no verified route match, so no cap may remain active. Keep the geometry so the cap
      # can resume when a fresh fix arrives, but do not report the previous target as current.
      self._route_gap_max_speed = max(self._route_gap_max_speed, v_ego, 0.0, self._last_route_match_speed)
      self.status = "no GPS fix"
      self._last_target = RouteSpeedTarget(False, status=self.status, osm=osm, profile=self.profile)
      return self._last_target

    # GPS may go quiet while the car keeps moving. Expand only the forward search
    # window based on the elapsed time and ego speed; keep the lateral match gate
    # and the normal backward window so a stale fix cannot jump the route tracker.
    gap_speed = max(v_ego, 0.0, self._last_route_match_speed, self._route_gap_max_speed)
    search_ahead_m = PROJECTION_WINDOW[1]
    if self._last_route_match_at is not None:
      elapsed = max(0.0, now - self._last_route_match_at)
      search_ahead_m += gap_speed * elapsed * ROUTE_GAP_SPEED_MARGIN
    search_ahead_m = min(search_ahead_m, ROUTE_GAP_SEARCH_MAX_M)
    progress = self.tracker.project(float(gps[0]), float(gps[1]), ROUTE_MATCH_MAX_LATERAL_M,
                                    search_ahead_m=search_ahead_m)
    if progress is None or progress > self.profile.length_m + 5.0:
      self._route_gap_max_speed = gap_speed
      self.status = "off route"
      self._last_target = RouteSpeedTarget(False, status=self.status, osm=osm, profile=self.profile)
      return self._last_target
    self._last_route_match_at = now
    self._last_route_match_speed = max(v_ego, 0.0)
    self._route_gap_max_speed = 0.0

    profile_speed = self.profile.speed_at(progress, curve_preview_delay, max(v_ego, 0.0))
    if profile_speed is None:
      self.status = "invalid route"
      self._last_target = RouteSpeedTarget(False, status=self.status, osm=osm, profile=self.profile)
      return self._last_target
    policy, lookahead_down, lookahead_up, offset_ms, offset_percent, configured_limits_enabled = self._resolver_settings_cached
    limits_enabled = configured_limits_enabled and resolver_active
    projection_speed = round(max(v_ego, 0.0) * 2.0) / 2.0
    projection_context = (self.route_id, policy, lookahead_down, lookahead_up, offset_ms, offset_percent,
                         resolver_is_car_source, limits_enabled, id(self.profile))
    projection_key = (*projection_context, projection_speed)
    projection = self._project_resolver(
      projection_key, projection_context, projection_speed, policy, lookahead_down, offset_ms, lookahead_up,
      offset_percent, limits_enabled, resolver_is_car_source,
    )
    projected_speed = None
    if projection is not None:
      projected = float(np.interp(progress, self.profile.distances, projection))
      if np.isfinite(projected):
        projected_speed = max(0.0, projected)

    live_speed = None
    if limits_enabled and resolver_speed_ms is not None and np.isfinite(resolver_speed_ms) and resolver_speed_ms > 0.0:
      live_speed = float(resolver_speed_ms)
    if not limits_enabled:
      resolver_speed = None
    elif policy == "combined":
      candidates = [speed for speed in (projected_speed, live_speed) if speed is not None]
      resolver_speed = min(candidates) if candidates else None
    elif policy == "car_state_only":
      resolver_speed = live_speed if resolver_is_car_source else None
    elif policy == "car_state_priority":
      resolver_speed = live_speed if resolver_is_car_source else (live_speed if live_speed is not None else projected_speed)
    elif policy == "map_data_only":
      resolver_speed = live_speed if live_speed is not None and not resolver_is_car_source else projected_speed
    else:  # map_data_priority: prefer live map data, then route map projection, then car fallback
      resolver_speed = (live_speed if live_speed is not None and not resolver_is_car_source else
                        projected_speed if projected_speed is not None else live_speed)

    target_caps = [profile_speed, float(v_cruise)]
    if resolver_speed is not None:
      target_caps.append(resolver_speed)
    # SLC upward lookahead may promote the resolver target to a future higher limit.
    # Route speed must still obey the map limit that applies at the current position.
    current_map_cap = None
    if (limits_enabled and policy != "car_state_only" and
        not (policy == "car_state_priority" and resolver_is_car_source) and
        osm is not None and osm.current_valid and osm.fresh and osm.current_ms > 0.0):
      current_map_cap = float(osm.current_ms)
      if np.isclose(current_map_cap * CV.MS_TO_KPH, UNLIMITED_MAP_KPH, atol=0.1):
        current_map_cap = UNLIMITED_TARGET_MS
      current_map_cap += current_map_cap * (offset_percent / 100.0) + offset_ms
      target_caps.append(current_map_cap)
    target_speed = min(target_caps)

    a_target = float(np.clip((target_speed - max(v_ego, 0.0)) / 2.0, -ROUTE_MAX_DECEL_MS2, 0.0))
    self.status = "active"
    self._last_target = RouteSpeedTarget(
      True, float(target_speed), a_target, float(progress), self.profile.posted_at(progress),
      self.profile.posted.source, self.profile.posted.available, self.status, osm, self.profile,
      curve_target_ms=float(profile_speed), resolver_target_ms=resolver_speed,
    )
    return self._last_target
