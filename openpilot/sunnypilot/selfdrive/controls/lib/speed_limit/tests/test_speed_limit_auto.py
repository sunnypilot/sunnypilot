"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.common.parameterized import parameterized

from openpilot.cereal import custom
from opendbc.car.car_helpers import interfaces
from opendbc.car.structs import car
from opendbc.car.toyota.values import CAR as TOYOTA
from openpilot.common.constants import CV
from openpilot.common.params import Params
from openpilot.common.realtime import DT_MDL
from openpilot.sunnypilot import PARAMS_UPDATE_PERIOD
from openpilot.sunnypilot.selfdrive.car import interfaces as sunnypilot_interfaces
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import PCM_LONG_REQUIRED_MAX_SET_SPEED
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_auto import (
  SpeedLimitAuto, V_CRUISE_UNSET, is_suspicious_drop,
)
from openpilot.sunnypilot.selfdrive.selfdrived.button_state_tracker import ButtonStateTracker
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP
from openpilot.common.test import OpenpilotTestCase

ButtonEvent = car.CarState.ButtonEvent
ButtonType = car.CarState.ButtonEvent.Type
EventNameSP = custom.OnroadEventSP.EventName
State = custom.LongitudinalPlanSP.SpeedLimit.AssistState

DEFAULT_CAR = TOYOTA.TOYOTA_RAV4_TSS2
KPH = CV.KPH_TO_MS


class TestSpeedLimitAuto(OpenpilotTestCase):
  def setup_method(self):
    self.params = Params()
    self.params.put("IsReleaseSpBranch", True, block=True)
    self.params.put("SpeedLimitMode", int(Mode.auto), block=True)
    self.params.put_bool("IsMetric", True, block=True)
    self.params.put("SpeedLimitOffsetType", 0, block=True)
    self.params.put("SpeedLimitValueOffset", 0, block=True)
    self.events_sp = EventsSP()

    CarInterface = interfaces[DEFAULT_CAR]
    CP = CarInterface.get_non_essential_params(DEFAULT_CAR)
    CP_SP = CarInterface.get_non_essential_params_sp(CP, DEFAULT_CAR)
    CI = CarInterface(CP, CP_SP)
    CI.CP.openpilotLongitudinalControl = True
    sunnypilot_interfaces.setup_interfaces(CI, self.params)
    self.sla = SpeedLimitAuto(CI.CP, CI.CP_SP)
    self.toggle = 0
    self.pcm_max_kph = PCM_LONG_REQUIRED_MAX_SET_SPEED[True][1] * CV.MS_TO_KPH

  def _non_pcm(self):
    self.sla.CP.pcmCruise = False
    self.sla.pcm_op_long = False

  def _update(self, set_kph, limit_kph, long_enabled=True, long_override=False, distance=0., v_ego_kph=50.):
    limit = limit_kph * KPH
    self.events_sp.clear()
    self.sla.update(long_enabled, long_override, v_ego_kph * KPH, 0., set_kph * KPH,
                    limit, limit, limit > 0, distance, self.events_sp)
    return self.sla.state

  def _press(self, button):
    # A full driver press: sampled pressed, then released.
    bit = 1 << button
    self.sla.update_buttons(self.toggle, bit)
    self.toggle ^= bit
    self.sla.update_buttons(self.toggle, 0)

  def _engage(self, set_kph, limit_kph, frames=int(1. / DT_MDL)):
    for _ in range(frames):
      self._update(set_kph, limit_kph)
    return self.sla.state

  # --- mode and engagement ---

  def test_only_runs_in_auto_mode(self):
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)
    self.sla.frame = 0
    self.sla.update_params()
    assert not self.sla.enabled
    self._non_pcm()
    assert self._engage(100, 100) == State.disabled
    assert self.sla.output_v_target == V_CRUISE_UNSET

  def test_switching_to_auto_while_engaged_takes_over(self):
    self._non_pcm()
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)
    self.sla.frame = 0
    self._engage(100, 80)
    assert self.sla.state == State.disabled

    self.params.put("SpeedLimitMode", int(Mode.auto), block=True)
    self.sla.frame = 0
    assert self._update(100, 80) == State.active
    assert self.sla.output_v_target == 80 * KPH

  @parameterized.expand([False, True], names=["pcm_op_long"])
  def test_engagement_accepts_current_zone(self, pcm_op_long):
    if not pcm_op_long:
      self._non_pcm()
    set_kph = self.pcm_max_kph if pcm_op_long else 100
    assert self._update(set_kph, 100) in (State.active, State.adapting)
    assert self.sla.output_v_target == 100 * KPH

  def test_engagement_without_limit_waits_then_follows(self):
    self._non_pcm()
    assert self._engage(60, 0) == State.pending
    assert self._update(60, 50) == State.active
    assert self.sla.output_v_target == 50 * KPH

  @parameterized.expand([ButtonType.decelCruise, ButtonType.setCruise, ButtonType.accelCruise, ButtonType.resumeCruise],
                        names=["button"])
  def test_every_engagement_starts_in_auto(self, button):
    self._non_pcm()
    self._press(button)
    assert self._update(63.4, 100) == State.active
    assert self.sla.output_v_target == 100 * KPH

  def test_gas_override_engagement_settles_into_auto(self):
    self._non_pcm()
    self._press(ButtonType.setCruise)
    self._update(63.4, 100, long_enabled=False, long_override=True)
    assert self._engage(63.4, 100) == State.active

  def test_resume_after_override_returns_to_auto(self):
    self._non_pcm()
    self._engage(100, 100)
    self._press(ButtonType.accelCruise)
    assert self._update(110, 100) == State.inactive
    assert self._update(110, 100, long_enabled=False) == State.disabled

    self._press(ButtonType.resumeCruise)
    assert self._update(110, 100) == State.active

  def test_resume_on_gas_keeps_active(self):
    self._non_pcm()
    self._engage(100, 100)
    self._press(ButtonType.resumeCruise)
    assert self._update(100, 100, long_enabled=False, long_override=True) == State.active
    assert self._update(100, 100) == State.active

  # --- +/- override ---

  @parameterized.expand([ButtonType.accelCruise, ButtonType.decelCruise], names=["button"])
  def test_plus_minus_override_lasts_until_next_limit(self, button):
    self._non_pcm()
    self._engage(100, 100)
    self._press(button)
    override_kph = 110 if button == ButtonType.accelCruise else 90
    assert self._update(override_kph, 100) == State.inactive
    assert self.sla.output_v_target == V_CRUISE_UNSET

    # The override holds while the limit stays the same, including a brief dropout.
    for _ in range(int(10. / DT_MDL)):
      assert self._update(override_kph, 100) == State.inactive
    assert self._update(override_kph, 0) == State.inactive
    assert self._update(override_kph, 100) == State.inactive

    # The next speed-limit change returns to Auto with the new limit.
    assert self._update(override_kph, 80) == State.active
    assert self.sla.output_v_target == 80 * KPH
    assert EventNameSP.speedLimitPreActive not in self.events_sp.events

  def test_override_then_suspicious_drop_prompts_and_keeps_driver_speed(self):
    self._non_pcm()
    self._engage(120, 120)
    self._press(ButtonType.accelCruise)
    assert self._update(130, 120) == State.inactive

    assert self._update(130, 50) == State.preActive
    assert EventNameSP.speedLimitPreActive in self.events_sp.events
    assert self.sla.output_v_target == V_CRUISE_UNSET
    assert self._update(50, 50) == State.active

  def test_selecting_target_returns_to_auto(self):
    self._non_pcm()
    self._engage(100, 100)
    self._press(ButtonType.decelCruise)
    assert self._update(90, 100) == State.inactive
    self._press(ButtonType.accelCruise)
    assert self._update(100, 100) == State.active

  @parameterized.expand([False, True], names=["pcm_op_long"])
  def test_set_speed_change_without_button_stays_auto(self, pcm_op_long):
    if not pcm_op_long:
      self._non_pcm()
    set_kph = self.pcm_max_kph if pcm_op_long else 100
    self._engage(set_kph, 100)
    for other_kph in (set_kph + 7, set_kph - 13, set_kph + 2):
      assert self._update(other_kph, 100) in (State.active, State.adapting)

  def test_button_press_during_guard_period_is_not_override(self):
    self._non_pcm()
    self._update(100, 100)
    self._press(ButtonType.accelCruise)
    assert self.sla.manual_override_guard_timer > 0
    assert self._update(101, 100) == State.active

  def test_limit_change_on_same_update_as_button_press_keeps_auto_sticky(self):
    self._non_pcm()
    self._engage(100, 100)
    self._press(ButtonType.accelCruise)

    assert self._update(110, 80) == State.active
    assert self.sla.output_v_target == 80 * KPH

  def test_follows_ordinary_limit_changes(self):
    self._non_pcm()
    self._engage(100, 100)
    for limit in (80, 60, 100, 130, 80):
      assert self._update(100, limit) == State.active
      assert self.sla.output_v_target == limit * KPH
      assert EventNameSP.speedLimitPreActive not in self.events_sp.events

  def test_gas_override_keeps_auto_and_follows_limits(self):
    self._non_pcm()
    self._engage(100, 100)
    assert self._update(100, 90, long_enabled=False, long_override=True) == State.active
    assert self.sla.output_v_target == 90 * KPH
    assert self._update(90, 90) == State.active

  def test_limit_dropout_keeps_auto(self):
    self._non_pcm()
    self._engage(100, 100)
    self.sla.update(True, False, 50 * KPH, 0., 100 * KPH, 0., 100 * KPH, True, 0., self.events_sp)
    assert self.sla.state == State.active
    assert self.sla.output_v_target == 100 * KPH

  def test_disengagement_disables(self):
    self._non_pcm()
    self._engage(100, 100)
    assert self._update(100, 100, long_enabled=False) == State.disabled
    assert self.sla.output_v_target == V_CRUISE_UNSET

  # --- PCM (openpilot long with the car's cruise) ---

  def test_pcm_required_max_set_speed_is_not_manual(self):
    self._engage(self.pcm_max_kph, 80)
    self._press(ButtonType.accelCruise)
    assert self._update(self.pcm_max_kph, 80) in (State.active, State.adapting)

  def test_pcm_driver_button_away_from_max_overrides(self):
    self._engage(self.pcm_max_kph, 80)
    self._press(ButtonType.decelCruise)
    assert self._update(self.pcm_max_kph - 10, 80) == State.inactive
    self._press(ButtonType.accelCruise)
    assert self._update(self.pcm_max_kph, 80) in (State.active, State.adapting)

  # --- suspicious drops ---

  def test_suspicious_drop_threshold(self):
    assert not is_suspicious_drop(100 * KPH, 55 * KPH)
    assert is_suspicious_drop(100 * KPH, 54.9 * KPH)
    assert not is_suspicious_drop(100 * KPH, 120 * KPH)
    assert not is_suspicious_drop(0., 50 * KPH)

  def test_suspicious_drop_holds_previous_target_until_confirmed(self):
    self._non_pcm()
    self._engage(100, 100)

    assert self._update(100, 50) == State.preActive
    assert self.sla.suspicious_drop_pending
    assert self.sla.output_v_target == 100 * KPH
    assert EventNameSP.speedLimitPreActive in self.events_sp.events

    # No timeout: the prompt and the held target stay.
    for _ in range(int(30. / DT_MDL)):
      assert self._update(100, 50) == State.preActive
    assert self.sla.output_v_target == 100 * KPH

    # Confirming (the set speed reaching the new target) accepts it.
    assert self._update(50, 50) == State.active
    assert not self.sla.suspicious_drop_pending
    assert self.sla.output_v_target == 50 * KPH

  def test_suspicious_drop_confirmed_by_button(self):
    self._non_pcm()
    self._engage(100, 100)
    assert self._update(100, 50) == State.preActive
    self._update(100, 50)
    self._press(ButtonType.decelCruise)
    assert self._update(100, 50) == State.active

  def test_suspicious_drop_cancelled_when_limit_recovers(self):
    self._non_pcm()
    self._engage(100, 100)
    assert self._update(100, 50) == State.preActive
    assert self._update(100, 100) == State.active
    assert self.sla.output_v_target == 100 * KPH

  def test_suspicious_drop_settling_on_plausible_limit_is_accepted(self):
    self._non_pcm()
    self._engage(100, 100)
    assert self._update(100, 50) == State.preActive
    assert self._update(100, 30) == State.preActive
    assert self._update(100, 60) == State.active
    assert self.sla.output_v_target == 60 * KPH

  def test_suspicious_drop_driver_moving_away_overrides(self):
    self._non_pcm()
    self._engage(100, 100)
    assert self._update(100, 50) == State.preActive
    self._press(ButtonType.accelCruise)
    assert self._update(110, 50) == State.inactive
    assert self.sla.output_v_target == V_CRUISE_UNSET

  def test_suspicious_drop_pcm_keeps_previous_target(self):
    self._engage(self.pcm_max_kph, 100, frames=1)
    self._update(self.pcm_max_kph, 100, v_ego_kph=100)
    assert self._update(self.pcm_max_kph, 50, v_ego_kph=100) == State.preActive
    # The cluster is at the PCM max, so dropping the target would accelerate.
    assert self.sla.output_v_target == 100 * KPH

  def test_lookahead_drop_prompts_once(self):
    self._non_pcm()
    self._engage(100, 100)
    assert self._update(100, 50, distance=300.) == State.preActive
    assert self._update(50, 50, distance=100.) == State.active
    assert self._update(50, 50) == State.active

  def test_upcoming_large_drop_prompts(self):
    self._non_pcm()
    self._engage(80, 80)
    assert self._update(80, 10, distance=150.) == State.preActive
    assert self.sla.suspicious_drop_pending
    assert self.sla.output_v_target == 80 * KPH

  def test_large_drop_with_simultaneous_button_press_still_prompts(self):
    self._non_pcm()
    self._engage(100, 100)
    self._press(ButtonType.accelCruise)
    assert self._update(110, 50) == State.preActive
    assert self.sla.suspicious_drop_pending
    assert EventNameSP.speedLimitPreActive in self.events_sp.events

    # The prompt stays until the driver decides; it is not lost to the press.
    assert self._update(110, 50) == State.preActive
    assert self._update(50, 50) == State.active

  def test_ordinary_drop_does_not_prompt(self):
    self._non_pcm()
    self._engage(100, 100)
    assert self._update(100, 55) == State.active
    assert self.sla.output_v_target == 55 * KPH


class TestButtonStateTrackerAutoIntegration(OpenpilotTestCase):
  def setup_method(self):
    self.tracker = ButtonStateTracker()
    self.params = Params()
    self.params.put("IsReleaseSpBranch", True, block=True)
    self.params.put("SpeedLimitMode", int(Mode.auto), block=True)
    self.params.put_bool("IsMetric", True, block=True)

    CarInterface = interfaces[DEFAULT_CAR]
    CP = CarInterface.get_non_essential_params(DEFAULT_CAR)
    CP.openpilotLongitudinalControl = True
    CP.pcmCruise = False
    CP_SP = CarInterface.get_non_essential_params_sp(CP, DEFAULT_CAR)
    self.sla = SpeedLimitAuto(CP, CP_SP)
    self.sla.long_enabled = True

  def _cs(self, events=None) -> car.CarState:
    CS = car.CarState()
    CS.buttonEvents = events or []
    return CS

  def test_short_tap_between_polls_counts_as_driver_press(self):
    for cs in (self._cs([ButtonEvent(type=ButtonType.accelCruise, pressed=True)]),
               self._cs([ButtonEvent(type=ButtonType.accelCruise, pressed=False)])):
      self.tracker.update(cs)
    # plannerd missed the sampled pressed state and only sees the release toggle.
    self.sla.update_buttons(self.tracker.release_toggle, self.tracker.pressed)
    assert self.sla.driver_button_recent

  def test_no_press_no_driver_button(self):
    self.sla.update_buttons(self.tracker.release_toggle, self.tracker.pressed)
    self.sla.update_buttons(self.tracker.release_toggle, self.tracker.pressed)
    assert not self.sla.driver_button_recent

  def test_press_started_before_prompt_cannot_confirm(self):
    self.sla.state = State.inactive
    self.sla._speed_limit = 80 * KPH
    bit = 1 << ButtonType.accelCruise
    self.sla.update_buttons(0, bit)
    assert self.sla._start_prompt()
    self.sla.state = State.preActive
    self.sla.update_buttons(bit, 0)
    assert not self.sla._get_button_release(req_plus=True, req_minus=False)

  def test_params_update_period_reads_mode(self):
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)
    self.sla.frame = int(PARAMS_UPDATE_PERIOD / DT_MDL)
    self.sla.update_params()
    assert not self.sla.enabled
