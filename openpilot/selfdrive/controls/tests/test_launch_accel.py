from openpilot.common.realtime import DT_MDL
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.controls.lib.longitudinal_planner import LAUNCH_JERK_LIMITS, limit_launch_accel

LAUNCH_STEP = LAUNCH_JERK_LIMITS[0] * DT_MDL


class TestLaunchAccel(OpenpilotTestCase):
  def test_rising_accel_limited_at_standstill(self):
    for a_target_previous, expected in ((0.0, LAUNCH_STEP), (-1.0, LAUNCH_STEP), (0.5, 0.5 + LAUNCH_STEP)):
      self.assertAlmostEqual(limit_launch_accel(1.5, a_target_previous, 0.0, DT_MDL), expected)

  def test_braking_not_limited(self):
    for v_ego in (0.0, 2.0, 20.0):
      assert limit_launch_accel(-3.0, 1.0, v_ego, DT_MDL) == -3.0
      assert limit_launch_accel(-0.1, -2.0, v_ego, DT_MDL) == -0.1
