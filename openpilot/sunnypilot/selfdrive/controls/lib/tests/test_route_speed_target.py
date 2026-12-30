from types import SimpleNamespace
from unittest.mock import MagicMock

from openpilot.cereal import custom
from openpilot.sunnypilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlannerSP
from openpilot.sunnypilot.selfdrive.controls.lib.route_speed import RouteSpeedTarget
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_resolver import SpeedLimitSource

LongitudinalPlanSource = custom.LongitudinalPlanSP.LongitudinalPlanSource


def _planner(route_target: RouteSpeedTarget) -> LongitudinalPlannerSP:
  planner = object.__new__(LongitudinalPlannerSP)
  planner.openpilot_longitudinal = True
  planner.source = LongitudinalPlanSource.cruise
  planner.events_sp = MagicMock()
  planner.scc = SimpleNamespace(
    update=MagicMock(),
    vision=SimpleNamespace(output_v_target=30.0, output_a_target=0.0),
    map=SimpleNamespace(output_v_target=28.0, output_a_target=0.0),
  )
  planner.resolver = MagicMock()
  planner.resolver.speed_limit = 50 / 3.6
  planner.resolver.speed_limit_final_last = 50 / 3.6
  planner.resolver.speed_limit_valid = True
  planner.resolver.speed_limit_last_valid = True
  planner.resolver.distance = 0.0
  planner.sla_assist = SimpleNamespace(enabled=True, update=MagicMock(), output_v_target=22.0, output_a_target=0.0)
  planner.sla_auto = SimpleNamespace(enabled=False, update=MagicMock(), output_v_target=0.0, output_a_target=0.0,
                                     long_engaged_prev=False, is_active=False, _speed_limit_final_last=0.0)
  planner._update_route_speed_target = MagicMock(return_value=route_target)
  return planner


def _sm():
  car_state = SimpleNamespace(vCruiseCluster=90.0, cruiseState=SimpleNamespace(enabled=True), vEgo=15.0)
  car_control = SimpleNamespace(longActive=True, enabled=True, cruiseControl=SimpleNamespace(override=False))
  return {"carState": car_state, "carControl": car_control}


def test_route_target_joins_min_selection_as_its_own_source():
  planner = _planner(RouteSpeedTarget(True, 8.0, -1.0, 100.0, 12.0, "mapbox", True, "active"))
  v_target, _ = planner.update_targets(_sm(), v_ego=15.0, a_ego=0.0, v_cruise=25.0)
  assert planner.source == LongitudinalPlanSource.routeSpeed
  assert v_target == 8.0


def test_route_target_is_capped_by_manual_cruise():
  planner = _planner(RouteSpeedTarget(True, 30.0, 0.0, 100.0, None, None, False, "active"))
  v_target, _ = planner.update_targets(_sm(), v_ego=15.0, a_ego=0.0, v_cruise=20.0)
  assert v_target <= 20.0


def test_route_target_does_not_override_disengaged_or_driver_override():
  route_target = RouteSpeedTarget(True, 8.0, -1.0, 100.0, status="active")
  for long_active, override in ((False, False), (True, True)):
    planner = _planner(route_target)
    sm = _sm()
    sm["carControl"].longActive = long_active
    sm["carControl"].cruiseControl.override = override
    planner.update_targets(sm, v_ego=15.0, a_ego=0.0, v_cruise=25.0)
    assert planner.source != LongitudinalPlanSource.routeSpeed
    assert not planner.route_speed_target.active


def test_route_target_requires_live_navroute():
  planner = object.__new__(LongitudinalPlannerSP)
  planner.route_speed_target = RouteSpeedTarget(False)
  planner.route_speed = MagicMock()
  planner.route_speed.profile = object()

  class SubMaster(dict):
    valid = {"navRoute": True}
    alive = {"navRoute": False}
    updated = {"navRoute": True}

  target = planner._update_route_speed_target(SubMaster(), 10.0, 20.0)
  assert not target.active
  assert target.status == "route unavailable"
  planner.route_speed.update.assert_not_called()


def test_route_osm_rejects_missing_receive_timestamps():
  planner = object.__new__(LongitudinalPlannerSP)
  planner.gps_location_service = "gpsLocationExternal"

  class SubMaster(dict):
    valid = {"liveMapDataSP": True}
    alive = {"liveMapDataSP": True}
    recv_time = {"liveMapDataSP": 99.9}

  sm = SubMaster(liveMapDataSP=SimpleNamespace(speedLimitValid=True, speedLimit=20.0))
  assert planner._route_osm(sm) is None


def test_inactive_route_target_does_not_replace_existing_resolver_behavior():
  planner = _planner(RouteSpeedTarget(False, status="cleared"))
  v_target, _ = planner.update_targets(_sm(), v_ego=15.0, a_ego=0.0, v_cruise=25.0)
  assert planner.source == LongitudinalPlanSource.speedLimitAssist
  assert v_target == 22.0
  planner.resolver.update.assert_called_once()
  planner.sla_assist.update.assert_called_once()


def test_route_source_is_a_distinct_enum_value():
  assert LongitudinalPlanSource.routeSpeed != LongitudinalPlanSource.speedLimitAssist
  assert LongitudinalPlanSource.schema.enumerants["routeSpeed"] == LongitudinalPlanSource.routeSpeed


def test_route_target_reads_validity_from_submaster_not_navroute_payload():
  planner = object.__new__(LongitudinalPlannerSP)
  planner.route_speed_target = RouteSpeedTarget(False)
  planner.resolver = SimpleNamespace(speed_limit_valid=False, speed_limit_final=0.0, source=SpeedLimitSource.none)
  planner.sla_assist = SimpleNamespace(enabled=False, is_active=False)
  planner.sla_auto = SimpleNamespace(enabled=False, is_active=False)
  planner.route_speed = MagicMock()
  planner.route_speed.update.return_value = RouteSpeedTarget(True, 12.0, -1.0, 0.0, status="active")
  planner._route_gps = MagicMock(return_value=(8.0, 49.0))
  planner._route_osm = MagicMock(return_value=None)

  class SubMaster(dict):
    updated = {"navRoute": True}
    valid = {"navRoute": True}
    alive = {"navRoute": True}

  coordinates = [SimpleNamespace(longitude=8.0, latitude=49.0), SimpleNamespace(longitude=8.01, latitude=49.0)]
  sm = SubMaster(navRoute=SimpleNamespace(coordinates=coordinates))
  target = LongitudinalPlannerSP._update_route_speed_target(planner, sm, 10.0, 20.0)

  assert target.active
  planner.route_speed.update.assert_called_once()
  assert planner.route_speed.update.call_args.args[0] == [(8.0, 49.0), (8.01, 49.0)]


def test_route_gps_requires_a_fresh_live_fix(monkeypatch):
  planner = object.__new__(LongitudinalPlannerSP)
  planner.gps_location_service = "gpsLocationExternal"
  gps = SimpleNamespace(hasFix=True, longitude=8.0, latitude=49.0)

  class SubMaster(dict):
    valid = {"gpsLocationExternal": True}
    alive = {"gpsLocationExternal": True}
    recv_time = {"gpsLocationExternal": 99.0}

  monkeypatch.setattr("openpilot.sunnypilot.selfdrive.controls.lib.longitudinal_planner.time.monotonic", lambda: 100.0)
  sm = SubMaster(gpsLocationExternal=gps)
  assert planner._route_gps(sm) == (8.0, 49.0)

  sm.recv_time["gpsLocationExternal"] = 98.4
  assert planner._route_gps(sm) is None

  sm.recv_time["gpsLocationExternal"] = 99.9
  sm.alive["gpsLocationExternal"] = False
  assert planner._route_gps(sm) is None
