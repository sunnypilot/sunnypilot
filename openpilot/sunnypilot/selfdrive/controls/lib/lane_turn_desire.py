"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.cereal import custom

from openpilot.common.constants import CV
from openpilot.common.params import Params
from openpilot.common.realtime import DT_MDL

TurnDirection = custom.ModelDataV2SP.TurnDirection

LANE_CHANGE_SPEED_MIN = 20 * CV.MPH_TO_MS
LATCH_HOLD_SECONDS = 3.0  # s max hold after blinker auto-cancels mid-turn
LATCH_HOLD_FRAMES = round(LATCH_HOLD_SECONDS / DT_MDL)


class LaneTurnController:
  def __init__(self, desire_helper):
    self.DH = desire_helper
    self.turn_direction = TurnDirection.none
    self.params = Params()
    self.lane_turn_value = float(self.params.get("LaneTurnValue", return_default=True)) * CV.MPH_TO_MS
    self.param_read_counter = 0
    self.enabled = self.params.get_bool("LaneTurnDesire")
    self.latch_enabled = False
    self.latch_frames = 0
    self._lateral_active = True
    self._exit_half = False

  def set_latch_enabled(self, enabled: bool) -> None:
    self.latch_enabled = bool(enabled)
    if not self.latch_enabled:
      self.latch_frames = 0

  def set_latch_context(self, lateral_active: bool, exit_half: bool) -> None:
    self._lateral_active = bool(lateral_active)
    self._exit_half = bool(exit_half)

  def read_params(self):
    self.enabled = self.params.get_bool("LaneTurnDesire")
    value = float(self.params.get("LaneTurnValue", return_default=True)) * CV.MPH_TO_MS
    self.lane_turn_value = min(float(LANE_CHANGE_SPEED_MIN), value)

  def update_params(self) -> None:
    if self.param_read_counter % 50 == 0:
      self.read_params()
    self.param_read_counter += 1

  def update_lane_turn(self, blindspot_left: bool, blindspot_right: bool, left_blinker: bool, right_blinker: bool, v_ego: float) -> None:
    if left_blinker and not right_blinker and v_ego < self.lane_turn_value and not blindspot_left:
      self.turn_direction = TurnDirection.turnLeft
      self.latch_frames = LATCH_HOLD_FRAMES if self.latch_enabled else 0
    elif right_blinker and not left_blinker and v_ego < self.lane_turn_value and not blindspot_right:
      self.turn_direction = TurnDirection.turnRight
      self.latch_frames = LATCH_HOLD_FRAMES if self.latch_enabled else 0
    elif (self.latch_enabled and not left_blinker and not right_blinker
          and self.turn_direction != TurnDirection.none
          and self._lateral_active and not self._exit_half
          and v_ego < self.lane_turn_value and self.latch_frames > 0):
      blocked = blindspot_left if self.turn_direction == TurnDirection.turnLeft else blindspot_right
      if blocked:
        self.turn_direction = TurnDirection.none
        self.latch_frames = 0
      else:
        self.latch_frames -= 1
    else:
      self.turn_direction = TurnDirection.none
      self.latch_frames = 0

  def get_turn_direction(self):
    if not self.enabled:
      return TurnDirection.none
    return self.turn_direction
