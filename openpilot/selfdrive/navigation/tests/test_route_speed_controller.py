import time
from unittest.mock import patch

import numpy as np

from openpilot.selfdrive.navigation.route_profile import (
  ROUTE_MATCH_MAX_LATERAL_M, build_route_speed_profile as build_profile, route_id,
)
from openpilot.selfdrive.navigation.route import METERS_PER_DEGREE, RouteTracker
from openpilot.sunnypilot.selfdrive.controls.lib.route_speed import RouteSpeedController


class NoParams:
  enabled = True
  values = {}

  def get(self, key, **_kwargs):
    return self.values.get(key)

  def get_bool(self, _key):
    return self.enabled


def test_route_profile_build_does_not_block_planner_update():
  route = [(0.0, 0.0), (0.0, 0.02)]

  def slow_build(*args, **kwargs):
    time.sleep(0.15)
    return build_profile(*args, **kwargs)

  controller = RouteSpeedController(NoParams())
  with patch("openpilot.sunnypilot.selfdrive.controls.lib.route_speed.build_route_speed_profile", slow_build):
    start = time.perf_counter()
    pending = controller.update(route, True, (0.0, 0.0), 10.0, 20.0)
    update_elapsed = time.perf_counter() - start
    assert update_elapsed < 0.1
    assert not pending.active
    assert pending.status == "unavailable"

    deadline = time.monotonic() + 2.0
    ready = pending
    while time.monotonic() < deadline and not ready.active:
      time.sleep(0.01)
      ready = controller.update(route, False, (0.0, 0.0), 10.0, 20.0)

  assert ready.active
  assert ready.v_target <= 20.0


def test_cruise_rebuild_keeps_current_route_cap_until_replacement_is_ready():
  route = [(0.0, 0.0), (0.0, 0.02)]
  controller = RouteSpeedController(NoParams())
  first = controller.update(route, True, (0.0, 0.0), 10.0, 20.0)
  deadline = time.monotonic() + 2.0
  while time.monotonic() < deadline and not first.active:
    time.sleep(0.01)
    first = controller.update(route, False, (0.0, 0.0), 10.0, 20.0)
  assert first.active
  old_profile = controller.profile

  def slow_build(*args, **kwargs):
    time.sleep(0.15)
    return build_profile(*args, **kwargs)

  with patch("openpilot.sunnypilot.selfdrive.controls.lib.route_speed.build_route_speed_profile", slow_build):
    updated = controller.update(route, True, (0.0, 0.0), 10.0, 10.0)
    assert updated.active
    assert updated.v_target <= 10.0
    assert controller.profile is old_profile
    deadline = time.monotonic() + 2.0
    while time.monotonic() < deadline and controller.profile is old_profile:
      time.sleep(0.01)
      controller.update(route, False, (0.0, 0.0), 10.0, 10.0)
    assert controller.profile is not old_profile


def test_route_toggle_gates_live_target_without_discarding_route_profile():
  route = [(0.0, 0.0), (0.0, 0.02)]
  params = NoParams()
  params.enabled = False
  controller = RouteSpeedController(params)

  target = controller.update(route, True, (0.0, 0.0), 10.0, 20.0)
  assert not target.active
  assert target.status == "disabled"
  assert controller.profile is None

  params.enabled = True
  deadline = time.monotonic() + 2.0
  while time.monotonic() < deadline and not controller.profile:
    time.sleep(0.01)
    target = controller.update(route, False, (0.0, 0.0), 10.0, 20.0)
  assert controller.profile is not None
  assert target.active
  assert target.v_target <= 20.0


def test_off_route_fix_deactivates_target_without_discarding_profile():
  route = [(0.0, 0.0), (0.0, 0.02)]
  controller = RouteSpeedController(NoParams())
  controller.route = np.asarray(route)
  controller.route_id = route_id(controller.route)
  controller.tracker = RouteTracker(controller.route)
  controller.profile = build_profile(controller.route, 20.0, None)
  controller.v_cruise = 20.0
  controller._profile_curve_factor = controller._curve_factor_cached
  controller._profile_curve_lookahead = controller._curve_lookahead_cached
  controller._route_enabled_cached = True
  controller._settings_read_at = time.monotonic()
  controller._last_route_update = time.monotonic()
  target = controller.update(None, False, (0.0, 0.0), 10.0, 20.0)
  assert target.active
  profile = controller.profile
  progress_before_detour = controller.tracker.progress

  target = controller.update(route, False, (1.0, 1.0), 10.0, 20.0)
  assert not target.active
  assert target.status == "off route"
  assert controller.profile is profile
  assert controller.tracker.progress == progress_before_detour

  target = controller.update(route, False, (0.0, 0.0), 10.0, 20.0)
  assert target.active
  assert controller.profile is profile
  assert target.progress_m < 10.0


def test_route_progress_recovers_after_long_gps_gap():
  route = [(0.0, 0.0), (0.02, 0.0)]
  controller = RouteSpeedController(NoParams())
  controller.route = np.asarray(route)
  controller.route_id = route_id(controller.route)
  controller.tracker = RouteTracker(controller.route)
  controller.tracker.project(0.0, 0.0, ROUTE_MATCH_MAX_LATERAL_M)
  controller.profile = build_profile(controller.route, 20.0, None)
  controller.v_cruise = 20.0
  controller._profile_curve_factor = controller._curve_factor_cached
  controller._profile_curve_lookahead = controller._curve_lookahead_cached
  controller._route_enabled_cached = True
  controller._settings_read_at = 110.0
  controller._last_route_update = 100.0
  controller._last_route_match_at = 100.0
  controller._last_route_match_speed = 5.0

  # The car moves about 300 m while GPS is unavailable. The next valid fix is
  # outside the normal 100 m projection window but still close to the route.
  longitude_after_gap = 300.0 / METERS_PER_DEGREE
  with patch("openpilot.sunnypilot.selfdrive.controls.lib.route_speed.time.monotonic", return_value=105.0):
    target = controller.update(None, False, None, 30.0, 30.0)
  assert not target.active
  with patch("openpilot.sunnypilot.selfdrive.controls.lib.route_speed.time.monotonic", return_value=110.0):
    target = controller.update(None, False, (longitude_after_gap, 0.0), 0.0, 30.0)

  assert target.active
  assert target.progress_m == controller.tracker.progress
  assert 295.0 <= target.progress_m <= 305.0


def test_route_progress_search_cap_blocks_jump_to_distant_overlapping_leg():
  route = [(0.0, 0.0), (3000.0 / METERS_PER_DEGREE, 0.0),
           (3000.0 / METERS_PER_DEGREE, 5.0 / METERS_PER_DEGREE), (0.0, 5.0 / METERS_PER_DEGREE)]
  controller = RouteSpeedController(NoParams())
  controller.route = np.asarray(route)
  controller.route_id = route_id(controller.route)
  controller.tracker = RouteTracker(controller.route)
  controller.tracker.project(0.0, 0.0, ROUTE_MATCH_MAX_LATERAL_M)
  controller.profile = build_profile(controller.route, 20.0, None)
  controller.v_cruise = 20.0
  controller._profile_curve_factor = controller._curve_factor_cached
  controller._profile_curve_lookahead = controller._curve_lookahead_cached
  controller._route_enabled_cached = True
  controller._settings_read_at = 110.0
  controller._last_route_update = 110.0
  controller._last_route_match_at = 0.0
  controller._last_route_match_speed = 70.0

  # Without a cap, the long elapsed time would include the return leg, which is
  # only 5 m offset from the outbound road. Keep progress on the current leg.
  longitude_on_return = 2900.0 / METERS_PER_DEGREE
  latitude_on_return = 5.0 / METERS_PER_DEGREE
  with patch("openpilot.sunnypilot.selfdrive.controls.lib.route_speed.time.monotonic", return_value=110.0):
    target = controller.update(None, False, (longitude_on_return, latitude_on_return), 0.0, 20.0)

  assert not target.active
  assert target.status == "off route"
  assert controller.tracker.progress == 0.0


def test_route_tracker_prefers_earlier_equal_distance_overlapping_leg():
  route = [(0.0, 0.0), (1000.0 / METERS_PER_DEGREE, 0.0), (0.0, 0.0)]
  tracker = RouteTracker(route)
  assert tracker.project(0.0, 0.0, ROUTE_MATCH_MAX_LATERAL_M) == 0.0

  progress = tracker.project(200.0 / METERS_PER_DEGREE, 0.0, ROUTE_MATCH_MAX_LATERAL_M, search_ahead_m=2200.0)
  assert abs(progress - 200.0) < 0.5


def test_mapbox_annotations_are_reloaded_after_route_publication():
  route = [(0.0, 0.0), (0.0, 0.02)]
  params = NoParams()
  params.values = {}
  controller = RouteSpeedController(params)
  with patch("openpilot.sunnypilot.selfdrive.controls.lib.route_speed.ROUTE_ANNOTATION_REFRESH_S", 0.0):
    controller.update(route, True, (0.0, 0.0), 10.0, 20.0)
    assert controller._annotations is None
    params.values["NavRouteSpeedLimits"] = {
      "source": "mapbox",
      "route_id": route_id(route),
      "distances_m": [0.0],
      "maxspeed_ms": [20.0],
    }
    controller.update(None, False, (0.0, 0.0), 10.0, 20.0)
    assert controller._annotations is not None


def test_route_target_is_the_minimum_of_curve_and_projected_resolver():
  route = [(0.0, 0.0), (0.0005, 0.001), (0.0, 0.002)]
  params = NoParams()
  params.values = {
    "RouteCurveSpeedFactor": 100,
    "SpeedLimitPolicy": 1,
    "SpeedLimitMode": 4,
    "SpeedLimitLookaheadFactorDown": 250,
    "NavRouteSpeedLimits": {
      "source": "mapbox",
      "route_id": route_id(route),
      "distances_m": [300.0],
      "maxspeed_ms": [30.0],
    },
  }
  controller = RouteSpeedController(params)
  target = controller.update(route, True, (0.0, 0.0), 10.0, 40.0, resolver_active=True)
  deadline = time.monotonic() + 2.0
  while time.monotonic() < deadline and not target.active:
    time.sleep(0.01)
    target = controller.update(route, False, (0.0, 0.0), 10.0, 40.0, resolver_active=True)
  while time.monotonic() < deadline and target.resolver_target_ms is None:
    time.sleep(0.01)
    target = controller.update(route, False, (0.0, 0.0), 10.0, 40.0, resolver_active=True)

  assert target.active
  assert target.curve_target_ms is not None
  assert target.resolver_target_ms is not None
  assert target.v_target == min(target.curve_target_ms, target.resolver_target_ms, 40.0)


def test_route_target_uses_live_resolver_when_route_annotation_is_missing():
  params = NoParams()
  params.enabled = True
  params.values["SpeedLimitMode"] = 4
  controller = RouteSpeedController(params)
  route = [(0.0, 0.0), (0.0, 0.02)]
  target = controller.update(route, True, (0.0, 0.0), 10.0, 30.0, resolver_speed_ms=15.0,
                             resolver_active=True)
  deadline = time.monotonic() + 2.0
  while time.monotonic() < deadline and not target.active:
    time.sleep(0.01)
    target = controller.update(route, False, (0.0, 0.0), 10.0, 30.0, resolver_speed_ms=15.0,
                               resolver_active=True)
  assert target.active
  assert target.resolver_target_ms == 15.0
  assert target.v_target <= 15.0


def test_route_target_does_not_apply_limits_in_information_mode():
  params = NoParams()
  params.values = {
    "SpeedLimitMode": 1,
    "SpeedLimitPolicy": 1,
    "NavRouteSpeedLimits": {
      "source": "mapbox",
      "route_id": route_id([(0.0, 0.0), (0.0, 0.02)]),
      "distances_m": [0.0],
      "maxspeed_ms": [10.0],
    },
  }
  controller = RouteSpeedController(params)
  route = [(0.0, 0.0), (0.0, 0.02)]
  target = controller.update(route, True, (0.0, 0.0), 10.0, 30.0, resolver_active=True)
  deadline = time.monotonic() + 2.0
  while time.monotonic() < deadline and not target.active:
    time.sleep(0.01)
    target = controller.update(route, False, (0.0, 0.0), 10.0, 30.0, resolver_active=True)
  assert target.active
  assert target.resolver_target_ms is None


def test_route_target_waits_for_speed_limit_assist_to_be_active():
  params = NoParams()
  params.values = {"SpeedLimitMode": 4, "SpeedLimitPolicy": 1}
  controller = RouteSpeedController(params)
  route = [(0.0, 0.0), (0.0, 0.02)]
  target = controller.update(route, True, (0.0, 0.0), 10.0, 30.0, resolver_speed_ms=15.0,
                             resolver_active=False)
  deadline = time.monotonic() + 2.0
  while time.monotonic() < deadline and not target.active:
    time.sleep(0.01)
    target = controller.update(route, False, (0.0, 0.0), 10.0, 30.0, resolver_speed_ms=15.0,
                               resolver_active=False)
  assert target.active
  assert target.resolver_target_ms is None


def test_curve_speed_modifier_accepts_full_configured_range():
  params = NoParams()
  controller = RouteSpeedController(params)
  params.values["RouteCurveSpeedFactor"] = 10
  controller._settings_read_at = 0.0
  controller._refresh_settings(time.monotonic())
  assert controller._curve_factor_cached == 0.1

  params.values["RouteCurveSpeedFactor"] = 200
  controller._settings_read_at = 0.0
  controller._refresh_settings(time.monotonic())
  assert controller._curve_factor_cached == 2.0


def test_fresh_live_map_limit_precedes_stale_route_annotation():
  route = [(0.0, 0.0), (0.0, 0.02)]
  params = NoParams()
  params.values = {
    "SpeedLimitMode": 4,
    "SpeedLimitPolicy": 3,  # map data priority
    "NavRouteSpeedLimits": {
      "source": "mapbox",
      "route_id": route_id(route),
      "distances_m": [0.0],
      "maxspeed_ms": [100 / 3.6],
    },
  }
  controller = RouteSpeedController(params)
  target = controller.update(route, True, (0.0, 0.0), 10.0, 40.0, resolver_speed_ms=120 / 3.6,
                             resolver_is_car_source=False, resolver_active=True)
  deadline = time.monotonic() + 2.0
  while time.monotonic() < deadline and target.resolver_target_ms is None:
    time.sleep(0.01)
    target = controller.update(route, False, (0.0, 0.0), 10.0, 40.0, resolver_speed_ms=120 / 3.6,
                               resolver_is_car_source=False, resolver_active=True)
  assert abs(target.resolver_target_ms - 120 / 3.6) < 1e-6


def test_map_data_priority_uses_mapbox_projection_without_a_live_limit():
  route = [(0.0, 0.0), (0.0, 0.02)]
  params = NoParams()
  params.values = {
    "SpeedLimitMode": 4,
    "SpeedLimitPolicy": 3,
    "SpeedLimitLookaheadFactorDown": 250,
    "NavRouteSpeedLimits": {
      "source": "mapbox",
      "route_id": route_id(route),
      "distances_m": [50.0, 100.0],
      "maxspeed_ms": [None, 50 / 3.6],
    },
  }
  controller = RouteSpeedController(params)
  target = controller.update(route, True, (0.0, 0.0), 10.0, 40.0, resolver_active=True)
  deadline = time.monotonic() + 2.0
  while time.monotonic() < deadline and target.resolver_target_ms is None:
    time.sleep(0.01)
    target = controller.update(route, False, (0.0, 0.0), 10.0, 40.0, resolver_active=True)

  assert target.active
  assert target.resolver_target_ms == 50 / 3.6
  assert target.v_target <= 50 / 3.6
