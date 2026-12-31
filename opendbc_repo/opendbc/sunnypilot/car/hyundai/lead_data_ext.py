"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from abc import ABC, abstractmethod
from opendbc.car import DT_CTRL, structs
from opendbc.car.common.filter_simple import FirstOrderFilter
from opendbc.car.hyundai.values import HyundaiFlags

LEAD_DISTANCE_MAX = 204.6  # m
LEAD_FILTER_RC = 0.5  # s

STOP_DISTANCE = 6.0  # m
T_FOLLOW = {1: 1.25, 2: 1.45, 3: 1.45}  # s
TARGET_DISTANCE_RATE = 60.0  # m/s

OBJ_GAP_STANDSTILL = 4.0  # m
OBJ_GAP_HEADWAY = (1.06, 1.37, 1.96)  # s, ObjGap 2 -> 3, 3 -> 4, 4 -> 5
OBJ_STA_FOLLOW_GAP = 1.2  # TARGET_DISTANCE multiple
OBJ_STA_BELOW_SET = 1.0  # m/s

LEAD_MATCH_ENTER = 3.0  # m
LEAD_MATCH_KEEP = 5.0  # m
LEAD_LATERAL_RATE = 1.2  # m/s
LEAD_SIDE_MIN = 1.5  # m
LEAD_JUMP_MIN = 3.0  # m
LEAD_JUMP_FRAC = 0.1
LEAD_JUMP_HOLD = 1.0  # s


def desired_follow_distance(v_ego: float, lead_distance_bars: int) -> float:
  return min(LEAD_DISTANCE_MAX, T_FOLLOW.get(lead_distance_bars, 1.45) * v_ego + STOP_DISTANCE)


def is_following_lead(v_ego: float, set_speed: float, lead_distance_bars: int, lead_distance: float) -> bool:
  return lead_distance < OBJ_STA_FOLLOW_GAP * desired_follow_distance(v_ego, lead_distance_bars) or set_speed - v_ego > OBJ_STA_BELOW_SET


# 2 followed, 1 seen, 0 none
def lead_state(enabled: bool, gas_override: bool, main_cruise_enabled: bool, lead_data: "LeadData") -> int:
  if not lead_data.lead_visible:
    return 0
  if enabled and not gas_override:
    return 2 if lead_data.lead_following else 1
  return 1 if enabled or main_cruise_enabled else 0


def distance_bars(enabled: bool, main_cruise_enabled: bool, hud_control) -> int:
  return hud_control.leadDistanceBars if enabled else 4 if main_cruise_enabled else 0


def canfd_lead_hud(enabled: bool, gas_override: bool, main_cruise_enabled: bool, hud_control, lead_data: "LeadData") -> dict[str, float]:
  return {
    "TARGET_DISTANCE": lead_data.target_distance,
    "SCC_ObjSta": lead_state(enabled, gas_override, main_cruise_enabled, lead_data),
    "DISTANCE_SETTING": distance_bars(enabled, main_cruise_enabled, hud_control),
  }


def camera_scc_hud(enabled: bool, lead_data: "LeadData") -> dict[str, float]:
  return {
    "ZEROS_6": 0x100,
    "ObjGap": lead_data.object_gap if enabled and lead_data.lead_visible else 0,
  }


class LeadData(ABC):
  def __init__(self, object_gap: int, lead_distance: float, lead_rel_speed: float, lead_visible: bool, lead_following: bool = False,
               target_distance: float = LEAD_DISTANCE_MAX, lead_lateral: float = 0.0):
    self.object_gap = object_gap
    self.lead_distance = lead_distance
    self.lead_rel_speed = lead_rel_speed
    self.lead_visible = lead_visible
    self.lead_following = lead_following
    self.target_distance = target_distance
    self.lead_lateral = lead_lateral  # m, positive right

  @property
  @abstractmethod
  def object_rel_gap(self) -> int:
    raise NotImplementedError("Subclasses must implement this method")


class CanLeadData(LeadData):
  @property
  def object_rel_gap(self) -> int:
    return 0 if self.lead_distance == 0 else 2 if self.lead_rel_speed < -0.2 else 1


class CanFdLeadData(LeadData):
  @property
  def object_rel_gap(self) -> int:
    return 0 if not self.lead_visible else 2 if self.lead_rel_speed < 0 else 1


def _hysteresis_update(current, new_value, counter, threshold):
  """
  Updates a value based on a hysteresis threshold mechanism. This function
  compares a new value against the current value and uses a counter to detect
  when a transition should occur, avoiding rapid oscillations between states.
  A new value will only be adopted if it differs from the current value and
  the counter reaches the specified threshold.

  :param current: The current value being tracked.
  :param new_value: The potential new value to compare against the current.
  :param counter: The count of consecutive different values encountered.
  :param threshold: The minimum count required before switching to the new value.
  :return: A tuple containing:
           - The updated current value, which is either the original current
             value or the new value if the hysteresis condition was met.
           - The updated counter, reset to 0 if the new value was adopted,
             or incremented by 1 otherwise.
  """
  if new_value == current:
    return current, 0
  counter += 1
  return (new_value, 0) if counter >= threshold else (current, counter)


class LeadHandover:
  def __init__(self):
    self.match: str | None = None
    self.lateral = 0.0  # m, positive right

  def update(self, lead_distance: float, lead_visible: bool, ecu_lead: tuple[float, float] | None,
             side_slots: dict[str, tuple[float, float]], dt: float, lead_y_rel: float) -> str | None:
    """ecu_lead and side_slots: (distance m, lateral m positive right). lead_y_rel: m, positive left."""
    if not lead_visible:
      self.match, self.lateral = None, 0.0
      return None

    if abs(lead_y_rel) < LEAD_SIDE_MIN:
      side_slots = {}
    else:
      side_slots = {key: slot for key, slot in side_slots.items() if slot[1] * lead_y_rel < 0}

    def near(key: str, distance: float) -> bool:
      return abs(distance - lead_distance) < (LEAD_MATCH_KEEP if key == self.match else LEAD_MATCH_ENTER)

    match, target = None, 0.0
    if ecu_lead is not None and near("lead", ecu_lead[0]):
      match, target = "lead", ecu_lead[1]
    else:
      slots = [(abs(d - lead_distance), key, lat) for key, (d, lat) in side_slots.items() if near(key, d)]
      if slots:
        _, match, target = min(slots)

    if match not in (None, "lead", self.match):
      self.lateral = target
    else:
      step = LEAD_LATERAL_RATE * dt
      self.lateral = min(max(target, self.lateral - step), self.lateral + step)
    self.match = match
    return match if match not in (None, "lead") else None


class LeadDataCarController:
  # Hysteresis parameters
  LEAD_HYSTERESIS_FRAMES: int = 50
  LEAD_OFF_FRAMES_CANFD: int = 100

  def __init__(self, CP: structs.CarParams):
    self.CP = CP
    self.lead_distance_smooth = bool(CP.flags & HyundaiFlags.CANFD)
    self.lead_filter = FirstOrderFilter(LEAD_DISTANCE_MAX, LEAD_FILTER_RC, DT_CTRL, initialized=False)
    self.lead_jump_time = 0.0
    self.lead_off_frames = self.LEAD_OFF_FRAMES_CANFD if self.lead_distance_smooth else self.LEAD_HYSTERESIS_FRAMES

    self.lead_one = {}
    self.lead_two = {}

    self._lead_on_counter = 0
    self._lead_off_counter = 0
    self.lead_visible = False
    self.gap_counter = 0
    self.object_gap = 0
    self.lead_following = False
    self.following_counter = 0
    self.target_distance = LEAD_DISTANCE_MAX
    self.lead_distance = 0
    self.lead_rel_speed = 0
    self.lead_y_rel = 0.0
    self.lead_handover = LeadHandover()
    self.lead_hidden_slot: str | None = None

  def _update_object_gap(self, lead_distance: float | None, v_ego: float = 0.0):
    new_gap = 5  # Default gap value if no lead distance is provided
    if lead_distance is None or lead_distance == 0:
      new_gap = 0
    elif self.lead_distance_smooth:
      headway = (lead_distance - OBJ_GAP_STANDSTILL) / max(v_ego, 0.3)
      new_gap = 2 + sum(headway >= t for t in OBJ_GAP_HEADWAY)
    elif lead_distance < 20:
      new_gap = 2
    elif lead_distance < 25:
      new_gap = 3
    elif lead_distance < 30:
      new_gap = 4

    self.object_gap, self.gap_counter = _hysteresis_update(self.object_gap, new_gap, self.gap_counter, self.LEAD_HYSTERESIS_FRAMES)

  def _update_lead_visible_hysteresis(self, raw_lead_visible: bool):
    counter = self._lead_on_counter if raw_lead_visible else self._lead_off_counter
    threshold = self.LEAD_HYSTERESIS_FRAMES if raw_lead_visible else self.lead_off_frames
    self.lead_visible, counter = _hysteresis_update(self.lead_visible, raw_lead_visible, counter, threshold)

    if raw_lead_visible:
      self._lead_on_counter = counter
      self._lead_off_counter = 0  # reset opposite counter
    else:
      self._lead_off_counter = counter
      self._lead_on_counter = 0  # reset opposite counter

  def update_lead_data(self, CC_SP: structs.CarControlSP, v_ego: float = 0.0, CC: "structs.CarControl | None" = None) -> None:
    self.lead_one = CC_SP.leadOne
    self.lead_two = CC_SP.leadTwo

    self.lead_distance = self.lead_one.dRel
    self.lead_rel_speed = self.lead_one.vRel
    self.lead_y_rel = self.lead_one.yRel
    self._update_lead_visible_hysteresis(self.lead_one.status)
    self._update_object_gap(self.lead_distance, v_ego)
    if CC is not None and self.lead_distance_smooth:
      following = is_following_lead(v_ego, CC.hudControl.setSpeed, CC.hudControl.leadDistanceBars, self.lead_distance)
      self.lead_following, self.following_counter = _hysteresis_update(self.lead_following, following, self.following_counter,
                                                                       self.LEAD_HYSTERESIS_FRAMES)
      self._update_target_distance(CC.enabled, v_ego, CC.hudControl.leadDistanceBars)

    if not self.lead_visible:
      self.lead_filter.initialized = False
      self.lead_jump_time = 0.0
    elif self.lead_one.status:
      self._update_lead_distance_filter(self.lead_distance)

  def _update_lead_distance_filter(self, lead_distance: float) -> None:
    x = self.lead_filter.x
    if self.lead_filter.initialized and abs(lead_distance - x) > max(LEAD_JUMP_MIN, LEAD_JUMP_FRAC * x):
      self.lead_jump_time += DT_CTRL
      if self.lead_jump_time < LEAD_JUMP_HOLD:
        return
      self.lead_filter.initialized = False
    self.lead_jump_time = 0.0
    self.lead_filter.update(lead_distance)

  def update_lead_handover(self, ecu_lead: tuple[float, float] | None, side_slots: dict[str, tuple[float, float]], dt: float) -> None:
    lead_data = self.lead_data
    self.lead_hidden_slot = self.lead_handover.update(lead_data.lead_distance, lead_data.lead_visible, ecu_lead, side_slots, dt,
                                                      self.lead_y_rel)

  def _update_target_distance(self, enabled: bool, v_ego: float, lead_distance_bars: int) -> None:
    desired = desired_follow_distance(v_ego, lead_distance_bars) if enabled else LEAD_DISTANCE_MAX
    if LEAD_DISTANCE_MAX in (desired, self.target_distance):
      self.target_distance = desired
    else:
      step = TARGET_DISTANCE_RATE * DT_CTRL
      self.target_distance = min(max(desired, self.target_distance - step), self.target_distance + step)

  @property
  def lead_data(self) -> LeadData:
    if self.CP.flags & HyundaiFlags.CANFD:
      lead_distance = round(self.lead_filter.x, 1) if self.lead_visible else LEAD_DISTANCE_MAX
      return CanFdLeadData(self.object_gap, lead_distance, self.lead_rel_speed, self.lead_visible, self.lead_following,
                           self.target_distance, self.lead_handover.lateral)

    return CanLeadData(self.object_gap, self.lead_distance, self.lead_rel_speed, self.lead_visible)
