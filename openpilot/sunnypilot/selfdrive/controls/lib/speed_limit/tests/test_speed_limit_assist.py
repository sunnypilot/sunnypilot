"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

import time
from typing import cast

from openpilot.common.parameterized import parameterized

from openpilot.cereal import custom, messaging
from opendbc.car.car_helpers import interfaces
from opendbc.car.rivian.values import CAR as RIVIAN
from opendbc.car.structs import car
from opendbc.car.tesla.values import CAR as TESLA
from opendbc.car.toyota.values import CAR as TOYOTA
from openpilot.common.constants import CV
from openpilot.common.params import Params
from openpilot.common.realtime import DT_CTRL, DT_MDL
from openpilot.selfdrive.car.cruise import V_CRUISE_UNSET
from openpilot.sunnypilot import PARAMS_UPDATE_PERIOD
from openpilot.sunnypilot.selfdrive.car import interfaces as sunnypilot_interfaces
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import PCM_LONG_REQUIRED_MAX_SET_SPEED
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_assist import SpeedLimitAssist, \
  PRE_ACTIVE_GUARD_PERIOD, ACTIVE_STATES, CRUISE_BUTTON_CONFIRM_HOLD
from openpilot.sunnypilot.selfdrive.selfdrived.button_state_tracker import ButtonStateTracker
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP
from openpilot.common.test import OpenpilotTestCase

ButtonEvent = car.CarState.ButtonEvent
ButtonType = car.CarState.ButtonEvent.Type

SpeedLimitAssistState = custom.LongitudinalPlanSP.SpeedLimit.AssistState

ALL_STATES = tuple(SpeedLimitAssistState.schema.enumerants.values())

SPEED_LIMITS = {
  'residential': 25 * CV.MPH_TO_MS,  # 25 mph
  'city': 35 * CV.MPH_TO_MS,         # 35 mph
  'highway': 65 * CV.MPH_TO_MS,      # 65 mph
  'freeway': 80 * CV.MPH_TO_MS,      # 80 mph
}

DEFAULT_CAR = TOYOTA.TOYOTA_RAV4_TSS2


class TestSpeedLimitAssist(OpenpilotTestCase):
  car_name = DEFAULT_CAR

  def setup_method(self):
    self.params = Params()
    self.reset_custom_params()
    self.events_sp = EventsSP()
    CI = self._setup_platform(self.car_name)
    self.sla = SpeedLimitAssist(CI.CP, CI.CP_SP)
    self.sla.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.sla.pcm_op_long] / DT_MDL)
    self.pcm_long_max_set_speed = PCM_LONG_REQUIRED_MAX_SET_SPEED[self.sla.is_metric][1]  # use 80 MPH for now
    self.speed_conv = CV.MS_TO_KPH if self.sla.is_metric else CV.MS_TO_MPH

  def teardown_method(self):
    self.reset_state()

  def _setup_platform(self, car_name):
    CarInterface = interfaces[car_name]
    CP = CarInterface.get_non_essential_params(car_name)
    CP_SP = CarInterface.get_non_essential_params_sp(CP, car_name)
    CI = CarInterface(CP, CP_SP)
    CI.CP.openpilotLongitudinalControl = True  # always assume it's openpilot longitudinal
    sunnypilot_interfaces.setup_interfaces(CI, self.params)
    return CI

  def reset_custom_params(self):
    self.params.put("IsReleaseSpBranch", True, block=True)
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)
    self.params.put_bool("IsMetric", False, block=True)
    self.params.put("SpeedLimitOffsetType", 0, block=True)
    self.params.put("SpeedLimitValueOffset", 0, block=True)

  def reset_state(self):
    self.sla.state = SpeedLimitAssistState.disabled
    self.sla.frame = -1
    self.sla._speed_limit = 0.
    self.sla.speed_limit_prev = 0.
    self.sla._distance = 0.
    self.events_sp.clear()

  def initialize_active_state(self, initialize_v_cruise):
    self.sla.state = SpeedLimitAssistState.active
    self.sla.v_cruise_cluster = initialize_v_cruise
    self.sla.v_cruise_cluster_prev = initialize_v_cruise
    self.sla.prev_v_cruise_cluster_conv = round(initialize_v_cruise * self.speed_conv)

  def test_held_limit_interrupts_confirmation_of_higher_zone(self):
    low, high = SPEED_LIMITS['city'], SPEED_LIMITS['highway']
    self.sla._speed_limit = low
    assert self.sla.confirmed_limit(low, current=True) == low
    self.sla._speed_limit = high
    assert self.sla.confirmed_limit(high, current=True) == low
    self.sla.frame += int(1 / DT_MDL)
    assert self.sla.confirmed_limit(high, current=False) == low
    assert self.sla.confirmed_limit(high, current=True) == low
    self.sla.frame += int(1 / DT_MDL) - 1
    assert self.sla.confirmed_limit(high, current=True) == low
    self.sla.frame += 1
    assert self.sla.confirmed_limit(high, current=True) == high
    self.sla._speed_limit = low
    assert self.sla.confirmed_limit(low, current=True) == low

  def test_pending_raise_on_driver_bump(self):
    self.sla.pcm_op_long = True
    def step(limit, cruise):
      self.sla.update(True, False, 10., 0., cruise, limit, limit + 1, True, 0., self.events_sp)
      return self.sla._accepted

    assert step(10., 20.) == 11.
    assert step(15., 20.) == 11.
    assert step(15., 21.) == 16.
    assert step(17., 21.) == 16.
    self.sla.update_buttons(1 << ButtonType.accelCruise)
    assert step(17., 21.) == 18.
    assert step(19., 21.) == step(19., 21.) == 18.

  def test_pcm_reader_cap_banner(self):
    from types import SimpleNamespace as Obj
    from openpilot.sunnypilot.selfdrive.selfdrived.events import speed_limit_pre_active_alert
    cp = Obj(openpilotLongitudinalControl=True, pcmCruise=True)
    resolver = Obj(speedLimitValid=True, speedLimitFinalLast=40 * CV.MPH_TO_MS)
    plan = Obj(speedLimit=Obj(resolver=resolver, assist=Obj(vTarget=20 * CV.MPH_TO_MS, manualCap=0., confirmSpeed=70)))
    sm = cast(messaging.SubMaster, {'longitudinalPlanSP': plan})

    def banner(mph):
      cs = Obj(vCruiseCluster=mph * CV.MPH_TO_KPH)
      return speed_limit_pre_active_alert(cp, cs, sm, False, 0, None).alert_text_1

    prompt = speed_limit_pre_active_alert(cp, Obj(vCruiseCluster=45 * CV.MPH_TO_KPH), sm, False, 0, None)
    assert prompt.duration == int(.1 / DT_CTRL)
    assert banner(45) == 'SLA: 20 mph · set cruise to 70 mph to confirm'
    plan.speedLimit.assist.vTarget = 40 * CV.MPH_TO_MS
    assert banner(45).startswith('SLA: 40 mph')
    assert not banner(40) and not banner(35)
    resolver.speedLimitValid = False
    assert not banner(45)
    plan.speedLimit.assist.manualCap = 77 * CV.MPH_TO_MS
    assert banner(77) == 'Manual cap 77 mph · until next limit change'
    alert = speed_limit_pre_active_alert(cp, Obj(vCruiseCluster=124.), sm, True, 0, None)
    assert alert.alert_text_1 == 'Manual cap 124 km/h · until next limit change'
    assert alert.duration == int(1.5 / DT_CTRL)

  def _pcm_step(self, mph, gas=False, buttons=None):
    a = self.sla
    m = CV.MPH_TO_MS
    self.events_sp.clear()
    a.update(True, gas, 15., 0., mph*m, 38*m, 38*m, True, 0., self.events_sp, buttons, 12 if buttons else 1)
    return round(a.limit_release(a.output_v_target, mph*m) / m)

  def _engage_pcm(self, mph, ford=False):
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)
    self.params.put("IsMetric", False, block=True)
    self.sla.pcm_op_long = True
    self.sla._ford = ford
    for _ in range(int(5 / DT_MDL)):
      self._pcm_step(mph)

  def test_ford_timeout_set_plus(self):
    self._engage_pcm(49, ford=True)
    a = self.sla
    assert a.state == SpeedLimitAssistState.preActive
    for _ in range(int(15 / DT_MDL)):
      assert self._pcm_step(49) == 38
    assert a.state == SpeedLimitAssistState.inactive and a.reported_state == SpeedLimitAssistState.pending
    b = custom.CarStateSP.new_message(fordSetPress=10, fordSetStep=11, fordSetSpeed=55*CV.MPH_TO_MS, fordSetUp=True)
    assert self._pcm_step(55, buttons=b) == 38
    assert self._pcm_step(55, buttons=b) == 55
    assert self._pcm_step(55) == 55 and a.is_active
    assert self._pcm_step(55, gas=True) == 38 and a._manual_cap is None
    assert self._pcm_step(55) == 38 and not self.events_sp.names

  def test_confirmed_gas_tap(self):
    self._engage_pcm(70)
    for gas in (True, False, False):
      assert self._pcm_step(70, gas) == 38
      assert self.sla.is_active and not self.events_sp.names

  def test_unconfirmed_gas_tap(self):
    self._engage_pcm(49)
    timer = self.sla.pre_active_timer
    for gas in (True, False):
      assert self._pcm_step(49, gas) == 38
      assert self.sla.state == SpeedLimitAssistState.preActive
    assert self.sla.pre_active_timer == timer - 2
    for _ in range(timer):
      self._pcm_step(49)
    for gas in (True, False):
      self._pcm_step(49, gas)
      assert self.sla.output_v_target == V_CRUISE_UNSET
      assert self.sla.state == SpeedLimitAssistState.inactive and not self.events_sp.names

  def test_non_ford_pcm_timeout_releases_cap(self):
    self._engage_pcm(49, ford=False)
    a = self.sla
    assert a.state == SpeedLimitAssistState.preActive
    for _ in range(a.pre_active_timer - 1):
      assert self._pcm_step(49) == 38
    for _ in range(int(2 / DT_MDL)):
      self._pcm_step(49)
      assert a.output_v_target == V_CRUISE_UNSET
      assert a.state == a.reported_state == SpeedLimitAssistState.inactive
      assert not a.is_enabled and a._prompt_cap is None

  def test_release_only_when_binding(self):
    self._engage_pcm(30)
    assert self._pcm_step(35) == 35
    assert self._pcm_step(49) == 38
    assert self.sla.limit_release(20., 22.) == 38 * CV.MPH_TO_MS + DT_MDL

  def test_same_zone_offset(self):
    a = self.sla
    a._speed_limit = low = 40 * CV.MPH_TO_MS
    high = 45 * CV.MPH_TO_MS
    assert a.confirmed_limit(low, True) == low
    assert a.confirmed_limit(high, False) == low
    assert a.confirmed_limit(high, True) == high

  def test_ford_manual(self):
    a = self.sla
    a.pcm_op_long = a._ford = a.enabled = True
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)
    m = CV.MPH_TO_MS
    b = custom.CarStateSP.new_message(fordSetPress=10, fordSetStep=11, fordSetSpeed=77*m, fordSetUp=True)

    def step(zone=70, dash=77, buttons=None, enabled=True):
      a.update(enabled, False, 25., 0., dash*m, zone*m, (zone+3)*m, True, 0., self.events_sp, buttons, 12 if buttons else 1)
      return round(a.output_v_target / m)

    for _ in range(300):
      step(dash=76)
    assert step(dash=76) == 73
    assert step(buttons=b) == 73
    assert step(buttons=b) == 77 and a.is_active
    assert a.limit_release(55*m, 77*m) == 55*m
    assert step() == 77
    assert step(55) == 58 and a._manual_cap is None
    for _ in range(20):
      assert step() == 58
    assert step() == 73
    assert step(55) == 58
    b.fordSetStep, b.fordSetPress = 12, 11
    assert step(buttons=b) == 58
    assert step(buttons=b) == 77 and a._accepted == 73*m
    step(enabled=False)
    assert a._manual_cap is None

  def _ford_steps(self, speeds, lower=False, held=False):
    a = self.sla
    a.pcm_op_long = a._ford = a.enabled = True
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)
    m = CV.MPH_TO_MS
    zone = 25
    now = 0

    def frame(speed, press=0, current=True):
      nonlocal now
      now += 50_000_000
      b = custom.CarStateSP.new_message()
      if press:
        b.fordSetPress, b.fordSetStep = press, now - 1
        b.fordSetSpeed, b.fordSetUp = speed*m, True
      self.events_sp.clear()
      a.update(True, False, 10., 0., speed*m, zone*m if current else 0., zone*m, True, 0., self.events_sp, b, now)

    frame(speeds[0] - 1)
    start = now + 1
    for i, mph in enumerate(speeds):
      if lower and mph == 35:
        zone = 20
        frame(30)
        assert a._manual_cap is None
        assert a.output_v_target <= zone*m
        a.state = SpeedLimitAssistState.preActive
        a.pre_active_timer = 20
        for _ in range(2):
          frame(30)
          assert a.state == SpeedLimitAssistState.preActive and self.events_sp.names
      current = not (held and i)
      frame(mph, start if lower else now + 1, current)
      assert a._manual_cap != mph*m
      frame(mph, current=current)  # cluster stable, step no longer published
      assert a._manual_cap == mph*m and a.is_active and self.events_sp.names
      frame(mph, current=current)
      assert not self.events_sp.names

  def test_ford_held_plus_after_lower_limit(self):
    self._ford_steps([21, 25, 30, 35, 40, 45], lower=True)

  def test_ford_plus_last_valid_limit(self):
    self._ford_steps([30, 31, 32], held=True)

  def test_ford_plus_single_sample(self):
    self._ford_steps([21, 22])

  def test_missing_ford_messages(self):
    from types import SimpleNamespace
    from openpilot.selfdrive.car.ford_set import FordSet
    parser = SimpleNamespace(bus=0, vl={}, ts_nanos={})
    assert FordSet().update(parser, 100, 25., True) == (0, 0, 0.)

  def test_ford_press(self):
    from types import SimpleNamespace
    from openpilot.selfdrive.car.ford_set import FordSet, ENGINE, STEER, UP, DOWN
    for status, gas, resume, ok in [(3, 0, 0, False), (5, 1, 0, False), (4, 0, 1, False), (4, 0, 0, True)]:
      g = FordSet()
      b = {UP: 0, DOWN: 0, 'CcAsllButtnResPress': resume, 'CcAslButtnCnclPress': 0, 'CcButtnOnOffPress': 0}
      e = {'CcStat_D_Actl': status, 'CcOvrrdActv_B_Actl': gas}
      p = SimpleNamespace(bus=0, vl={ENGINE: e, STEER: b}, ts_nanos={STEER: {UP: 1}, ENGINE: {'CcOvrrdActv_B_Actl': 2}})
      g.update(p, 2, 20, True)
      b[UP] = 1
      g.update(p, 3, 20, True)
      e.update(CcStat_D_Actl=4, CcOvrrdActv_B_Actl=0)
      b['CcAsllButtnResPress'] = 0
      assert bool(g.update(p, 4, 21, True)[1]) == ok

  def test_initial_state(self):
    assert self.sla.state == SpeedLimitAssistState.disabled
    assert not self.sla.is_enabled
    assert not self.sla.is_active
    assert V_CRUISE_UNSET == self.sla.get_v_target_from_control()

  @parameterized.expand([RIVIAN.RIVIAN_R1, TESLA.TESLA_MODEL_Y], names=["car_name"])
  def test_disallowed_brands(self, car_name):
    """
      Speed Limit Assist is disabled for the following brands and conditions:
      - All Tesla and is a release branch;
      - All Rivian
    """
    self.car_name = car_name
    self.openpilot_setup_method()  # rebuild the platform for this brand

    assert not self.sla.enabled

    # stay disallowed even when the param may have changed from somewhere else
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)
    for _ in range(int(PARAMS_UPDATE_PERIOD / DT_MDL)):
      self.sla.update(True, False, SPEED_LIMITS['city'], 0, SPEED_LIMITS['highway'], SPEED_LIMITS['city'],
                      SPEED_LIMITS['city'], True, 0, self.events_sp)
    assert not self.sla.enabled

  def test_disabled(self):
    self.params.put("SpeedLimitMode", int(Mode.off), block=True)
    for _ in range(int(10. / DT_MDL)):
      self.sla.update(True, False, SPEED_LIMITS['city'], 0, SPEED_LIMITS['highway'], SPEED_LIMITS['city'], SPEED_LIMITS['city'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.disabled

  def test_transition_disabled_to_preactive(self):
    for _ in range(int(3. / DT_MDL)):
      self.sla.update(True, False, SPEED_LIMITS['city'], 0, SPEED_LIMITS['highway'], SPEED_LIMITS['city'], SPEED_LIMITS['city'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.preActive
    assert self.sla.is_enabled and not self.sla.is_active

  def test_transition_disabled_to_pending_no_speed_limit_not_max_initial_set_speed(self):
    for _ in range(int(3. / DT_MDL)):
      self.sla.update(True, False, SPEED_LIMITS['highway'], 0, SPEED_LIMITS['city'], 0, 0, False, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.pending
    assert self.sla.is_enabled and not self.sla.is_active

  def test_preactive_to_active_with_max_speed_confirmation(self):
    self.sla.state = SpeedLimitAssistState.preActive
    self.sla.update(True, False, SPEED_LIMITS['city'], 0, self.pcm_long_max_set_speed, SPEED_LIMITS['highway'],
                    SPEED_LIMITS['highway'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.active
    assert self.sla.is_enabled and self.sla.is_active
    assert self.sla.output_v_target == SPEED_LIMITS['highway']

  def test_preactive_timeout_to_inactive(self):
    self.sla.state = SpeedLimitAssistState.preActive
    self.sla.update(True, False, SPEED_LIMITS['city'], 0, SPEED_LIMITS['highway'], SPEED_LIMITS['city'], SPEED_LIMITS['city'], True, 0, self.events_sp)

    for _ in range(int(PRE_ACTIVE_GUARD_PERIOD[self.sla.pcm_op_long] / DT_MDL)):
      self.sla.update(True, False, SPEED_LIMITS['city'], 0, SPEED_LIMITS['highway'], SPEED_LIMITS['city'], SPEED_LIMITS['city'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.inactive

  def test_preactive_to_pending_no_speed_limit(self):
    self.sla.state = SpeedLimitAssistState.preActive
    self.sla.update(True, False, SPEED_LIMITS['highway'], 0, self.pcm_long_max_set_speed, 0, 0, False, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.pending
    assert self.sla.is_enabled and not self.sla.is_active

  def test_pending_to_active_when_speed_limit_available(self):
    self.sla.state = SpeedLimitAssistState.pending
    self.sla.v_cruise_cluster_prev = self.pcm_long_max_set_speed
    self.sla.prev_v_cruise_cluster_conv = round(self.pcm_long_max_set_speed * self.speed_conv)

    self.sla.update(True, False, SPEED_LIMITS['highway'], 0, self.pcm_long_max_set_speed,
                    SPEED_LIMITS['highway'], SPEED_LIMITS['highway'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.active

  def test_pending_to_adapting_when_below_speed_limit(self):
    self.sla.state = SpeedLimitAssistState.pending
    self.sla.v_cruise_cluster_prev = self.pcm_long_max_set_speed
    self.sla.prev_v_cruise_cluster_conv = round(self.pcm_long_max_set_speed * self.speed_conv)

    self.sla.update(True, False, SPEED_LIMITS['highway'] + 5, 0, self.pcm_long_max_set_speed,
                    SPEED_LIMITS['highway'], SPEED_LIMITS['highway'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.adapting
    assert self.sla.is_enabled and self.sla.is_active

  def test_active_to_adapting_transition(self):
    self.initialize_active_state(self.pcm_long_max_set_speed)

    self.sla.update(True, False, SPEED_LIMITS['highway'] + 2, 0, self.pcm_long_max_set_speed, SPEED_LIMITS['highway'],
                    SPEED_LIMITS['highway'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.adapting

  def test_adapting_to_active_transition(self):
    self.sla.state = SpeedLimitAssistState.adapting
    self.sla.v_cruise_cluster_prev = self.pcm_long_max_set_speed
    self.sla.prev_v_cruise_cluster_conv = round(self.pcm_long_max_set_speed * self.speed_conv)

    self.sla.update(True, False, SPEED_LIMITS['city'], 0, self.pcm_long_max_set_speed, SPEED_LIMITS['highway'],
                    SPEED_LIMITS['highway'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.active

  def test_manual_cruise_change_detection(self):
    self.sla.state = SpeedLimitAssistState.active
    expected_cruise = SPEED_LIMITS['highway']
    self.sla.v_cruise_cluster_prev = expected_cruise

    different_cruise = SPEED_LIMITS['highway'] + 5
    self.sla.update(True, False, SPEED_LIMITS['city'], 0, different_cruise, SPEED_LIMITS['city'], SPEED_LIMITS['city'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.inactive

  # TODO-SP: test lower CST cases
  def test_rapid_speed_limit_changes(self):
    self.initialize_active_state(self.pcm_long_max_set_speed)
    speed_limits = [SPEED_LIMITS['highway'], SPEED_LIMITS['freeway']]

    for _, speed_limit in enumerate(speed_limits):
      self.sla.update(True, False, speed_limit, 0, self.pcm_long_max_set_speed, speed_limit, speed_limit, True, 0, self.events_sp)
    assert self.sla.state in ACTIVE_STATES

  def test_invalid_speed_limits_handling(self):
    self.initialize_active_state(self.pcm_long_max_set_speed)

    invalid_limits = [-10, 0, 200 * CV.MPH_TO_MS]

    for invalid_limit in invalid_limits:
      self.sla.update(True, False, SPEED_LIMITS['city'], 0, self.pcm_long_max_set_speed, invalid_limit, SPEED_LIMITS['city'], True, 0, self.events_sp)
      assert isinstance(self.sla.output_v_target, (int, float))
      assert self.sla.output_v_target == V_CRUISE_UNSET or self.sla.output_v_target > 0

  def test_stale_data_handling(self):
    self.initialize_active_state(self.pcm_long_max_set_speed)
    old_speed_limit = SPEED_LIMITS['city']

    self.sla.update(True, False, SPEED_LIMITS['city'], 0, self.pcm_long_max_set_speed, 0, old_speed_limit, True, 0, self.events_sp)
    assert self.sla.state in ACTIVE_STATES
    assert self.sla.output_v_target == old_speed_limit

  def test_distance_based_adapting(self):
    self.sla.state = SpeedLimitAssistState.adapting
    self.sla.v_cruise_cluster_prev = self.pcm_long_max_set_speed
    self.sla.prev_v_cruise_cluster_conv = round(self.pcm_long_max_set_speed * self.speed_conv)

    distance = 100.0
    current_speed = SPEED_LIMITS['freeway']
    target_speed = SPEED_LIMITS['highway']

    self.sla.update(True, False, current_speed, 0, self.pcm_long_max_set_speed, target_speed, target_speed, True, distance, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.adapting
    assert self.sla.output_v_target == target_speed  # TODO-SP: assert expected accel, need to enable self.acceleration_solutions

  def test_long_disengaged_to_disabled(self):
    self.initialize_active_state(self.pcm_long_max_set_speed)

    self.sla.update(False, False, SPEED_LIMITS['city'], 0, self.pcm_long_max_set_speed, SPEED_LIMITS['city'],
                    SPEED_LIMITS['city'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.disabled
    assert self.sla.output_v_target == V_CRUISE_UNSET

  def test_maintain_states_with_no_changes(self):
    """Test that states are maintained when no significant changes occur"""
    test_states = [
      SpeedLimitAssistState.preActive,
      SpeedLimitAssistState.pending,
      SpeedLimitAssistState.active,
      SpeedLimitAssistState.adapting
    ]

    for state in test_states:
      self.sla.state = state

      initial_state = state

      self.sla.update(True, False, SPEED_LIMITS['city'], 0, self.pcm_long_max_set_speed, SPEED_LIMITS['city'], SPEED_LIMITS['city'], True, 0, self.events_sp)

      assert self.sla.state in ALL_STATES  # Sanity check

      if initial_state == SpeedLimitAssistState.preActive:
        assert self.sla.state in [SpeedLimitAssistState.preActive, SpeedLimitAssistState.active]
      elif initial_state in ACTIVE_STATES:
        assert self.sla.state in ACTIVE_STATES


class TestButtonStateTrackerSLAIntegration(OpenpilotTestCase):

  def setup_method(self):

    self.tracker = ButtonStateTracker()
    self.params = Params()
    self.params.put("IsReleaseSpBranch", True, block=True)
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)
    self.params.put_bool("IsMetric", False, block=True)
    self.params.put("SpeedLimitOffsetType", 0, block=True)
    self.params.put("SpeedLimitValueOffset", 0, block=True)

    CarInterface = interfaces[DEFAULT_CAR]
    CP = CarInterface.get_non_essential_params(DEFAULT_CAR)
    CP.openpilotLongitudinalControl = True
    CP_SP = CarInterface.get_non_essential_params_sp(CP, DEFAULT_CAR)
    self.sla = SpeedLimitAssist(CP, CP_SP)

  def _make_cs(self, events=None) -> car.CarState:
    CS = car.CarState()
    CS.buttonEvents = events or []
    return CS

  def _run_ctrl_frames(self, frames: list[car.CarState]) -> None:
    for cs in frames:
      self.tracker.update(cs)

  def test_button_confirm_via_tracker(self) -> None:
    self._run_ctrl_frames([
      self._make_cs([ButtonEvent(type=ButtonType.accelCruise, pressed=True)]),
      self._make_cs(),
      self._make_cs([ButtonEvent(type=ButtonType.accelCruise, pressed=False)]),
      self._make_cs(),
      self._make_cs(),
    ])
    self.sla.update_buttons(self.tracker.release_toggle)
    assert self.sla._get_button_release(req_plus=True, req_minus=False)

  def test_rapid_press_release_between_polls(self) -> None:
    self.sla.update_buttons(self.tracker.release_toggle)

    self._run_ctrl_frames([
      self._make_cs([ButtonEvent(type=ButtonType.decelCruise, pressed=True)]),
      self._make_cs([ButtonEvent(type=ButtonType.decelCruise, pressed=False)]),
      self._make_cs(),
      self._make_cs(),
      self._make_cs(),
    ])
    self.sla.update_buttons(self.tracker.release_toggle)
    assert self.sla._get_button_release(req_plus=False, req_minus=True)

  def test_multiple_releases_between_polls(self) -> None:
    self.sla.update_buttons(self.tracker.release_toggle)

    self._run_ctrl_frames([
      self._make_cs([
        ButtonEvent(type=ButtonType.accelCruise, pressed=True),
        ButtonEvent(type=ButtonType.decelCruise, pressed=True),
      ]),
      self._make_cs([
        ButtonEvent(type=ButtonType.accelCruise, pressed=False),
        ButtonEvent(type=ButtonType.decelCruise, pressed=False),
      ]),
    ])
    self.sla.update_buttons(self.tracker.release_toggle)
    assert self.sla._get_button_release(req_plus=True, req_minus=False)
    assert self.sla._get_button_release(req_plus=False, req_minus=True)

  def test_no_false_positive_same_toggle(self) -> None:
    self.sla.update_buttons(self.tracker.release_toggle)
    self.sla.update_buttons(self.tracker.release_toggle)
    assert not self.sla._get_button_release(req_plus=True, req_minus=False)
    assert not self.sla._get_button_release(req_plus=False, req_minus=True)

  def test_button_confirm_expires(self) -> None:
    self._run_ctrl_frames([
      self._make_cs([ButtonEvent(type=ButtonType.accelCruise, pressed=True)]),
      self._make_cs([ButtonEvent(type=ButtonType.accelCruise, pressed=False)]),
    ])
    self.sla.update_buttons(self.tracker.release_toggle)
    time.sleep(CRUISE_BUTTON_CONFIRM_HOLD + 0.1)
    assert not self.sla._get_button_release(req_plus=True, req_minus=False)
