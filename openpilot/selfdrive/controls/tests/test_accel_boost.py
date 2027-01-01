from openpilot.cereal import log
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.controls.lib.accel_boost import AccelBoost


def make_sm(speed=10.0, plan_speed=15.0):
  model = log.ModelDataV2.new_message()
  model.position.x = [0.0, plan_speed * 10.0]
  model.position.t = [0.0, 10.0]
  return {'selfdriveState': log.SelfdriveState.new_message(personality=log.LongitudinalPersonality.standard),
          'carState': type('CarState', (), {'vEgo': speed})(), 'modelV2': model}


class TestAccelBoost(OpenpilotTestCase):
  def test_curve_slowdown_fades_boost(self):
    accel_boost, sm = AccelBoost(), make_sm()
    for _ in range(100):
      full = accel_boost.update(sm, 1.0, 0.0)
    first = accel_boost.update(sm, 1.0 - 0.025, -0.025)
    assert 0.0 < full - first < 0.06
    assert accel_boost.update(sm, 0.5, -0.5) == 0.5

  def test_braking_plan_drops_boost(self):
    accel_boost = AccelBoost()
    for _ in range(100):
      accel_boost.update(make_sm(), 1.0, 0.0)
    for _ in range(40):
      output = accel_boost.update(make_sm(plan_speed=2.0), -3.0, 0.0)
    assert abs(output + 3.0) < 1e-3
