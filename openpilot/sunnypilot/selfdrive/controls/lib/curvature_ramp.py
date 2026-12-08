"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.common.realtime import DT_CTRL, DT_MDL

# Model curvature arrives at 20 Hz while controlsd runs at 100 Hz. On angle-steered cars, holding each model
# curvature constant for 5 ticks creates a staircase that dumps 50 ms of steering change into a single tick and
# slams into the rack's rate limit. Linearly ramping each new model frame in over RAMP_TICKS removes the staircase
# for ~20 ms of added ramp lag.
RAMP_TICKS = round(DT_MDL / DT_CTRL)


class CurvatureRamp:
  def __init__(self, ticks: int = RAMP_TICKS):
    self.ticks = ticks
    self.start = 0.0
    self.target = 0.0
    self.tick = ticks
    self.output = 0.0

  def update(self, target: float, new_frame: bool, active: bool) -> float:
    """Ramp target curvature in over one model frame; when inactive, track current curvature directly."""
    if not active:
      self.start = self.target = self.output = target
      self.tick = self.ticks
      return target
    if new_frame:
      self.start = self.output
      self.target = target
      self.tick = 0
    self.tick = min(self.tick + 1, self.ticks)
    self.output = self.start + (self.target - self.start) * self.tick / self.ticks
    return self.output
