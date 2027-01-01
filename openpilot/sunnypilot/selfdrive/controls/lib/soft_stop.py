import numpy as np

FINAL_CRAWL_SPEEDS = [0.0, 1.5]
FINAL_CRAWL_BRAKE_LIMITS = [-0.25, -1.2]
URGENT_BRAKE_ACCELS = [-1.5, -1.2]


def soft_stop_accel(a_target: float, v_ego: float, has_lead: bool) -> float:
  if has_lead or v_ego >= FINAL_CRAWL_SPEEDS[-1]:
    return a_target
  easing = max(float(np.interp(v_ego, FINAL_CRAWL_SPEEDS, FINAL_CRAWL_BRAKE_LIMITS)) - a_target, 0.0)
  return a_target + easing * float(np.interp(a_target, URGENT_BRAKE_ACCELS, [0.0, 1.0]))
