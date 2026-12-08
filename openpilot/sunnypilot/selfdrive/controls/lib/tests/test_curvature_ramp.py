import unittest

from openpilot.sunnypilot.selfdrive.controls.lib.curvature_ramp import CurvatureRamp, RAMP_TICKS


class TestCurvatureRamp(unittest.TestCase):
  def test_inactive_tracks_target_immediately(self):
    ramp = CurvatureRamp(ticks=5)
    self.assertAlmostEqual(ramp.update(0.04, new_frame=False, active=False), 0.04)
    self.assertAlmostEqual(ramp.update(-0.02, new_frame=True, active=False), -0.02)

  def test_linear_ramp_over_model_frame_and_hold(self):
    ramp = CurvatureRamp(ticks=RAMP_TICKS)
    ramp.update(0.0, new_frame=False, active=False)

    out = [ramp.update(0.05, new_frame=(i == 0), active=True) for i in range(RAMP_TICKS + 3)]
    expected = [0.01, 0.02, 0.03, 0.04, 0.05, 0.05, 0.05, 0.05]
    for got, exp in zip(out, expected, strict=True):
      self.assertAlmostEqual(got, exp, places=9)

  def test_mid_ramp_new_frame_starts_from_current_output(self):
    ramp = CurvatureRamp(ticks=5)
    ramp.update(0.0, new_frame=False, active=False)
    self.assertAlmostEqual(ramp.update(0.05, new_frame=True, active=True), 0.01)
    self.assertAlmostEqual(ramp.update(0.05, new_frame=False, active=True), 0.02)

    # New frame arrives mid-ramp: should start from 0.02, not jump back to 0.0
    self.assertAlmostEqual(ramp.update(0.07, new_frame=True, active=True), 0.03)
    self.assertAlmostEqual(ramp.update(0.07, new_frame=False, active=True), 0.04)

  def test_reengage_ramps_from_actual_curvature(self):
    ramp = CurvatureRamp(ticks=5)
    ramp.update(0.0, new_frame=False, active=False)
    ramp.update(0.05, new_frame=True, active=True)
    # Disengage at actual curvature 0.08
    self.assertAlmostEqual(ramp.update(0.08, new_frame=False, active=False), 0.08)
    # Engage toward 0.03: first tick should step from 0.08 -> 0.07
    self.assertAlmostEqual(ramp.update(0.03, new_frame=True, active=True), 0.07)


if __name__ == "__main__":
  unittest.main()
