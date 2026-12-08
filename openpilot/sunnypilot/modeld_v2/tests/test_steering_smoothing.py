import unittest

from opendbc.car.structs import car
from openpilot.sunnypilot.modeld_v2.steering_smoothing import ANGLE_LAT_SMOOTH_SECONDS, lat_smooth_seconds


class TestSteeringSmoothing(unittest.TestCase):
  def test_angle_control_enforces_floor(self):
    self.assertAlmostEqual(lat_smooth_seconds(0.0, car.CarParams.SteerControlType.angle), ANGLE_LAT_SMOOTH_SECONDS)
    self.assertAlmostEqual(lat_smooth_seconds(0.02, car.CarParams.SteerControlType.angle), ANGLE_LAT_SMOOTH_SECONDS)
    self.assertAlmostEqual(lat_smooth_seconds(0.10, car.CarParams.SteerControlType.angle), 0.10)

  def test_non_angle_control_unchanged(self):
    self.assertAlmostEqual(lat_smooth_seconds(0.0, car.CarParams.SteerControlType.torque), 0.0)
    self.assertAlmostEqual(lat_smooth_seconds(0.02, car.CarParams.SteerControlType.curvature), 0.02)

  def test_disabled_leaves_angle_control_unchanged(self):
    self.assertAlmostEqual(lat_smooth_seconds(0.0, car.CarParams.SteerControlType.angle, enabled=False), 0.0)
    self.assertAlmostEqual(lat_smooth_seconds(0.08, car.CarParams.SteerControlType.angle, enabled=False), 0.08)


if __name__ == "__main__":
  unittest.main()
