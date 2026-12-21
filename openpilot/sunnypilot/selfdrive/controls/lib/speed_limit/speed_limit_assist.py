"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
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
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import PCM_LONG_REQUIRED_MAX_SET_SPEED, CONFIRM_SPEED_THRESHOLD
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.helpers import compare_cluster_target, set_speed_limit_assist_availability

ButtonType = car.CarState.ButtonEvent.Type
EventNameSP = custom.OnroadEventSP.EventName
SpeedLimitAssistState = custom.LongitudinalPlanSP.SpeedLimit.AssistState
SpeedLimitSource = custom.LongitudinalPlanSP.SpeedLimit.Source

ACTIVE_STATES = (SpeedLimitAssistState.active, SpeedLimitAssistState.adapting)
ENABLED_STATES = (SpeedLimitAssistState.preActive, SpeedLimitAssistState.pending, *ACTIVE_STATES)

DISABLED_GUARD_PERIOD = 0.5  # secs.
# secs. Time to wait after activation before considering temp deactivation signal.
PRE_ACTIVE_GUARD_PERIOD = {
  True: 15,
  False: 5,
}
SPEED_LIMIT_CHANGED_HOLD_PERIOD = 1  # secs. Time to wait after speed limit change before switching to preActive.

LIMIT_MIN_ACC = -1.5  # m/s^2 Maximum deceleration allowed for limit controllers to provide.
LIMIT_MAX_ACC = 1.0   # m/s^2 Maximum acceleration allowed for limit controllers to provide while active.
LIMIT_MIN_SPEED = 8.33  # m/s, Minimum speed limit to provide as solution on limit controllers.
LIMIT_SPEED_OFFSET_TH = -1.  # m/s Maximum offset between speed limit and current speed for adapting state.
V_CRUISE_UNSET = 255.

CRUISE_BUTTONS_PLUS = (ButtonType.accelCruise, ButtonType.resumeCruise)
CRUISE_BUTTONS_MINUS = (ButtonType.decelCruise, ButtonType.setCruise)
CRUISE_BUTTON_CONFIRM_HOLD = 0.5  # secs.


class SpeedLimitAssist:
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
    self._accepted: float | None = None
    self._candidate: tuple[float, float] | None = None
    self._zone = 0.
    self._since = 0
    self._prompt_cap: float | None = None
    self._manual_cap: float | None = None
    self._seen = self._barrier = 0
    self._settling = None
    self._release: float | None = None
    self.long_engaged_timer = 0
    self.pre_active_timer = 0
    self.is_metric = self.params.get_bool("IsMetric")
    set_speed_limit_assist_availability(self.CP, self.CP_SP, self.params)
    self.enabled = self.params.get("SpeedLimitMode", return_default=True) == Mode.assist
    self.long_enabled = False
    self.long_enabled_prev = False
    self.reported_state = SpeedLimitAssistState.disabled
    self.is_enabled = False
    self.is_active = False
    self.output_v_target = V_CRUISE_UNSET
    self.output_a_target = 0.
    self.v_ego = 0.
    self.a_ego = 0.
    self.v_offset = 0.
    self.target_set_speed_conv = 0
    self.prev_target_set_speed_conv = 0
    self.v_cruise_cluster = 0.
    self.v_cruise_cluster_prev = 0.
    self.v_cruise_cluster_conv = 0
    self.prev_v_cruise_cluster_conv = 0
    self._has_speed_limit = False
    self._speed_limit = 0.
    self._speed_limit_final_last = 0.
    self.speed_limit_prev = 0.
    self.speed_limit_final_last_conv = 0
    self.prev_speed_limit_final_last_conv = 0
    self._distance = 0.
    self.state = SpeedLimitAssistState.disabled
    self._state_prev = SpeedLimitAssistState.disabled
    self.pcm_op_long = CP.openpilotLongitudinalControl and CP.pcmCruise
    self._ford = self.pcm_op_long and getattr(CP, 'brand', '') == 'ford'

    self._plus_hold = 0.
    self._minus_hold = 0.
    self._release_toggle_prev = 0
    self._plus_released = False

    # TODO-SP: SLA's own output_a_target for planner
    # Solution functions mapped to respective states
    self.acceleration_solutions = {
      SpeedLimitAssistState.disabled: self.get_current_acceleration_as_target,
      SpeedLimitAssistState.inactive: self.get_current_acceleration_as_target,
      SpeedLimitAssistState.preActive: self.get_current_acceleration_as_target,
      SpeedLimitAssistState.pending: self.get_current_acceleration_as_target,
      SpeedLimitAssistState.adapting: self.get_adapting_state_target_acceleration,
      SpeedLimitAssistState.active: self.get_active_state_target_acceleration,
    }

  @property
  def speed_limit_changed(self) -> bool:
    return self._has_speed_limit and bool(self._speed_limit != self.speed_limit_prev)

  @property
  def v_cruise_cluster_changed(self) -> bool:
    return bool(self.v_cruise_cluster_conv != self.prev_v_cruise_cluster_conv)

  @property
  def target_set_speed_confirmed(self) -> bool:
    return bool(self.v_cruise_cluster_conv == self.target_set_speed_conv)

  @property
  def v_cruise_cluster_below_confirm_speed_threshold(self) -> bool:
    return bool(self.v_cruise_cluster_conv < CONFIRM_SPEED_THRESHOLD[self.is_metric])

  def update_active_event(self, events_sp: EventsSP) -> None:
    if self.v_cruise_cluster_below_confirm_speed_threshold:
      events_sp.add(EventNameSP.speedLimitChanged)
    else:
      events_sp.add(EventNameSP.speedLimitActive)

  def confirmed_limit(self, target: float, current: bool, raised: bool = False) -> float:
    # Held data may maintain or lower the ceiling, never confirm a rise.
    if self._accepted is None or target <= self._accepted or (current and self._speed_limit == self._zone):
      self._accepted = target
      self._candidate = None
    elif not current or self._speed_limit < self._zone:
      self._candidate = None
    elif (self._speed_limit, target) != self._candidate:
      self._candidate = (self._speed_limit, target)
      self._since = self.frame
    elif raised or (self.frame - self._since) * DT_MDL >= 1.0:
      self._accepted = target
      self._candidate = None
    if current and target == self._accepted:
      self._zone = self._speed_limit
    return self._accepted

  def limit_release(self, selected: float, cruise: float) -> float:
    if self.state == SpeedLimitAssistState.disabled:
      self._release = None
      return selected
    # Smooth the selected speed, not the unset sentinel. Only arm when SLA binds.
    if self._release is not None and selected > self._release + DT_MDL * 1.0:
      self._release += DT_MDL * 1.0  # 1 m/s²
      self.output_v_target = self._release
      if not self.is_enabled:
        self.reported_state = SpeedLimitAssistState.pending
        self.is_enabled = True
      return self._release
    self._release = selected if selected == self.output_v_target < min(cruise, self.v_cruise_cluster) else None
    return selected

  def get_v_target_from_control(self) -> float:
    if self._has_speed_limit:
      if self._manual_cap is not None:
        return min(self._manual_cap, self.v_cruise_cluster)
      if self.pcm_op_long and self._prompt_cap is not None:
        return min(self._prompt_cap, self.v_cruise_cluster)
      if self.pcm_op_long and self.is_enabled:
        return min(self._speed_limit_final_last, self.v_cruise_cluster)
      if not self.pcm_op_long and self.is_active:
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
      self.enabled = self.params.get("SpeedLimitMode", return_default=True) == Mode.assist

  def update_buttons(self, release_toggle: int) -> None:
    released = self._release_toggle_prev ^ release_toggle
    self._release_toggle_prev = release_toggle
    if not released:
      return
    now = time.monotonic()
    if any((released >> b) & 1 for b in CRUISE_BUTTONS_PLUS):
      self._plus_released = True
      self._plus_hold = max(self._plus_hold, now + CRUISE_BUTTON_CONFIRM_HOLD)
    if any((released >> b) & 1 for b in CRUISE_BUTTONS_MINUS):
      self._minus_hold = max(self._minus_hold, now + CRUISE_BUTTON_CONFIRM_HOLD)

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

  @property
  def apply_confirm_speed_threshold(self) -> bool:
    # below CST: always require user confirmation
    if self.v_cruise_cluster_below_confirm_speed_threshold:
      return True

    # at/above CST:
    # - new speed limit >= CST: auto change
    # - new speed limit < CST: user confirmation required
    return bool(self.speed_limit_final_last_conv < CONFIRM_SPEED_THRESHOLD[self.is_metric])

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
      if self.v_offset < LIMIT_SPEED_OFFSET_TH:
        self.state = SpeedLimitAssistState.adapting
      else:
        self.state = SpeedLimitAssistState.active
    else:
      self.state = SpeedLimitAssistState.pending

  def _update_non_pcm_long_confirmed_state(self) -> bool:
    if self.target_set_speed_confirmed:
      return True

    if self.state != SpeedLimitAssistState.preActive:
      return False

    req_plus, req_minus = compare_cluster_target(self.v_cruise_cluster, self._speed_limit_final_last, self.is_metric)

    return self._get_button_release(req_plus, req_minus)

  def update_state_machine_pcm_op_long(self):
    self.long_engaged_timer = max(0, self.long_engaged_timer - 1)
    self.pre_active_timer = max(0, self.pre_active_timer - 1)

    # ACTIVE, ADAPTING, PENDING, PRE_ACTIVE, INACTIVE
    if self.state != SpeedLimitAssistState.disabled:
      if not self.long_enabled or not self.enabled:
        self.state = SpeedLimitAssistState.disabled

      else:
        # ACTIVE
        if self.state == SpeedLimitAssistState.active:
          if self.v_cruise_cluster_changed:
            self.state = SpeedLimitAssistState.inactive
          elif self.speed_limit_changed and self.apply_confirm_speed_threshold:
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)
          elif self._has_speed_limit and self.v_offset < LIMIT_SPEED_OFFSET_TH:
            self.state = SpeedLimitAssistState.adapting

        # ADAPTING
        elif self.state == SpeedLimitAssistState.adapting:
          if self.v_cruise_cluster_changed:
            self.state = SpeedLimitAssistState.inactive
          elif self.speed_limit_changed and self.apply_confirm_speed_threshold:
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)
          elif self.v_offset >= LIMIT_SPEED_OFFSET_TH:
            self.state = SpeedLimitAssistState.active

        # PENDING
        elif self.state == SpeedLimitAssistState.pending:
          if self.target_set_speed_confirmed:
            self._update_confirmed_state()
          elif self.speed_limit_changed:
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)

        # PRE_ACTIVE
        elif self.state == SpeedLimitAssistState.preActive:
          if self.target_set_speed_confirmed:
            self._update_confirmed_state()
          elif self.pre_active_timer <= 0:
            # Timeout - session ended
            self.state = SpeedLimitAssistState.inactive

        # INACTIVE
        elif self.state == SpeedLimitAssistState.inactive:
          # A stable higher zone arrives after the raw change. Only reopen
          # confirmation; never treat an already matching dash as a request.
          if (self._prompt_cap is not None and self._speed_limit > 0 and not self.target_set_speed_confirmed and
              self.speed_limit_final_last_conv > self.prev_speed_limit_final_last_conv):
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)
          # A new lower zone warrants another prompt, not automatic confirmation.
          if (not self.v_cruise_cluster_changed and self.speed_limit_changed and self._speed_limit > 0 and
              self.speed_limit_final_last_conv < min(self.prev_speed_limit_final_last_conv, self.v_cruise_cluster_conv)):
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)

    # DISABLED
    elif self.state == SpeedLimitAssistState.disabled:
      if self.long_enabled and self.enabled:
        # start or reset preActive timer if initially enabled or manual set speed change detected
        if not self.long_enabled_prev or self.v_cruise_cluster_changed:
          self.long_engaged_timer = int(DISABLED_GUARD_PERIOD / DT_MDL)

        elif self.long_engaged_timer <= 0:
          if self.target_set_speed_confirmed:
            self._update_confirmed_state()
          elif self._has_speed_limit:
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)
          else:
            self.state = SpeedLimitAssistState.pending

    enabled = self.state in ENABLED_STATES
    active = self.state in ACTIVE_STATES

    return enabled, active

  def update_state_machine_non_pcm_long(self):
    self.long_engaged_timer = max(0, self.long_engaged_timer - 1)
    self.pre_active_timer = max(0, self.pre_active_timer - 1)

    # ACTIVE, ADAPTING, PENDING, PRE_ACTIVE, INACTIVE
    if self.state != SpeedLimitAssistState.disabled:
      if not self.long_enabled or not self.enabled:
        self.state = SpeedLimitAssistState.disabled

      else:
        # ACTIVE
        if self.state == SpeedLimitAssistState.active:
          if self.v_cruise_cluster_changed:
            self.state = SpeedLimitAssistState.inactive

          elif self.speed_limit_changed and self.apply_confirm_speed_threshold:
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)

        # PRE_ACTIVE
        elif self.state == SpeedLimitAssistState.preActive:
          if self._update_non_pcm_long_confirmed_state():
            self.state = SpeedLimitAssistState.active
          elif self.pre_active_timer <= 0:
            # Timeout - session ended
            self.state = SpeedLimitAssistState.inactive

        # INACTIVE
        elif self.state == SpeedLimitAssistState.inactive:
          if self.speed_limit_changed:
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)
          elif self._update_non_pcm_long_confirmed_state():
            self.state = SpeedLimitAssistState.active

    # DISABLED
    elif self.state == SpeedLimitAssistState.disabled:
      if self.long_enabled and self.enabled:
        # start or reset preActive timer if initially enabled or manual set speed change detected
        if not self.long_enabled_prev or self.v_cruise_cluster_changed:
          self.long_engaged_timer = int(DISABLED_GUARD_PERIOD / DT_MDL)

        elif self.long_engaged_timer <= 0:
          if self._update_non_pcm_long_confirmed_state():
            self.state = SpeedLimitAssistState.active
          elif self._has_speed_limit:
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)
          else:
            self.state = SpeedLimitAssistState.inactive

    enabled = self.state in ENABLED_STATES
    active = self.state in ACTIVE_STATES

    return enabled, active

  def update_events(self, events_sp: EventsSP) -> None:
    # A held ceiling or release ramp is not a new confirmation request.
    if (self.state == SpeedLimitAssistState.preActive and
        self._has_speed_limit and self._speed_limit > 0 and self._speed_limit_final_last > 0):
      if not self.pcm_op_long or 0 < self._speed_limit_final_last < self.v_cruise_cluster:
        events_sp.add(EventNameSP.speedLimitPreActive)

    if self.state == SpeedLimitAssistState.pending and self._state_prev != SpeedLimitAssistState.pending:
      events_sp.add(EventNameSP.speedLimitPending)

    if self.is_active:
      if self._state_prev not in ACTIVE_STATES:
        self.update_active_event(events_sp)

      # only notify if we acquire a valid speed limit
      # do not check has_speed_limit here
      elif self._speed_limit != self.speed_limit_prev:
        if self.speed_limit_prev <= 0:
          self.update_active_event(events_sp)
        elif self.speed_limit_prev > 0 and self._speed_limit > 0:
          self.update_active_event(events_sp)

  def _update_ford(self, buttons, now, cruise, continuous):
    # Engagement and pedal overrides require a new press. A lower sign requires a new step.
    zone, target = self._speed_limit, self._reader_cap
    if not (self.enabled and self.long_enabled and self._has_speed_limit and target > 0):
      self._manual_cap = self._accepted = self._candidate = self._settling = None
      self._zone = 0.
      self._barrier = now
      return
    if not continuous:
      self._manual_cap = None
      buttons = None
    if zone <= 0:
      # A valid last limit can sustain driver input, but cannot promote a pending higher sign.
      self._candidate = None
      zone, target = self._zone, self._accepted
    if not continuous or not self.long_enabled_prev or not self._zone:
      self._barrier = now
      self._settling = self._candidate = None
    if zone <= 0:
      return
    if zone < self._zone:
      self._seen = max(self._seen, now)
      self._settling = None

    # Settle the cluster speed across two frames, not the transient CAN event.
    step = buttons.fordSetStep if buttons is not None else 0
    pending = self._settling
    self._settling = None
    settled = up = False
    if pending and buttons is not None:
      stamp, sign, cap, speed, up = pending
      settled = (step in (0, stamp) and 0 <= now - stamp <= 200_000_000 and
                 (zone, target, cruise) == (sign, cap, speed))
    if (buttons is not None and step > self._seen and 0 <= now - step <= 200_000_000 and self._barrier < buttons.fordSetPress <= step
        and abs(buttons.fordSetSpeed - cruise) < 0.01 and 0 < cruise < 50):
      self._seen = step
      self._settling = (step, zone, target, cruise, buttons.fordSetUp)

    if zone > self._zone > 0 and target is not None:
      if self._candidate != (zone, target):
        self._candidate = (zone, target)
        self._since = self.frame
      if not (settled and up) and (self.frame - self._since) * DT_MDL < 1.0:
        if settled and cruise < (self._manual_cap or self._accepted):
          self._manual_cap = cruise
        return
    if zone != self._zone:
      self._manual_cap = None
    self._zone, self._accepted, self._candidate = zone, target, None
    if settled:
      self._manual_cap = cruise

  def update(self, long_enabled: bool, long_override: bool, v_ego: float, a_ego: float, v_cruise_cluster: float, speed_limit: float,
             speed_limit_final_last: float, has_speed_limit: bool, distance: float, events_sp: EventsSP, buttons=None, now=0) -> None:
    self.long_enabled = long_enabled
    self.v_ego = v_ego
    self.a_ego = a_ego

    self._has_speed_limit = has_speed_limit
    self._speed_limit = speed_limit
    self._reader_cap = speed_limit_final_last
    metric = self.is_metric
    self.update_params()
    old_manual = self._manual_cap
    old_zone = self._zone
    if self._ford:
      self._update_ford(buttons, now, v_cruise_cluster, metric == self.is_metric and not long_override)
      if self._accepted is not None:
        speed_limit_final_last = self._accepted
    elif self.pcm_op_long:
      if has_speed_limit:
        # Only a fresh bump during continuous engagement can confirm the same pending zone.
        raised = long_enabled and self.long_enabled_prev and (self._plus_released or 0 < self.v_cruise_cluster < v_cruise_cluster)
        speed_limit_final_last = self.confirmed_limit(speed_limit_final_last, speed_limit > 0, raised)
      else:
        self._accepted = self._candidate = None
        self._zone = 0.
    self._speed_limit_final_last = speed_limit_final_last
    self._plus_released = False
    self._distance = distance

    self.update_calculations(v_cruise_cluster)

    self._state_prev = self.state
    if self.pcm_op_long:
      self.is_enabled, self.is_active = self.update_state_machine_pcm_op_long()
      if self._ford and self.long_enabled and self.enabled and self._accepted is not None:
        if self._manual_cap is not None:
          self._release = None
          self.state = SpeedLimitAssistState.active
          self.is_active = self.is_enabled = True
        elif old_manual is not None:
          self.state = SpeedLimitAssistState.inactive
          self.is_active = self.is_enabled = False
          self._prompt_cap = self._accepted
        elif old_zone != self._zone or not self.is_enabled:
          self._prompt_cap = self._accepted

      # On non-Ford timeout, drop both the ceiling and its release ramp.
      if not self._ford and self._state_prev == SpeedLimitAssistState.preActive and self.state == SpeedLimitAssistState.inactive:
        self._prompt_cap = self._release = None

      if not self._has_speed_limit or self.state == SpeedLimitAssistState.disabled or self.is_active:
        self._prompt_cap = None
      elif self._prompt_cap is not None or self.state == SpeedLimitAssistState.preActive:
        # Follow the filtered zone, not the cluster. A dash change can bind
        # below this ceiling but must never erase it or confirm a timeout.
        self._prompt_cap = self._speed_limit_final_last

    else:
      self.is_enabled, self.is_active = self.update_state_machine_non_pcm_long()

    self.reported_state = self.state
    if self.state == SpeedLimitAssistState.inactive and self._prompt_cap is not None:
      # Pending ceiling, not a confirmed engagement. Never feed this back
      # into PCM pending, which accepts a matching set speed immediately.
      self.reported_state = SpeedLimitAssistState.pending
      self.is_enabled = True
    if self._ford:
      if self._manual_cap is not None:
        if old_manual != self._manual_cap:
          events_sp.add(EventNameSP.speedLimitPreActive)
      elif (self.state == SpeedLimitAssistState.preActive and self._speed_limit > 0 and
            self._accepted is not None and 0 < self._accepted < v_cruise_cluster):
        events_sp.add(EventNameSP.speedLimitPreActive)
    else:
      self.update_events(events_sp)

    # Update change tracking variables
    self.speed_limit_prev = self._speed_limit
    self.v_cruise_cluster_prev = self.v_cruise_cluster
    self.long_enabled_prev = self.long_enabled
    self.prev_target_set_speed_conv = self.target_set_speed_conv
    self.prev_v_cruise_cluster_conv = self.v_cruise_cluster_conv
    self.prev_speed_limit_final_last_conv = self.speed_limit_final_last_conv

    self.output_v_target = self.get_v_target_from_control()
    self.output_a_target = self.get_a_target_from_control()

    self.frame += 1
