"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import os
from types import SimpleNamespace
from unittest import mock

import raylib_nb as rl

from openpilot.common.basedir import BASEDIR
from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.common.version import dev_training_version_sp
from openpilot.selfdrive.ui.sunnypilot.layouts.dev_training_guide import DEV_STEP_RECTS_SP, DevTrainingGuideSP
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.developer import DeveloperLayoutSP
from openpilot.selfdrive.ui.sunnypilot.mici.layouts.dev_training_guide import DevTrainingGuideMiciSP
from openpilot.selfdrive.ui.sunnypilot.mici.layouts.developer import DeveloperLayoutMiciSP
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.sunnypilot.common.dev_training import has_completed_dev_training, mark_dev_training_completed
from openpilot.system.manager import process_config
from openpilot.system.ui.lib.application import gui_app

ASSETS_DIR = os.path.join(BASEDIR, "openpilot", "selfdrive", "assets")


def _fake_texture(*_args, **_kwargs):
  return SimpleNamespace(id=0, width=64, height=64)


def _fake_measure(_font, text, font_size, _spacing=0):
  return rl.Vector2(len(text) * font_size * 0.5, font_size)


class TestDevTrainingGuideSP(OpenpilotTestCase):
  def setUp(self):
    super().setUp()
    fake_font = SimpleNamespace(texture=SimpleNamespace(id=1))
    patchers = (
      mock.patch.object(gui_app, "texture", side_effect=_fake_texture),
      mock.patch.object(gui_app, "font", return_value=fake_font),
      mock.patch("openpilot.system.ui.lib.wrap_text.measure_text_cached", side_effect=_fake_measure),
      mock.patch("openpilot.system.ui.lib.text_measure.measure_text_cached", side_effect=_fake_measure),
      mock.patch("openpilot.selfdrive.ui.sunnypilot.layouts.dev_training_guide.TextureLoader.queue"),
    )
    for patcher in patchers:
      patcher.start()
      self.addCleanup(patcher.stop)

  def test_dev_training_guides_structure_and_assets(self):
    tici_dev = DevTrainingGuideSP()
    self.assertEqual(len(tici_dev._steps), len(DEV_STEP_RECTS_SP))
    for rect in DEV_STEP_RECTS_SP:
      self.assertGreaterEqual(rect.x, 0)
      self.assertGreaterEqual(rect.y, 0)
      self.assertLessEqual(rect.x + rect.width, 2160)
      self.assertLessEqual(rect.y + rect.height, 1080)
    for step in tici_dev._steps:
      for asset in step.textures():
        self.assertTrue(os.path.exists(os.path.normpath(os.path.join(ASSETS_DIR, asset))), asset)

    mici_dev = DevTrainingGuideMiciSP(lambda: None)
    self.assertEqual(len(mici_dev._steps), 6)

  def test_dev_training_gates_enablement_not_access_tici(self):
    params = Params()
    pushed: list = []
    with mock.patch.object(ui_state, "params", params), \
         mock.patch.object(gui_app, "push_widget", side_effect=pushed.append), \
         mock.patch.object(gui_app, "pop_widget"):
      layout = DeveloperLayoutSP()
      self.assertFalse(has_completed_dev_training(params))

      layout._on_joystick_debug_mode(True)
      self.assertFalse(params.get_bool("JoystickDebugMode"))
      self.assertEqual(len(pushed), 1)
      self.assertIsInstance(pushed[0], DevTrainingGuideSP)

      pushed[0]._cancel()
      self.assertFalse(has_completed_dev_training(params))
      self.assertFalse(params.get_bool("JoystickDebugMode"))

      layout._on_joystick_debug_mode(True)
      guide = pushed[-1]
      guide._step = len(guide._steps) - 1
      guide._next()
      self.assertEqual(params.get("CompletedDevTrainingVersionSP"), dev_training_version_sp)
      self.assertTrue(params.get_bool("JoystickDebugMode"))

      layout._on_joystick_debug_mode(False)
      self.assertFalse(params.get_bool("JoystickDebugMode"))

  def test_dev_training_gates_enablement_mici(self):
    params = Params()
    pushed: list = []
    with mock.patch.object(ui_state, "params", params), \
         mock.patch.object(gui_app, "push_widget", side_effect=pushed.append), \
         mock.patch.object(gui_app, "pop_widgets_to", side_effect=lambda _w, cb=None: cb() if cb else None):
      layout = DeveloperLayoutMiciSP()
      layout._on_alpha_long_enabled(True)
      self.assertFalse(params.get_bool("AlphaLongitudinalEnabled"))
      self.assertEqual(len(pushed), 1)
      self.assertIsInstance(pushed[0], DevTrainingGuideMiciSP)

      mark_dev_training_completed(params)
      pushed.clear()
      layout._on_alpha_long_enabled(True)
      self.assertEqual(len(pushed), 1)
      self.assertNotIsInstance(pushed[0], DevTrainingGuideMiciSP)

  def test_dev_training_runtime_process_gates(self):
    params = Params()
    params.put_bool("JoystickDebugMode", True, block=True)
    params.put_bool("LongitudinalManeuverMode", True, block=True)
    params.put_bool("LateralManeuverMode", True, block=True)

    self.assertFalse(process_config.joystick(True, params, None))
    self.assertTrue(process_config.not_joystick(True, params, None))
    self.assertFalse(process_config.long_maneuver(True, params, None))
    self.assertFalse(process_config.lat_maneuver(True, params, None))
    self.assertTrue(process_config.not_long_maneuver(True, params, None))

    mark_dev_training_completed(params)
    self.assertTrue(process_config.joystick(True, params, None))
    self.assertFalse(process_config.not_joystick(True, params, None))
    self.assertTrue(process_config.long_maneuver(True, params, None))
    self.assertTrue(process_config.lat_maneuver(True, params, None))
    self.assertFalse(process_config.not_long_maneuver(True, params, None))
