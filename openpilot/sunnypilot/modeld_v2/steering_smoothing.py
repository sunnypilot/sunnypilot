"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from opendbc.car.structs import car

# On angle-steered cars, raw 20 Hz model curvature jitter goes directly to the steering rack. Enforcing a minimum
# 0.05 s low-pass in modeld (fed back into lat_delay so the model compensates) attenuates 2-8 Hz wheel buzz.
ANGLE_LAT_SMOOTH_SECONDS = 0.05


def lat_smooth_seconds(bundle_value: float, steer_control_type, enabled: bool = True) -> float:
  if enabled and steer_control_type == car.CarParams.SteerControlType.angle:
    return max(bundle_value, ANGLE_LAT_SMOOTH_SECONDS)
  return bundle_value
