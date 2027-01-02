import math

import numpy as np

from openpilot.common.constants import ACCELERATION_DUE_TO_GRAVITY

FINAL_CRAWL_SPEEDS = [0.0, 1.25]
FINAL_CRAWL_BRAKE_LIMITS = [-0.25, -1.2]
URGENT_BRAKE_ACCELS = [-1.5, -1.2]
LEAD_MEMORY_SPEED = 3.0


class SoftStop:
  def __init__(self):
    self.behind_lead = False

  def update(self, a_target: float, v_ego: float, has_lead: bool, pitch: float) -> float:
    self.behind_lead = has_lead or (self.behind_lead and v_ego < LEAD_MEMORY_SPEED)
    if self.behind_lead or v_ego >= FINAL_CRAWL_SPEEDS[-1]:
      return a_target
    slope_accel = abs(math.sin(pitch)) * ACCELERATION_DUE_TO_GRAVITY
    brake_limit = float(np.interp(v_ego, FINAL_CRAWL_SPEEDS, FINAL_CRAWL_BRAKE_LIMITS)) - slope_accel
    easing = max(brake_limit - a_target, 0.0)
    return a_target + easing * float(np.interp(a_target, URGENT_BRAKE_ACCELS, [0.0, 1.0]))
