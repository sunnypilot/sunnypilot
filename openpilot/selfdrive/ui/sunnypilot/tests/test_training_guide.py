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
from openpilot.common.version import (
  sunnylink_consent_version, terms_version, terms_version_sp,
  training_version, training_version_sp,
)
from openpilot.selfdrive.ui.layouts.onboarding import OnboardingWindow
from openpilot.selfdrive.ui.layouts.training_guide import PhotoStep
from openpilot.selfdrive.ui.mici.layouts.onboarding import OnboardingWindow as MiciOnboardingWindow
from openpilot.selfdrive.ui.mici.widgets.button import GreyBigButton
from openpilot.selfdrive.ui.sunnypilot.layouts.training_guide import STEP_RECTS_SP, MaxSpeedStep, TrainingGuideSP
from openpilot.selfdrive.ui.sunnypilot.mici.layouts.onboarding import TrainingGuideMaxSpeedSP, TrainingGuideSP as MiciTrainingGuideSP
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app

ASSETS_DIR = os.path.join(BASEDIR, "openpilot", "selfdrive", "assets")


def _fake_texture(*_args, **_kwargs):
  return SimpleNamespace(id=0, width=64, height=64)


def _fake_measure(_font, text, font_size, _spacing=0):
  return rl.Vector2(len(text) * font_size * 0.5, font_size)


class TestTrainingGuideSP(OpenpilotTestCase):
  def setUp(self):
    super().setUp()
    fake_font = SimpleNamespace(texture=SimpleNamespace(id=1))
    patchers = (
      mock.patch.object(gui_app, "texture", side_effect=_fake_texture),
      mock.patch.object(gui_app, "font", return_value=fake_font),
      mock.patch("openpilot.system.ui.lib.wrap_text.measure_text_cached", side_effect=_fake_measure),
      mock.patch("openpilot.system.ui.lib.text_measure.measure_text_cached", side_effect=_fake_measure),
      mock.patch("openpilot.selfdrive.ui.mici.layouts.onboarding.make_texture", side_effect=_fake_texture),
      mock.patch("openpilot.selfdrive.ui.sunnypilot.layouts.training_guide.TextureLoader.queue"),
    )
    for patcher in patchers:
      patcher.start()
      self.addCleanup(patcher.stop)

  def test_tici_step_rects_and_assets(self):
    guide = TrainingGuideSP()
    self.assertEqual(len(guide._steps), len(STEP_RECTS_SP))
    for rect in STEP_RECTS_SP:
      self.assertGreaterEqual(rect.x, 0)
      self.assertGreaterEqual(rect.y, 0)
      self.assertLessEqual(rect.x + rect.width, 2160)
      self.assertLessEqual(rect.y + rect.height, 1080)
    for step in guide._steps:
      for asset in step.textures():
        self.assertTrue(os.path.exists(os.path.normpath(os.path.join(ASSETS_DIR, asset))), asset)

  def test_mici_skip_dm_step_count(self):
    full = MiciTrainingGuideSP(lambda: None, skip_dm=False)
    returning = MiciTrainingGuideSP(lambda: None, skip_dm=True)
    self.assertEqual(len(full._steps), 8)
    self.assertEqual(len(returning._steps), 5)

  def test_speed_text_matches_car(self):
    tici = next(s for s in TrainingGuideSP()._steps if isinstance(s, MaxSpeedStep))
    mici = TrainingGuideMaxSpeedSP(lambda: None)

    def car(dashcam=False, alpha=False):
      return SimpleNamespace(dashcamOnly=dashcam, alphaLongitudinalAvailable=alpha)

    unknown, sunnypilot = "Don't expect it to stop", "It can miss them"
    factory, alpha_off = "It won't stop for red lights", "(alpha) is off"
    for CP, has_long, expected in (
      (None, False, {unknown}),
      (car(dashcam=True), False, {unknown}),
      (car(), True, {sunnypilot}),
      (car(alpha=True), True, {sunnypilot}),
      (car(), False, {factory}),
      (car(alpha=True), False, {factory, alpha_off}),
    ):
      with self.subTest(CP=CP, has_long=has_long), mock.patch.object(ui_state, "CP", CP), \
           mock.patch.object(ui_state, "has_longitudinal_control", has_long), mock.patch.object(PhotoStep, "_draw"):
        tici._draw(rl.Rectangle(0, 0, 2160, 1080))
        tici_text = " ".join(map(str, tici._body[1]))
        mici_text = " ".join(str(w._sub_label.text) for w in mici._scroller._items if isinstance(w, GreyBigButton) and w.is_visible)
        for text in (tici_text, mici_text):
          self.assertEqual({m for m in (unknown, sunnypilot, factory, alpha_off) if m in text}, expected)

  def test_training_version_sp_gating(self):
    params = Params()
    params.put("HasAcceptedTerms", terms_version, block=True)
    params.put("HasAcceptedTermsSP", terms_version_sp, block=True)
    params.put("CompletedTrainingVersion", training_version, block=True)
    params.put("CompletedTrainingVersionSP", "0", block=True)
    params.put("CompletedSunnylinkConsentVersion", sunnylink_consent_version, block=True)

    with mock.patch.object(ui_state, "params", params), mock.patch.object(gui_app, "sunnypilot_ui", return_value=True):
      tici = OnboardingWindow()
      mici = MiciOnboardingWindow(lambda: None)
      self.assertFalse(tici.completed)
      self.assertFalse(mici.completed)
      self.assertEqual(len(mici._training_guide._steps), 5)

      tici._on_completed_training()
      self.assertEqual(params.get("CompletedTrainingVersion"), training_version)
      self.assertEqual(params.get("CompletedTrainingVersionSP"), training_version_sp)

      self.assertTrue(OnboardingWindow().completed)
      self.assertTrue(MiciOnboardingWindow(lambda: None).completed)
