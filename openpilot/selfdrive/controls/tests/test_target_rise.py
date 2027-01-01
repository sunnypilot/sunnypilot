from openpilot.common.realtime import DT_MDL
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.controls.lib.longitudinal_planner import MAX_TARGET_RISE_JERK, limit_target_rise


class TestTargetRise(OpenpilotTestCase):
  def test_braking_passes_at_once(self):
    for a_target_previous in (2.0, 0.0, -1.0):
      assert limit_target_rise(-3.5, a_target_previous, DT_MDL) == -3.5

  def test_brake_release_is_rate_limited(self):
    a_target = limit_target_rise(1.0, -2.0, DT_MDL)
    self.assertAlmostEqual(a_target, -2.0 + MAX_TARGET_RISE_JERK * DT_MDL)
