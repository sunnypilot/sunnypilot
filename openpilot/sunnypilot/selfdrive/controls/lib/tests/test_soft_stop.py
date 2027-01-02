import numpy as np

from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.selfdrive.controls.lib.soft_stop import SoftStop


class TestSoftStop(OpenpilotTestCase):
  def test_eases_final_crawl(self):
    assert SoftStop().update(-0.9, 0.0, False, 0.0) == -0.25
    assert -0.9 < SoftStop().update(-0.9, 0.5, False, 0.0) < -0.25

  def test_only_reduces_braking(self):
    for v_ego in np.linspace(0.0, 3.0, 31):
      for a_target in np.linspace(-3.5, 2.0, 56):
        eased = SoftStop().update(float(a_target), float(v_ego), False, 0.0)
        assert eased >= a_target
        assert eased == a_target or eased <= -0.25

  def test_unaffected(self):
    assert SoftStop().update(-0.9, 0.2, True, 0.0) == -0.9
    assert SoftStop().update(-0.9, 1.5, False, 0.0) == -0.9
    assert SoftStop().update(-1.5, 0.2, False, 0.0) == -1.5
    assert SoftStop().update(-3.0, 0.0, False, 0.0) == -3.0

  def test_keeps_braking_on_slopes(self):
    for pitch in (-0.1, 0.1):
      assert SoftStop().update(-0.9, 0.0, False, pitch) == -0.9

  def test_keeps_braking_when_lead_is_lost_in_crawl(self):
    soft_stop = SoftStop()
    soft_stop.update(-0.9, 1.0, True, 0.0)
    assert soft_stop.update(-0.9, 0.5, False, 0.0) == -0.9
    soft_stop.update(-0.9, 5.0, False, 0.0)
    assert soft_stop.update(-0.9, 0.5, False, 0.0) > -0.9
