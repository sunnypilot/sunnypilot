"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from types import SimpleNamespace

from opendbc.car.structs import car
from opendbc.car.toyota.values import ToyotaFlags
from openpilot.common.parameterized import parameterized
from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.vehicle.brands import toyota
from openpilot.system.ui.sunnypilot.widgets.list_view import ListItemSP


class TestToyotaSettings(OpenpilotTestCase):
  @staticmethod
  def _settings(saved: bool, mocker) -> tuple[Params, car.CarParams, toyota.ToyotaSettings]:
    params = Params()
    params.put_bool("ToyotaTSS2Smooth", saved, block=True)
    cp = car.CarParams.new_message(brand="toyota", flags=int(ToyotaFlags.TSS2))
    mocker.patch.object(toyota, "ui_state", SimpleNamespace(params=params, CP=cp, engaged=False))
    mocker.patch.object(toyota.gui_app, "font")
    mocker.patch.object(ListItemSP, "show_description")
    return params, cp, toyota.ToyotaSettings()

  @parameterized.expand([True, False], names=["saved"])
  def test_tss2_smooth_restores_saved_state_when_available(self, saved: bool, mocker):
    params, cp, settings = self._settings(saved, mocker)
    toggle = settings.tss2_smooth.action_item

    for available in (True, False, True):
      cp.openpilotLongitudinalControl = available
      settings.update_settings()
      assert toggle.enabled == available
      self.assertEqual(toggle.get_state(), available and saved, f"{available=}, {saved=}")
      assert params.get_bool("ToyotaTSS2Smooth") == saved

  def test_tss2_smooth_write_finishes_after_support_returns(self, mocker):
    params, cp, settings = self._settings(True, mocker)
    toggle = settings.tss2_smooth.action_item
    cp.openpilotLongitudinalControl = True
    settings.update_settings()
    assert toggle.get_state()

    # The factory control toggle clears Smooth before its nonblocking write finishes.
    settings.enforce_stock_longitudinal.action_item.set_state(True)
    settings.update_settings()
    assert not toggle.get_state()
    settings.enforce_stock_longitudinal.action_item.set_state(False)
    settings.update_settings()

    params.put_bool("ToyotaTSS2Smooth", False, block=True)
    settings.update_settings()
    assert toggle.enabled
    assert not toggle.get_state()
