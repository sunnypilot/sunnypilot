"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

import time

from openpilot.cereal import messaging, custom
from opendbc.car import structs
from openpilot.common.constants import CV
from openpilot.common.gps import get_gps_location_service
from openpilot.common.params import Params
from openpilot.selfdrive.car.cruise import V_CRUISE_MAX
from openpilot.selfdrive.controls.lib.curve_speed import CurveSpeed
from openpilot.selfdrive.navigation.route_profile import osm_from_live_map_data
from openpilot.sunnypilot.selfdrive.controls.lib.e2e_alerts_helper import E2EAlertsHelper
from openpilot.sunnypilot.selfdrive.controls.lib.route_speed import RouteSpeedController, RouteSpeedTarget
from openpilot.sunnypilot.selfdrive.controls.lib.smart_cruise_control.smart_cruise_control import SmartCruiseControl
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_assist import SpeedLimitAssist
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_auto import SpeedLimitAuto
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_resolver import SpeedLimitResolver
from openpilot.sunnypilot.selfdrive.controls.lib.stop_hold import StopHold
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP
from openpilot.sunnypilot.models.helpers import get_active_bundle

LongitudinalPlanSource = custom.LongitudinalPlanSP.LongitudinalPlanSource
SpeedLimitSource = custom.LongitudinalPlanSP.SpeedLimit.Source


class NoCurveSpeed:
  def reset(self):
    pass

  def update(self, model, roll) -> float:
    return 0.0


class LongitudinalPlannerSP:
  dt: float

  def __init__(self, CP: structs.CarParams, CP_SP: structs.CarParamsSP, mpc):
    self.params = Params()
    self.gps_location_service = get_gps_location_service(self.params)
    self.route_speed = RouteSpeedController(self.params)
    self.route_speed_target = RouteSpeedTarget(False)
    self.events_sp = EventsSP()
    self.resolver = SpeedLimitResolver()
    self.scc = SmartCruiseControl()
    self.resolver = SpeedLimitResolver()
    # Assist is upstream sunnypilot's controller; Auto is the sticky variant.
    # Each one disables itself unless its own SpeedLimitMode is selected.
    self.sla_assist = SpeedLimitAssist(CP, CP_SP)
    self.sla_auto = SpeedLimitAuto(CP, CP_SP)
    self.generation = int(model_bundle.generation) if (model_bundle := get_active_bundle()) else None
    self.source = LongitudinalPlanSource.cruise
    self.e2e_alerts_helper = E2EAlertsHelper()
    self.openpilot_longitudinal = CP.openpilotLongitudinalControl

    self.output_v_target = 0.
    self.output_a_target = 0.
    self.stop_hold = StopHold()

  # LongitudinalPlanner assigns this every frame: a release shorter than the debounce keeps the stop
  @property
  def output_should_stop(self) -> bool:
    return self.stop_hold.should_stop

  @output_should_stop.setter
  def output_should_stop(self, should_stop: bool) -> None:
    self.stop_hold.update(should_stop)

  def _route_gps(self, sm: messaging.SubMaster) -> tuple[float, float] | None:
    valid = getattr(sm, "valid", None)
    if not isinstance(valid, dict) or not valid.get(self.gps_location_service, False):
      return None
    alive = getattr(sm, "alive", None)
    if not isinstance(alive, dict) or not alive.get(self.gps_location_service, False):
      return None
    recv_time = getattr(sm, "recv_time", None)
    if not isinstance(recv_time, dict):
      return None
    last_received = recv_time.get(self.gps_location_service)
    if last_received is None or time.monotonic() - last_received > 1.5:
      return None
    try:
      gps = sm[self.gps_location_service]
    except (KeyError, TypeError):
      return None
    if not getattr(gps, "hasFix", False):
      return None
    return float(gps.longitude), float(gps.latitude)

  def _route_osm(self, sm: messaging.SubMaster):
    valid = getattr(sm, "valid", None)
    if not isinstance(valid, dict) or not valid.get("liveMapDataSP", False):
      return None
    alive = getattr(sm, "alive", None)
    if not isinstance(alive, dict) or not alive.get("liveMapDataSP", False):
      return None
    try:
      map_data = sm["liveMapDataSP"]
    except (KeyError, TypeError):
      return None
    recv_time = getattr(sm, "recv_time", {})
    if not isinstance(recv_time, dict):
      return None
    map_received = recv_time.get("liveMapDataSP")
    gps_received = recv_time.get(self.gps_location_service)
    if map_received is None or gps_received is None:
      return None
    now = time.monotonic()
    ages = now - map_received
    gps_ages = now - gps_received
    return osm_from_live_map_data(map_data, ages, gps_ages)

  def _update_route_speed_target(self, sm: messaging.SubMaster, v_ego: float, v_cruise: float) -> RouteSpeedTarget:
    updated = getattr(sm, "updated", None)
    route_updated = bool(isinstance(updated, dict) and updated.get("navRoute"))
    alive = getattr(sm, "alive", None)
    route_alive = isinstance(alive, dict) and alive.get("navRoute", False)
    if not route_alive:
      target = RouteSpeedTarget(False, status="route unavailable", profile=self.route_speed.profile)
      self.route_speed_target = target
      return target
    nav_route = None
    if route_updated:
      try:
        message = sm["navRoute"]
      except (KeyError, TypeError):
        message = None
      if message is not None and getattr(sm, "valid", {}).get("navRoute", False):
        nav_route = [(float(c.longitude), float(c.latitude)) for c in message.coordinates]
      else:
        nav_route = []

    resolver_speed = self.resolver.speed_limit_final if self.resolver.speed_limit_valid else None
    target = self.route_speed.update(nav_route, route_updated, self._route_gps(sm), v_ego, v_cruise,
                                     self._route_osm(sm), resolver_speed,
                                     self.resolver.source == SpeedLimitSource.car, self.sla.is_active)
    self.route_speed_target = target
    return target

  def update_targets(self, sm: messaging.SubMaster, v_ego: float, a_ego: float, v_cruise: float) -> tuple[float, float]:
    CS = sm['carState']
    v_cruise_cluster_kph = min(CS.vCruiseCluster, V_CRUISE_MAX)
    v_cruise_cluster = v_cruise_cluster_kph * CV.KPH_TO_MS

    long_enabled = (sm['carControl'].longActive if self.openpilot_longitudinal else
                    sm['carControl'].enabled and CS.cruiseState.enabled)
    long_override = sm['carControl'].cruiseControl.override

    # Smart Cruise Control
    self.scc.update(sm, long_enabled or long_override, long_override, v_ego, a_ego, v_cruise)

    # Speed Limit Resolver
    auto = self.sla_auto
    current_only = auto.enabled and long_enabled and not auto.long_engaged_prev and not long_override
    hold_lower_limit = auto.enabled and auto.is_active and not long_override and v_ego > auto._speed_limit_final_last
    self.resolver.update(v_ego, sm, current_only=current_only, hold_lower_limit=hold_lower_limit)

    # Speed Limit Assist
    has_speed_limit = self.resolver.speed_limit_valid or self.resolver.speed_limit_last_valid
    for sla, sla_long_enabled in ((self.sla_assist, sm['carControl'].enabled), (self.sla_auto, long_enabled)):
      sla.update(sla_long_enabled, long_override, v_ego, a_ego, v_cruise_cluster, self.resolver.speed_limit,
                 self.resolver.speed_limit_final_last, has_speed_limit, self.resolver.distance, self.events_sp)

    targets = {
      LongitudinalPlanSource.cruise: (v_cruise, a_ego),
      LongitudinalPlanSource.sccVision: (self.scc.vision.output_v_target, self.scc.vision.output_a_target),
      LongitudinalPlanSource.sccMap: (self.scc.map.output_v_target, self.scc.map.output_a_target),
      LongitudinalPlanSource.speedLimitAssist: (self.sla.output_v_target, self.sla.output_a_target),
    }

    # Route mode combines the curve profile with the configured resolver target when speed-limit Assist/Auto is active.
    # The resulting route target then participates in the same min-speed selection as the existing planner targets.
    route_target = self._update_route_speed_target(sm, v_ego, v_cruise)
    if not long_enabled or long_override:
      route_target = RouteSpeedTarget(
        False, route_target.v_target, route_target.a_target, route_target.progress_m,
        route_target.posted_limit_ms, route_target.posted_source, route_target.posted_available,
        "driver override" if long_override else "longitudinal inactive", route_target.osm, route_target.profile,
        route_target.curve_target_ms, route_target.resolver_target_ms,
      )
      self.route_speed_target = route_target
    if route_target.active and long_enabled and not long_override:
      targets[LongitudinalPlanSource.routeSpeed] = (min(route_target.v_target, v_cruise), route_target.a_target)

    self.source = min(targets, key=lambda k: targets[k][0])
    self.output_v_target, self.output_a_target = targets[self.source]
    return self.output_v_target, self.output_a_target

  @property
  def sla(self) -> SpeedLimitAssist | SpeedLimitAuto:
    return self.sla_auto if self.sla_auto.enabled else self.sla_assist

  def update_sla_buttons(self, release_toggle: int, buttons_pressed: int) -> None:
    self.sla_assist.update_buttons(release_toggle)
    self.sla_auto.update_buttons(release_toggle, buttons_pressed)

  def _update_curve_speed(self) -> None:
    # with Smart Cruise Control vision on, curve slowdown is its job, not upstream's e2e curve offset
    scc_curves = self.scc.vision.enabled and self.openpilot_longitudinal
    if scc_curves != isinstance(self.curve_speed, NoCurveSpeed):
      self.curve_speed = NoCurveSpeed() if scc_curves else CurveSpeed(self.dt)

  def update(self, sm: messaging.SubMaster) -> None:
    self._update_curve_speed()

    self.events_sp.clear()
    self.e2e_alerts_helper.update(sm, self.events_sp)

  def publish_longitudinal_plan_sp(self, sm: messaging.SubMaster, pm: messaging.PubMaster) -> None:
    plan_sp_send = messaging.new_message('longitudinalPlanSP')

    plan_sp_send.valid = sm.all_checks(service_list=['carState', 'controlsState'])

    longitudinalPlanSP = plan_sp_send.longitudinalPlanSP
    longitudinalPlanSP.longitudinalPlanSource = self.source
    longitudinalPlanSP.vTarget = float(self.output_v_target)
    longitudinalPlanSP.aTarget = float(self.output_a_target)
    longitudinalPlanSP.events = self.events_sp.to_msg()

    # Smart Cruise Control
    smartCruiseControl = longitudinalPlanSP.smartCruiseControl
    # Vision Control
    sccVision = smartCruiseControl.vision
    sccVision.state = self.scc.vision.state
    sccVision.vTarget = float(self.scc.vision.output_v_target)
    sccVision.aTarget = float(self.scc.vision.output_a_target)
    sccVision.currentLateralAccel = float(self.scc.vision.current_lat_acc)
    sccVision.maxPredictedLateralAccel = float(self.scc.vision.max_pred_lat_acc)
    sccVision.enabled = self.scc.vision.is_enabled
    sccVision.active = self.scc.vision.is_active
    # Map Control
    sccMap = smartCruiseControl.map
    sccMap.state = self.scc.map.state
    sccMap.vTarget = float(self.scc.map.output_v_target)
    sccMap.aTarget = float(self.scc.map.output_a_target)
    sccMap.enabled = self.scc.map.is_enabled
    sccMap.active = self.scc.map.is_active

    # Speed Limit
    speedLimit = longitudinalPlanSP.speedLimit
    resolver = speedLimit.resolver
    resolver.speedLimit = float(self.resolver.speed_limit)
    resolver.speedLimitLast = float(self.resolver.speed_limit_last)
    resolver.speedLimitFinal = float(self.resolver.speed_limit_final)
    resolver.speedLimitFinalLast = float(self.resolver.speed_limit_final_last)
    resolver.speedLimitValid = self.resolver.speed_limit_valid
    resolver.speedLimitLastValid = self.resolver.speed_limit_last_valid
    resolver.speedLimitUnlimited = self.resolver.speed_limit_unlimited
    resolver.speedLimitLastUnlimited = self.resolver.speed_limit_last_unlimited
    resolver.speedLimitOffset = float(self.resolver.speed_limit_offset)
    resolver.distToSpeedLimit = float(self.resolver.distance)
    resolver.source = self.resolver.source
    assist = speedLimit.assist
    assist.state = self.sla.state
    assist.enabled = self.sla.is_enabled
    assist.active = self.sla.is_active
    assist.vTarget = float(self.sla.output_v_target)
    assist.aTarget = float(self.sla.output_a_target)

    # Route speed profile (separate from the resolver and its legal-limit display)
    route_speed = longitudinalPlanSP.routeSpeed
    target = self.route_speed_target
    route_speed.active = target.active
    route_speed.vTarget = float(target.v_target)
    route_speed.aTarget = float(target.a_target)
    route_speed.progress = float(target.progress_m)
    route_speed.postedLimit = float(target.posted_limit_ms or 0.0)
    route_speed.postedLimitSource = target.posted_source or ""
    route_speed.postedLimitAvailable = target.posted_available and target.posted_limit_ms is not None
    osm = target.osm
    route_speed.osmLimit = float(osm.current_ms if osm is not None and osm.current_valid and osm.fresh else 0.0)
    route_speed.osmLimitValid = bool(osm is not None and osm.current_valid and osm.fresh)
    route_speed.status = target.status

    # E2E Alerts
    e2eAlerts = longitudinalPlanSP.e2eAlerts
    e2eAlerts.greenLightAlert = self.e2e_alerts_helper.green_light_alert
    e2eAlerts.leadDepartAlert = self.e2e_alerts_helper.lead_depart_alert

    pm.send('longitudinalPlanSP', plan_sp_send)
