"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.

Speed Limit Auto: a sticky variant of Speed Limit Assist.

SLC always follows the speed limit:
- Every engagement starts in Auto, at the SLC target.
- +/- while engaged sets the driver's own speed (override) until the next
  speed-limit change, or until the driver selects the SLC target again.

Large speed-limit drops (> CONFIRM_SPEED_DROP_PERCENTAGE) are often bad map data.
They hold the previous target and keep a prompt up until the driver confirms.
"""
import time

from openpilot.cereal import custom
from opendbc.car.structs import car
from openpilot.common.params import Params
from openpilot.common.constants import CV
from openpilot.common.realtime import DT_MDL
from openpilot.selfdrive.controls.lib.drive_helpers import CONTROL_N
from openpilot.selfdrive.modeld.constants import ModelConstants
from openpilot.sunnypilot import PARAMS_UPDATE_PERIOD
from openpilot.sunnypilot.selfdrive.car.intelligent_cruise_button_management.helpers import get_minimum_set_speed
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import (
  PCM_LONG_REQUIRED_MAX_SET_SPEED,
  CONFIRM_SPEED_THRESHOLD,
  CONFIRM_SPEED_DROP_PERCENTAGE,
)
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.helpers import compare_cluster_target, set_speed_limit_assist_availability

ButtonType = car.CarState.ButtonEvent.Type
EventNameSP = custom.OnroadEventSP.EventName
SpeedLimitAssistState = custom.LongitudinalPlanSP.SpeedLimit.AssistState

ACTIVE_STATES = (SpeedLimitAssistState.active, SpeedLimitAssistState.adapting)
ENABLED_STATES = (SpeedLimitAssistState.preActive, SpeedLimitAssistState.pending, *ACTIVE_STATES)

DISABLED_GUARD_PERIOD = 0.5  # secs.

LIMIT_SPEED_OFFSET_TH = -1.  # m/s Maximum offset between speed limit and current speed for adapting state.
V_CRUISE_MIN = 8.  # km/h
V_CRUISE_MAX = 145.  # km/h
V_CRUISE_UNSET = 255.

CRUISE_BUTTONS_PLUS = (ButtonType.accelCruise, ButtonType.resumeCruise)
CRUISE_BUTTONS_MINUS = (ButtonType.decelCruise, ButtonType.setCruise)
CRUISE_BUTTONS = (*CRUISE_BUTTONS_PLUS, *CRUISE_BUTTONS_MINUS)
CRUISE_BUTTON_CONFIRM_HOLD = 0.5  # secs.
# secs. A set-speed change counts as manual only this soon after a driver +/- press.
DRIVER_BUTTON_WINDOW = 1.0


def is_suspicious_drop(previous_limit: float, current_limit: float) -> bool:
  if previous_limit <= 0. or current_limit <= 0. or current_limit >= previous_limit:
    return False
  # The ratio is unit-independent. Round away float noise so an exact 45% drop
  # is allowed; only larger drops need driver confirmation.
  drop_percentage = round((previous_limit - current_limit) / previous_limit * 100, 6)
  return drop_percentage > CONFIRM_SPEED_DROP_PERCENTAGE


class SpeedLimitAuto:
  _speed_limit_final_last: float
  _distance: float
  v_ego: float
  a_ego: float
  v_offset: float

  def __init__(self, CP: car.CarParams, CP_SP: custom.CarParamsSP):
    self.params = Params()
    self.CP = CP
    self.CP_SP = CP_SP
    self.frame = -1
    self.long_engaged_timer = 0
    self.is_metric = self.params.get_bool("IsMetric")
    set_speed_limit_assist_availability(self.CP, self.CP_SP, self.params)
    self.enabled = self.params.get("SpeedLimitMode", return_default=True) == Mode.auto
    self.long_enabled = False
    self.long_engaged_prev = False
    self.long_override = False
    self.manual_override_guard_timer = 0
    self.is_enabled = False
    self.is_active = False
    self.output_v_target = V_CRUISE_UNSET
    self.output_a_target = 0.
    self.v_ego = 0.
    self.a_ego = 0.
    self.v_offset = 0.
    self.target_set_speed_conv = 0
    self.v_cruise_cluster = 0.
    self.v_cruise_cluster_prev = 0.
    self.v_cruise_cluster_conv = 0
    self.prev_v_cruise_cluster_conv = 0
    self._has_speed_limit = False
    self._speed_limit = 0.
    self._speed_limit_final_last = 0.
    self._speed_limit_final_last_prev = 0.
    self.speed_limit_prev = 0.
    self.speed_limit_final_last_conv = 0
    self._distance = 0.
    self.state = SpeedLimitAssistState.disabled
    self.pcm_op_long = CP.openpilotLongitudinalControl and CP.pcmCruise

    # Suspicious drop: the prompt and the previous limit and target held meanwhile.
    self.suspicious_drop_pending = False
    self.held_limit = 0.
    self.held_target = 0.
    self.prompt_limit_conv = None
    self.prompt_started_at = 0.
    self.prompt_started_frame = -1
    self.pre_prompt_button_release_until = 0.

    self._plus_hold = 0.
    self._minus_hold = 0.
    self._release_toggle_prev = 0
    self._buttons_pressed_prev = 0
    self._button_press_times = {}
    self._button_pressed_engaged = {}
    self._driver_button_time = 0.

    self.acceleration_solutions = {
      SpeedLimitAssistState.disabled: self.get_current_acceleration_as_target,
      SpeedLimitAssistState.inactive: self.get_current_acceleration_as_target,
      SpeedLimitAssistState.preActive: self.get_current_acceleration_as_target,
      SpeedLimitAssistState.pending: self.get_current_acceleration_as_target,
      SpeedLimitAssistState.adapting: self.get_adapting_state_target_acceleration,
      SpeedLimitAssistState.active: self.get_active_state_target_acceleration,
    }

  @property
  def engaged(self) -> bool:
    return self.long_enabled or self.long_override

  @property
  def speed_limit_changed(self) -> bool:
    # Ignore temporary source/map-data gaps and sub-unit fluctuations. A
    # returning limit is a change only if it differs by at least one display
    # unit from the last valid selected limit.
    if self._speed_limit <= 0.:
      return False
    speed_conv = CV.MS_TO_KPH if self.is_metric else CV.MS_TO_MPH
    return abs(self._speed_limit - self.speed_limit_prev) * speed_conv >= 1.0

  @property
  def v_cruise_cluster_changed(self) -> bool:
    return bool(self.v_cruise_cluster_conv != self.prev_v_cruise_cluster_conv)

  @property
  def driver_button_recent(self) -> bool:
    return time.monotonic() - self._driver_button_time <= DRIVER_BUTTON_WINDOW

  @property
  def manual_cruise_override(self) -> bool:
    # Only a real +/- press while engaged is a manual choice. Set-speed changes
    # written by SLC, the car or ICBM without a driver press never are.
    if not self.driver_button_recent or self.manual_override_guard_timer > 0:
      return False

    if self.pcm_op_long:
      return (self.v_cruise_cluster_changed and self.v_cruise_cluster_conv != self.target_set_speed_conv and
              not self.set_speed_moved_toward_target)

    # SLC writes the set speed to 0.1 km/h precision, so allow only that rounding difference.
    return self.set_speed_changed and not self.set_speed_at_target

  @property
  def set_speed_at_target(self) -> bool:
    # Match the set speed cruise_ext writes for the target: clipped, at 0.1 km/h precision.
    v_cruise_min = V_CRUISE_MIN if self.CP_SP.pcmCruiseSpeed else get_minimum_set_speed(self.is_metric)
    target_kph = min(max(self._speed_limit_final_last * CV.MS_TO_KPH, v_cruise_min), V_CRUISE_MAX)
    return self._has_speed_limit and abs(self.v_cruise_cluster * CV.MS_TO_KPH - target_kph) <= 0.1

  @property
  def set_speed_changed(self) -> bool:
    return abs(self.v_cruise_cluster - self.v_cruise_cluster_prev) * CV.MS_TO_KPH > 0.05

  @property
  def target_set_speed_confirmed(self) -> bool:
    return bool(self.v_cruise_cluster_conv == self.target_set_speed_conv)

  @property
  def set_speed_moved_toward_target(self) -> bool:
    previous_error = abs(self.prev_v_cruise_cluster_conv - self.target_set_speed_conv)
    current_error = abs(self.v_cruise_cluster_conv - self.target_set_speed_conv)
    return current_error < previous_error

  @property
  def requires_suspicious_drop_confirmation(self) -> bool:
    return is_suspicious_drop(self.speed_limit_prev, self._speed_limit)

  def get_v_target_from_control(self) -> float:
    if self.suspicious_drop_pending and self.held_target > 0.:
      return self.held_target
    if self._has_speed_limit and self.is_active:
      return self._speed_limit_final_last

    # Fallback
    return V_CRUISE_UNSET

  # TODO-SP: SLA's own output_a_target for planner
  def get_a_target_from_control(self) -> float:
    return self.a_ego

  def update_params(self) -> None:
    if self.frame % int(PARAMS_UPDATE_PERIOD / DT_MDL) == 0:
      self.is_metric = self.params.get_bool("IsMetric")
      set_speed_limit_assist_availability(self.CP, self.CP_SP, self.params)
      self.enabled = self.params.get("SpeedLimitMode", return_default=True) == Mode.auto

  def update_buttons(self, release_toggle: int, buttons_pressed: int = 0) -> None:
    now = time.monotonic()
    engaged = self.engaged
    newly_pressed = buttons_pressed & ~self._buttons_pressed_prev
    self._buttons_pressed_prev = buttons_pressed

    released = self._release_toggle_prev ^ release_toggle
    self._release_toggle_prev = release_toggle

    for button in CRUISE_BUTTONS:
      bit = 1 << button
      if newly_pressed & bit:
        self._button_press_times[button] = now
        self._button_pressed_engaged[button] = engaged
        if engaged:
          self._driver_button_time = now
      elif released & bit and button not in self._button_press_times and engaged:
        # A short tap can miss the sampled pressed state; only its release is seen.
        self._driver_button_time = now

    if not released:
      return

    for buttons, hold_attr in ((CRUISE_BUTTONS_PLUS, "_plus_hold"), (CRUISE_BUTTONS_MINUS, "_minus_hold")):
      released_buttons = [button for button in buttons if released & (1 << button)]
      if not released_buttons:
        continue

      press_times = [self._button_press_times.pop(button, None) for button in released_buttons]
      for button in released_buttons:
        self._button_pressed_engaged.pop(button, None)
      press_times = [press_time for press_time in press_times if press_time is not None]
      press_started_after_prompt = press_times and max(press_times) >= self.prompt_started_at
      if press_times and not press_started_after_prompt and self.state == SpeedLimitAssistState.preActive:
        self.pre_prompt_button_release_until = max(self.pre_prompt_button_release_until, now + CRUISE_BUTTON_CONFIRM_HOLD)

      # Accept a missed short tap's release only after the prompt was visible for one planner update.
      missed_short_tap_during_prompt = (not press_times and self.state == SpeedLimitAssistState.preActive and
                                        self.frame > self.prompt_started_frame)
      if press_started_after_prompt or missed_short_tap_during_prompt:
        setattr(self, hold_attr, max(getattr(self, hold_attr), now + CRUISE_BUTTON_CONFIRM_HOLD))

  def _get_button_release(self, req_plus: bool, req_minus: bool) -> bool:
    now = time.monotonic()
    if req_plus and now <= self._plus_hold:
      self._plus_hold = 0.
      return True
    elif req_minus and now <= self._minus_hold:
      self._minus_hold = 0.
      return True

    # expired
    if now > self._plus_hold:
      self._plus_hold = 0.
    if now > self._minus_hold:
      self._minus_hold = 0.
    return False

  def update_calculations(self, v_cruise_cluster: float) -> None:
    speed_conv = CV.MS_TO_KPH if self.is_metric else CV.MS_TO_MPH
    self.v_cruise_cluster = v_cruise_cluster

    # Update current velocity offset (error)
    self.v_offset = self._speed_limit_final_last - self.v_ego

    self.speed_limit_final_last_conv = round(self._speed_limit_final_last * speed_conv)
    self.v_cruise_cluster_conv = round(self.v_cruise_cluster * speed_conv)

    cst_low, cst_high = PCM_LONG_REQUIRED_MAX_SET_SPEED[self.is_metric]
    pcm_long_required_max = cst_low if self._has_speed_limit and self.speed_limit_final_last_conv < CONFIRM_SPEED_THRESHOLD[self.is_metric] else \
                            cst_high
    pcm_long_required_max_set_speed_conv = round(pcm_long_required_max * speed_conv)

    self.target_set_speed_conv = pcm_long_required_max_set_speed_conv if self.pcm_op_long else self.speed_limit_final_last_conv

  def get_current_acceleration_as_target(self) -> float:
    return self.a_ego

  def get_adapting_state_target_acceleration(self) -> float:
    if self._distance > 0:
      return (self._speed_limit_final_last ** 2 - self.v_ego ** 2) / (2. * self._distance)

    return self.v_offset / float(ModelConstants.T_IDXS[CONTROL_N])

  def get_active_state_target_acceleration(self) -> float:
    return self.v_offset / float(ModelConstants.T_IDXS[CONTROL_N])

  def _update_confirmed_state(self):
    if self._has_speed_limit:
      if self.pcm_op_long and self.v_offset < LIMIT_SPEED_OFFSET_TH:
        self.state = SpeedLimitAssistState.adapting
      else:
        self.state = SpeedLimitAssistState.active
    else:
      self.state = SpeedLimitAssistState.pending
    self.prompt_limit_conv = None

  def _start_prompt(self) -> bool:
    speed_conv = CV.MS_TO_KPH if self.is_metric else CV.MS_TO_MPH
    limit_conv = round(self._speed_limit * speed_conv)
    if limit_conv <= 0 or limit_conv == self.prompt_limit_conv:
      return False

    # Holds released before the prompt appeared cannot confirm this limit.
    self._plus_hold = self._minus_hold = 0.
    self.prompt_limit_conv = limit_conv
    self.prompt_started_at = time.monotonic()
    self.prompt_started_frame = self.frame
    return True

  def _start_suspicious_drop_prompt(self, hold_target: bool = True) -> None:
    self.held_limit = self.speed_limit_prev
    self.held_target = self._speed_limit_final_last_prev if hold_target else 0.
    self.suspicious_drop_pending = True
    self.state = SpeedLimitAssistState.preActive
    self._start_prompt()

  def _prompt_confirmed(self) -> bool:
    if (not self.pcm_op_long and self.set_speed_changed and self.set_speed_at_target and
        time.monotonic() > self.pre_prompt_button_release_until):
      return True

    if self.pcm_op_long and self._has_speed_limit and self.v_cruise_cluster_changed and self.target_set_speed_confirmed:
      return True

    req_plus, req_minus = compare_cluster_target(self.v_cruise_cluster, self._speed_limit_final_last, self.is_metric)
    if self.target_set_speed_confirmed or self.v_cruise_cluster_conv == self.speed_limit_final_last_conv:
      req_plus = req_minus = True
    return self._get_button_release(req_plus, req_minus)

  def _update_suspicious_drop_prompt(self) -> None:
    # No timeout: the previous target holds until the driver decides.
    if self.speed_limit_changed:
      if is_suspicious_drop(self.held_limit, self._speed_limit):
        self._start_prompt()
      else:
        # The limit recovered or settled on a plausible value.
        self._update_confirmed_state()
    elif self._prompt_confirmed():
      self._update_confirmed_state()
    elif self.set_speed_changed and time.monotonic() <= self.pre_prompt_button_release_until:
      self.state = SpeedLimitAssistState.inactive
    elif self.set_speed_changed and not self.set_speed_at_target and not self.set_speed_moved_toward_target:
      self.state = SpeedLimitAssistState.inactive

  def _update_engaged_state(self) -> None:
    if self.state in ACTIVE_STATES or self.state == SpeedLimitAssistState.pending:
      # Check the drop first: speed_limit_prev advances every update, so a drop
      # arriving together with a +/- press would otherwise never prompt.
      if (self.speed_limit_changed and self.requires_suspicious_drop_confirmation and
          self.state in ACTIVE_STATES):
        self._start_suspicious_drop_prompt()
      # A button press can overlap a newly detected limit. Consume the limit
      # change first so a recent manual set-speed adjustment cannot leave Auto
      # inactive until the next sign/map update.
      elif self.manual_cruise_override and not self.speed_limit_changed:
        self.state = SpeedLimitAssistState.inactive
      elif self.pcm_op_long and self.state == SpeedLimitAssistState.pending:
        if self.target_set_speed_confirmed or self._has_speed_limit:
          self._update_confirmed_state()
      elif self.pcm_op_long and self.state == SpeedLimitAssistState.active and not self.speed_limit_changed:
        if self._has_speed_limit and self.v_offset < LIMIT_SPEED_OFFSET_TH:
          self.state = SpeedLimitAssistState.adapting
      elif self.pcm_op_long and self.state == SpeedLimitAssistState.adapting and not self.speed_limit_changed:
        if self.v_offset >= LIMIT_SPEED_OFFSET_TH:
          self.state = SpeedLimitAssistState.active
      else:
        self._update_confirmed_state()

    elif self.state == SpeedLimitAssistState.preActive:
      if self.suspicious_drop_pending:
        self._update_suspicious_drop_prompt()
      else:
        self.state = SpeedLimitAssistState.inactive

    elif self.state == SpeedLimitAssistState.inactive:
      # Driver override: lasts until the next speed-limit change, or until the
      # driver selects the SLC target again.
      if self.speed_limit_changed:
        if self.requires_suspicious_drop_confirmation:
          # Keep the driver's own speed while the suspicious limit is confirmed.
          self._start_suspicious_drop_prompt(hold_target=False)
        else:
          self._update_confirmed_state()
      elif self.pcm_op_long:
        if self.set_speed_changed and self.target_set_speed_confirmed:
          self._update_confirmed_state()
      elif self.set_speed_changed and self.set_speed_at_target:
        self._update_confirmed_state()

    elif self.state == SpeedLimitAssistState.disabled:
      # wait for the initial set speed to settle
      settle_changed = self.v_cruise_cluster_changed if self.pcm_op_long else self.set_speed_changed
      if not self.long_engaged_prev or settle_changed:
        self.long_engaged_timer = int(DISABLED_GUARD_PERIOD / DT_MDL)
      elif self.long_engaged_timer <= 0:
        self._update_confirmed_state()

  def update(self, long_enabled: bool, long_override: bool, v_ego: float, a_ego: float, v_cruise_cluster: float, speed_limit: float,
             speed_limit_final_last: float, has_speed_limit: bool, distance: float, events_sp: EventsSP) -> None:
    self.long_enabled = long_enabled
    self.long_override = long_override
    self.v_ego = v_ego
    self.a_ego = a_ego

    self._has_speed_limit = has_speed_limit
    self._speed_limit = speed_limit
    self._speed_limit_final_last = speed_limit_final_last
    self._distance = distance

    self.update_params()
    self.update_calculations(v_cruise_cluster)

    self.long_engaged_timer = max(0, self.long_engaged_timer - 1)
    self.manual_override_guard_timer = max(0, self.manual_override_guard_timer - 1)

    engaging = self.engaged and not self.long_engaged_prev

    if not self.engaged or not self.enabled:
      self.state = SpeedLimitAssistState.disabled

    elif engaging:
      self.manual_override_guard_timer = int(DISABLED_GUARD_PERIOD / DT_MDL)
      self.prompt_limit_conv = None

      # Every engagement starts in Auto, whichever button engaged.
      if self.long_enabled and not self.long_override and self._speed_limit > 0. and self._distance <= 0.:
        # Accept a valid current zone right away, without a button confirmation.
        # A retained last limit or an upcoming limit waits for the set speed to settle.
        self._plus_hold = self._minus_hold = 0.
        self._update_confirmed_state()
      else:
        self.state = SpeedLimitAssistState.disabled
        self._update_engaged_state()

    else:
      self._update_engaged_state()

    if self.state == SpeedLimitAssistState.preActive:
      events_sp.add(EventNameSP.speedLimitPreActive)
    else:
      self.suspicious_drop_pending = False

    self.is_enabled = self.state in ENABLED_STATES
    self.is_active = self.state in ACTIVE_STATES

    # Update change tracking variables
    if self._speed_limit > 0.:
      self.speed_limit_prev = self._speed_limit
    if self._speed_limit_final_last > 0.:
      self._speed_limit_final_last_prev = self._speed_limit_final_last
    self.v_cruise_cluster_prev = self.v_cruise_cluster
    self.long_engaged_prev = self.engaged
    self.prev_v_cruise_cluster_conv = self.v_cruise_cluster_conv

    self.output_v_target = self.get_v_target_from_control()
    self.output_a_target = self.get_a_target_from_control()

    self.frame += 1
