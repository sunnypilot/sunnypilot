"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from types import SimpleNamespace

from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.sunnypilot.layouts.settings import connect_phone, device
from openpilot.selfdrive.ui.widgets import pairing_dialog
from openpilot.system.ui.widgets import DialogResult


class TestBluetoothSettings(OpenpilotTestCase):
  def test_qr_is_the_connect_phone_code(self, mocker):
    drawn = []
    for module in (connect_phone, pairing_dialog):
      mocker.patch.object(module, "make_texture", side_effect=lambda text: drawn.append(text) or SimpleNamespace(id=0), create=True)
    layout = connect_phone.ConnectPhoneLayout.__new__(connect_phone.ConnectPhoneLayout)
    layout.qr_texture, layout._qr_source = None, ""
    layout._window = {"state": "open", "qr": "SLC1:abc"}
    layout._check_qr_refresh()
    assert drawn == ["SLC1:abc"]

  def test_reset_keeps_connected_phones(self, mocker):
    removed = []
    mocker.patch.object(device, "ui_state", SimpleNamespace(params=SimpleNamespace(
      all_keys=lambda: [b"IsMetric", b"SunnylinkLocalBleGrants"], remove=removed.append)))
    mocker.patch.object(device, "ConfirmDialog", side_effect=lambda text, confirm_text, callback: callback)
    mocker.patch.object(device.gui_app, "push_widget", side_effect=lambda callback: callback(DialogResult.CONFIRM))
    reboot = mocker.patch.object(device.HARDWARE, "reboot")
    device.DeviceLayoutSP._reset_settings()
    assert removed == [b"IsMetric"]
    reboot.assert_called_once_with()
