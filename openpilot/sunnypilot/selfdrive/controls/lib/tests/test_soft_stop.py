import numpy as np

from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.selfdrive.controls.lib.soft_stop import soft_stop_accel


class TestSoftStop(OpenpilotTestCase):
  def test_eases_final_crawl(self):
    assert soft_stop_accel(-0.9, 0.0, False) == -0.25
    assert -0.9 < soft_stop_accel(-0.9, 0.5, False) < -0.25

  def test_only_reduces_braking(self):
    for v_ego in np.linspace(0.0, 3.0, 31):
      for a_target in np.linspace(-3.5, 2.0, 56):
        eased = soft_stop_accel(float(a_target), float(v_ego), False)
        assert eased >= a_target
        assert eased == a_target or eased <= -0.25

  def test_unaffected(self):
    assert soft_stop_accel(-0.9, 0.2, True) == -0.9
    assert soft_stop_accel(-0.9, 1.5, False) == -0.9
    assert soft_stop_accel(-1.5, 0.2, False) == -1.5
    assert soft_stop_accel(-3.0, 0.0, False) == -3.0
