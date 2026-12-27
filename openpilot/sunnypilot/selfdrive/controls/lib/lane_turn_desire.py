"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import json
import os
from openpilot.cereal import custom

from openpilot.common.constants import CV
from openpilot.common.params import Params
from openpilot.common.realtime import DT_MDL

TurnDirection = custom.ModelDataV2SP.TurnDirection

CONFIG_PATH = "/data/lane_turn_config.json"
DEFAULT_CONFIG = {
  "max_speed_mph": 25.0,      # Overrides the 20 mph sunnylink cap
  "delay_sec": 2.0,           # 0.5 to 5.0 seconds (0.5s increments)
  "start_below_speed": True,  # True = start timer below 25 mph; False = start on blinker on
}


def load_lane_turn_config() -> dict:
  cfg = DEFAULT_CONFIG.copy()
  if os.path.exists(CONFIG_PATH):
    try:
      with open(CONFIG_PATH, "r") as f:
        data = json.load(f)
      if isinstance(data, dict):
        cfg.update(data)
    except Exception:
      pass
  # Clamp delay to 0.5–5.0s in 0.5s increments
  delay = round(float(cfg.get("delay_sec", 2.0)) * 2.0) / 2.0
  cfg["delay_sec"] = max(0.5, min(5.0, delay))
  cfg["max_speed_mph"] = float(cfg.get("max_speed_mph", 25.0))
  cfg["start_below_speed"] = bool(cfg.get("start_below_speed", True))
  return cfg


def save_lane_turn_config(cfg: dict) -> None:
  try:
    with open(CONFIG_PATH, "w") as f:
      json.dump(cfg, f, indent=2)
  except OSError:
    pass


class LaneTurnController:
  def __init__(self, desire_helper):
    self.DH = desire_helper
    self.turn_direction = TurnDirection.none
    self.params = Params()
    self.param_read_counter = 0

    self.enabled = self.params.get_bool("LaneTurnDesire")
    self.lane_turn_value = 25.0 * CV.MPH_TO_MS
    self.delay_sec = 2.0
    self.start_below_speed = True

    self.turn_timer = 0.0
    self.last_blinker_dir = TurnDirection.none

    self.read_params()

  def read_params(self):
    self.enabled = self.params.get_bool("LaneTurnDesire")
    cfg = load_lane_turn_config()
    self.lane_turn_value = cfg["max_speed_mph"] * CV.MPH_TO_MS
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
      # Mode 1: Timer only counts once speed drops below 25 mph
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
