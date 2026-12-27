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


def load_lane_turn_config(params: Params | None = None) -> dict:
  p = params or Params()
  try:
    max_speed = float(p.get("LaneTurnValue", return_default=True))
  except (TypeError, ValueError):
    max_speed = 19.0
  try:
    delay = float(p.get("LaneTurnDelay", return_default=True))
  except (TypeError, ValueError):
    delay = 2.0
  delay = max(0.5, min(5.0, round(delay * 2.0) / 2.0))
  start_below_speed = p.get_bool("LaneTurnStartBelowSpeed")
  return {
    "max_speed_mph": max_speed,
    "delay_sec": delay,
    "start_below_speed": start_below_speed,
  }


def save_lane_turn_config(cfg: dict, params: Params | None = None) -> None:
  p = params or Params()
  if "delay_sec" in cfg:
    delay = max(0.5, min(5.0, round(float(cfg["delay_sec"]) * 2.0) / 2.0))
    p.put("LaneTurnDelay", delay)
  if "start_below_speed" in cfg:
    p.put_bool("LaneTurnStartBelowSpeed", bool(cfg["start_below_speed"]))


class LaneTurnController:
  def __init__(self, desire_helper):
    self.DH = desire_helper
    self.turn_direction = TurnDirection.none
    self.params = Params()
    self.param_read_counter = 0

    self.enabled = self.params.get_bool("LaneTurnDesire")
    self.lane_turn_value = 19.0 * CV.MPH_TO_MS
    self.delay_sec = 2.0
    self.start_below_speed = True

    self.turn_timer = 0.0
    self.last_blinker_dir = TurnDirection.none

    self.read_params()

  def read_params(self):
    self.enabled = self.params.get_bool("LaneTurnDesire")
    unit_to_ms = CV.KPH_TO_MS if self.params.get_bool("IsMetric") else CV.MPH_TO_MS
    cfg = load_lane_turn_config(self.params)
    self.lane_turn_value = cfg["max_speed_mph"] * unit_to_ms
    self.delay_sec = cfg["delay_sec"]
    self.start_below_speed = cfg["start_below_speed"]

  def update_params(self) -> None:
    if self.param_read_counter % 50 == 0:
      self.read_params()
    self.param_read_counter += 1

  def update_lane_turn(self, blindspot_left: bool, blindspot_right: bool, left_blinker: bool, right_blinker: bool, v_ego: float) -> None:
    if left_blinker and not right_blinker:
      blinker_dir = TurnDirection.turnLeft
      blindspot = blindspot_left
    elif right_blinker and not left_blinker:
      blinker_dir = TurnDirection.turnRight
      blindspot = blindspot_right
    else:
      blinker_dir = TurnDirection.none
      blindspot = False

    # Reset timer whenever blinker turns off or switches sides
    if blinker_dir == TurnDirection.none or blinker_dir != self.last_blinker_dir:
      self.turn_timer = 0.0
      self.turn_direction = TurnDirection.none
      self.last_blinker_dir = blinker_dir
      return

    below_speed = v_ego < self.lane_turn_value

    if self.start_below_speed:
      # Mode 1: Timer only counts once speed drops below max lane turn speed
      if below_speed:
        self.turn_timer += DT_MDL
      else:
        self.turn_timer = 0.0
    else:
      # Mode 2: Timer starts immediately when blinker is flipped on
      self.turn_timer += DT_MDL

    if below_speed and not blindspot and self.turn_timer >= self.delay_sec:
      self.turn_direction = blinker_dir
    else:
      self.turn_direction = TurnDirection.none

  def get_turn_direction(self):
    if not self.enabled:
      return TurnDirection.none
    return self.turn_direction
