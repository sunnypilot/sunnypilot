import json
import math
import time
from pathlib import Path

import numpy as np

from openpilot.common.constants import CV
from openpilot.selfdrive.controls.lib.longitudinal_limits import MAX_COMFORT_ACCEL
from openpilot.selfdrive.navigation.route_profile import (
  MAX_CURVE_SPEED_MS, ROUTE_MAX_ACCEL_MS2, ROUTE_MAX_DECEL_MS2, PostedLimitLayer, RouteSpeedProfile,
  apply_acceleration_envelope, apply_braking_envelope, build_route_speed_profile, compute_curvature,
  curve_speed_limit, filter_short_curve_events, parse_maxspeed_annotation, release_curve_caps_after_minima,
  max_start_speed, route_id, sample_route, slow_distance,
)

FIXTURE = Path(__file__).with_name("fixtures") / "route_fixture.json"


def fixture():
  with open(FIXTURE, encoding="utf-8") as fixture_file:
    return json.load(fixture_file)


def circle(radius_m: float, count: int = 400) -> np.ndarray:
  """A small circle in local meters converted to longitude/latitude around a fixed origin."""
  origin_lon, origin_lat = 0.0, 0.0
  meters_per_degree = 111195.0
  angle = np.linspace(0, 2 * math.pi, count, endpoint=False)
  x = radius_m * np.cos(angle)
  y = radius_m * np.sin(angle)
  return np.column_stack((origin_lon + x / meters_per_degree, origin_lat + y / meters_per_degree))


def test_samples_full_route_by_distance():
  data = fixture()
  distances, coordinates, points = sample_route(data["coordinates"], spacing=2.0)
  assert len(distances) == len(coordinates)
  assert distances[0] == 0.0
  assert np.all(np.diff(distances) > 0)
  # The last sample is the route end and every sample is a linear interpolation of a route segment.
  assert np.allclose(coordinates[-1], points[-1])
  assert distances[-1] > 8_000.0
  assert np.all(np.isfinite(coordinates))


def test_linear_interpolation_not_spline():
  route = np.array([[0.0, 0.0], [0.0, 0.01]])
  _distances, coordinates, _ = sample_route(route, spacing=10.0)
  # 0.01 degrees of latitude is 1111.95 m at the equator; samples lie on the straight segment.
  assert np.allclose(coordinates[:, 0], 0.0)
  steps = np.diff(coordinates[:, 1])
  assert np.allclose(steps[:-1], steps[0])  # the last step is the remainder to the route end
  assert coordinates[-1, 1] == route[-1, 1]


def test_curvature_matches_radius():
  route = circle(100.0)
  distances, coordinates, _ = sample_route(route, spacing=2.0)
  curvature = compute_curvature(coordinates, distances)
  middle = curvature[20:-20]
  assert np.all(np.isfinite(middle))
  assert abs(float(np.median(middle)) - 0.01) < 0.002
  speeds = curve_speed_limit(curvature)
  assert abs(float(np.median(speeds[20:-20])) - math.sqrt(2.8 / 0.01)) < 1.0


def test_manual_cruise_ceiling():
  route = np.array(fixture()["coordinates"])
  v_cruise = 12.5
  profile = build_route_speed_profile(route, v_cruise)
  assert profile is not None
  assert float(profile.desired_speeds.max()) <= v_cruise + 1e-9
  assert profile.speed_at(0.0) <= v_cruise + 1e-9


def test_curve_target_lead_time_scales_with_current_speed():
  distances = np.array([0.0, 50.0, 100.0, 150.0])
  speeds = np.array([30.0, 30.0, 15.0, 15.0])
  profile = RouteSpeedProfile(
    coordinates=np.zeros((4, 2)), distances=distances, curvatures=np.zeros(4), curve_speeds=speeds,
    desired_speeds=speeds, posted=PostedLimitLayer(np.full(4, np.nan)), v_cruise=30.0,
  )
  slow_advance = profile.speed_at(0.0, preview_delay_s=3.6, current_speed_ms=8.33)
  fast_advance = profile.speed_at(0.0, preview_delay_s=3.6, current_speed_ms=30.0)
  assert slow_advance is not None and fast_advance is not None
  assert fast_advance < slow_advance


def test_short_substantial_turn_survives_but_lane_shift_dip_is_filtered():
  distances = np.arange(0.0, 102.0, 2.0)
  speeds = np.full(len(distances), 30.0)
  speeds[20:41] = 20.0
  roundabout_curvature = np.zeros(len(distances))
  roundabout_curvature[19:42] = 0.04  # 44 m of sustained turn exceeds the 60 degree exception.
  lane_shift_curvature = np.zeros(len(distances))
  lane_shift_curvature[19:42] = 0.003
  roundabout = filter_short_curve_events(speeds, distances, 30.0, curvature=roundabout_curvature)
  lane_shift = filter_short_curve_events(speeds, distances, 30.0, curvature=lane_shift_curvature)
  assert np.min(roundabout) == 20.0
  assert np.all(lane_shift == 30.0)


def test_curve_cap_releases_after_each_minimum_until_next_curve():
  speeds = np.array([30.0, 25.0, 20.0, 15.0, 20.0, 25.0, 30.0, 25.0, 20.0, 15.0, 20.0, 25.0])
  released = release_curve_caps_after_minima(speeds, 30.0)
  assert np.allclose(released, [30.0, 25.0, 20.0, 15.0, 30.0, 30.0, 30.0, 25.0, 20.0, 15.0, 30.0, 30.0])


def test_route_acceleration_limit_uses_shared_planner_limit():
  assert ROUTE_MAX_ACCEL_MS2 == MAX_COMFORT_ACCEL


def test_braking_envelope_starts_early_and_respects_limits():
  distances = np.arange(0, 202, 2.0)
  speeds = np.full(len(distances), 25.0)
  speeds[-20:] = 8.0  # a curve 40 m before the end
  desired = apply_braking_envelope(speeds, distances)
  assert desired[-21] < 25.0
  assert desired[0] < 25.0  # enough route was given to start slowing well before the corner
  for i in range(len(desired) - 1):
    assert desired[i] <= max_start_speed(8.0, float(distances[-20] - distances[i])) + 0.15
  assert slow_distance(20.0, 5.0, ROUTE_MAX_DECEL_MS2, 0.6) > slow_distance(20.0, 5.0, ROUTE_MAX_DECEL_MS2, 5.0)


def test_acceleration_envelope_recovers_gradually_after_curve():
  distances = np.arange(0, 102, 2.0)
  speeds = np.full(len(distances), 25.0)
  speeds[:20] = 8.0
  desired = apply_acceleration_envelope(speeds, distances)
  assert desired[20] < 25.0
  assert desired[30] < 25.0
  assert desired[-1] <= 25.0
  recovery = np.diff(desired[19:30])
  assert np.all(recovery > 0.0)
  assert recovery[0] < recovery[-1]  # acceleration builds under the jerk limit instead of jumping to the cap
  assert float(recovery.max()) < 0.31  # m/s per 2 m sample


def test_second_curve_still_gets_an_early_braking_envelope_after_recovery():
  distances = np.arange(0, 802, 2.0)
  speeds = np.full(len(distances), 25.0)
  speeds[60:80] = 8.0
  speeds[300:320] = 6.0
  desired = apply_acceleration_envelope(apply_braking_envelope(speeds, distances), distances)
  assert desired[100] > desired[80]  # recovery after the first curve
  assert desired[280] < 25.0  # starts slowing well before the second curve
  assert desired[300] <= 6.0 + 1e-9


def test_posted_limit_gaps_are_not_fabricated():
  route = np.array(fixture()["coordinates"])
  from openpilot.selfdrive.navigation.route_profile import OsmLiveLimit

  unavailable = build_route_speed_profile(route, 22.0, osm=OsmLiveLimit(current_ms=11.0, current_valid=True))
  assert unavailable is not None
  assert unavailable.posted.available is False
  assert not np.any(np.isfinite(unavailable.posted.values_ms))  # OSM is never spread across the route
  assert unavailable.posted.gaps == [(0, len(unavailable.posted.values_ms))]
  assert "OSM" in unavailable.osm_route_gaps()

  annotation = parse_maxspeed_annotation({"distance": [100.0, 100.0, 100.0], "maxspeed": [50, None, 30]},
                                         route_length=unavailable.length_m)
  assert annotation is not None
  profile = build_route_speed_profile(route, 22.0, annotation)
  assert profile is not None
  assert profile.posted.source == "mapbox"
  assert profile.posted.available is True
  assert profile.posted.complete is False
  assert len(profile.posted.gaps) >= 1


def test_parses_mapbox_maxspeed_objects_and_units():
  annotation = parse_maxspeed_annotation({
    "distance": [100.0, 100.0, 100.0, 100.0],
    "maxspeed": [
      {"speed": 50, "unit": "km/h"},
      {"speed": 50, "unit": "mph"},
      {"unknown": True},
      {"none": True},
    ],
  })
  assert annotation is not None
  assert np.isclose(annotation.speeds_ms[0], 50 * CV.KPH_TO_MS)
  assert np.isclose(annotation.speeds_ms[1], 50 * 0.44704)
  assert np.isnan(annotation.speeds_ms[2])
  assert np.isinf(annotation.speeds_ms[3])  # maxspeed=none means unrestricted.


def test_route_id_is_stable_across_float_widths():
  route = np.array(fixture()["coordinates"], dtype=np.float64)
  as_float32 = route.astype(np.float32).astype(np.float64)
  assert route_id(route) == route_id(as_float32)


def test_route_id_changes_with_geometry():
  route = np.array([[0.0, 0.0], [0.0, 0.01]])
  changed = route.copy()
  changed[1, 0] += 1e-5
  assert route_id(route) != route_id(changed)


def test_curve_speed_is_bounded():
  speeds = curve_speed_limit(np.zeros(10))
  assert np.all(speeds <= MAX_CURVE_SPEED_MS)
  assert np.all(speeds >= 2.0)


class NoParams:
  def __init__(self, values=None):
    self.values = values or {}

  def get(self, key, return_default=False):
    return self.values.get(key)

  def get_bool(self, key):
    return bool(self.values.get(key, key == "SmartCruiseControlRoute"))


def wait_for_target(controller, gps, v_ego, v_cruise):
  deadline = time.monotonic() + 2.0
  target = controller.target
  while time.monotonic() < deadline and not target.active:
    time.sleep(0.005)
    target = controller.update(None, False, gps, v_ego, v_cruise, None)
  assert target.active
  return target


def test_controller_recomputes_on_route_change_and_clears():
  from openpilot.sunnypilot.selfdrive.controls.lib.route_speed import RouteSpeedController

  data = fixture()
  route = np.asarray(data["coordinates"])
  changed = route.copy()
  changed[20:, 1] += 0.0002
  controller = RouteSpeedController(NoParams())
  gps = (route[10, 0], route[10, 1])
  controller.update(route, True, gps, 10.0, 22.0, None)
  first = wait_for_target(controller, gps, 10.0, 22.0)
  assert first.active
  old_id = controller.route_id
  assert old_id == route_id(route)
  changed_gps = (changed[10, 0], changed[10, 1])
  controller.update(changed, True, changed_gps, 10.0, 22.0, None)
  second = wait_for_target(controller, changed_gps, 10.0, 22.0)
  assert second.active
  assert controller.route_id == route_id(changed) != old_id
  # No GPS clears the cap but keeps the geometry ready for the next fix.
  assert controller.update(None, False, None, 10.0, 22.0, None).active is False
  assert controller.update(None, False, changed_gps, 10.0, 22.0, None).active is True
  # A transient off-route fix deactivates the cap without discarding route geometry.
  off = (changed[0, 0] + 0.01, changed[0, 1] + 0.01)
  assert controller.update(None, False, off, 10.0, 22.0, None).active is False
  assert controller.profile is not None
  assert controller.update(None, False, changed_gps, 10.0, 22.0, None).active is True
  # An empty route is unavailable.
  assert controller.update([], True, None, 10.0, 22.0, None).status == "unavailable"
  assert controller.profile is None


def test_controller_clears_a_stale_route():
  from openpilot.sunnypilot.selfdrive.controls.lib.route_speed import RouteSpeedController

  data = fixture()
  route = np.asarray(data["coordinates"])
  controller = RouteSpeedController(NoParams())
  gps = (route[10, 0], route[10, 1])
  controller.update(route, True, gps, 10.0, 22.0, None)
  assert wait_for_target(controller, gps, 10.0, 22.0).active
  controller._last_route_update -= 31.0
  target = controller.update(None, False, gps, 10.0, 22.0, None)
  assert target.active is False
  assert target.status == "stale route"


def test_controller_manual_ceiling_and_mapbox_source():
  from openpilot.sunnypilot.selfdrive.controls.lib.route_speed import RouteSpeedController

  data = fixture()
  route = np.asarray(data["coordinates"])
  annotation = parse_maxspeed_annotation(data["mapbox_annotation"], route_length=8500.0)
  params = NoParams({
    "NavRouteSpeedLimits": {
      "source": "mapbox", "route_id": route_id(route),
      "distances_m": annotation.distances_m.tolist(),
      "maxspeed_ms": [None if not np.isfinite(v) else float(v) for v in annotation.speeds_ms],
      "scaled": annotation.scaled,
    },
  })
  controller = RouteSpeedController(params)
  gps = (route[10, 0], route[10, 1])
  controller.update(route, True, gps, 5.0, 20.0, None)
  target = wait_for_target(controller, gps, 5.0, 20.0)
  assert target.active
  assert target.v_target <= 20.0
  assert target.posted_available
  assert target.posted_source == "mapbox"


def test_controller_does_not_use_annotations_for_a_different_route():
  from openpilot.sunnypilot.selfdrive.controls.lib.route_speed import RouteSpeedController

  data = fixture()
  route = np.asarray(data["coordinates"])
  annotation = parse_maxspeed_annotation(data["mapbox_annotation"], route_length=8500.0)
  params = NoParams({
    "NavRouteSpeedLimits": {
      "source": "mapbox", "route_id": "stale",
      "distances_m": annotation.distances_m.tolist(),
      "maxspeed_ms": annotation.speeds_ms.tolist(),
    },
  })
  controller = RouteSpeedController(params)
  gps = (route[10, 0], route[10, 1])
  controller.update(route, True, gps, 5.0, 20.0, None)
  target = wait_for_target(controller, gps, 5.0, 20.0)
  assert target.active
  assert target.posted_available is False
