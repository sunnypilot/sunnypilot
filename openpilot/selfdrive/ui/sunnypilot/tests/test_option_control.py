from unittest.mock import patch

from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.system.ui.sunnypilot.widgets.option_control import OptionControlSP, gui_app


class TestOptionControl(OpenpilotTestCase):
  def test_saved_decimal_values_survive_reopening(self):
    params = Params()
    cases = (
      ("TorqueParamsOverrideLatAccelFactor", 2, 1, 500, 1, 115),
      ("TorqueParamsOverrideFriction", 3, 10, 1000, 10, 290),
      ("TorqueParamsOverrideFriction", 3, 10, 1000, 10, 5),
    )
    with patch.object(gui_app, "font"):
      for key, places, low, high, step, tick in cases:
        with self.subTest(key=key, tick=tick):
          scale = 10 ** places
          params.put(key, tick / scale, block=True)
          control = OptionControlSP(key, low, high, step, decimal_places=places)
          assert control.get_value() == tick
          assert control.get_displayed_value() == f"{tick / scale:.{places}f}"
          assert params.get(key) == tick / scale
          with patch.object(control.params, "put") as put:
            control.set_value(tick + step)
            put.assert_called_once_with(key, (tick + step) / scale)
