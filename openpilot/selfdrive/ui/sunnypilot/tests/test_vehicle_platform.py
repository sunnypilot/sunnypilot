"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.common.parameterized import parameterized
from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.vehicle import VehicleLayout
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.sunnypilot.widgets.list_view import ListItemSP


class TestVehiclePlatform(OpenpilotTestCase):
  @parameterized.expand([("hyundai", "HYUNDAI_IONIQ_5"), ("subaru", "SUBARU_ASCENT")], names=["brand", "supported"])
  def test_unknown_platform_disables_brand_options(self, brand: str, supported: str, mocker):
    params = Params()
    mocker.patch.object(ui_state, "params", params)
    mocker.patch.object(ui_state, "started", False)
    mocker.patch.object(ui_state, "has_longitudinal_control", True)
    mocker.patch.object(gui_app, "font")
    mocker.patch.object(ListItemSP, "show_description")
    layout = VehicleLayout()

    for platform in (supported, "UNKNOWN_PLATFORM", supported):
      bundle = {"brand": brand, "platform": platform, "name": platform}
      params.put("CarPlatformBundle", bundle, block=True)
      layout._update_state()
      assert params.get("CarPlatformBundle") == bundle
      assert layout._brand_items
      for item in layout._brand_items:
        assert (item.is_visible and item.action_item.enabled) == (platform == supported)
