"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.common.realtime import DT_MDL

RELEASE_DEBOUNCE_FRAMES = round(0.25 / DT_MDL)


class StopHold:
  def __init__(self):
    self.should_stop = False
    self.release_frames = 0

  def update(self, should_stop: bool) -> bool:
    self.release_frames = 0 if should_stop else self.release_frames + 1
    self.should_stop = should_stop or (self.should_stop and self.release_frames < RELEASE_DEBOUNCE_FRAMES)
    return self.should_stop
