"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

from unittest import mock

from openpilot.common.test import OpenpilotTestCase
from openpilot.system.ui.sunnypilot.widgets import sunnylink_pairing_dialog
from openpilot.system.ui.sunnypilot.widgets.sunnylink_pairing_dialog import SunnylinkPairingDialog


class TestSunnylinkPairingDialog(OpenpilotTestCase):
  def test_qr_uses_sunnylink_url(self):
    dialog = object.__new__(SunnylinkPairingDialog)
    dialog.qr_texture = None
    dialog._sponsor_pairing = False
    with mock.patch.object(sunnylink_pairing_dialog, "make_texture") as make_texture:
      dialog._generate_qr_code()
    make_texture.assert_called_once_with("https://github.com/sponsors/sunnyhaibin")
