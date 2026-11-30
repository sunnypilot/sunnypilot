"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

from unittest import mock

import numpy as np
import raylib_nb as rl

from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.sunnypilot.onroad import blendful
from openpilot.selfdrive.ui.sunnypilot.onroad.blendful import BlendfulRenderer
from openpilot.selfdrive.ui.sunnypilot.ui_state import UIStateSP
from openpilot.selfdrive.ui.ui_state import ui_state

CENTER = np.array([[100, 200], [110, 100], [150, 100], [160, 200]], dtype=np.float32)


class TestBlendfulReadout(OpenpilotTestCase):
  def setUp(self):
    super().setUp()
    renderer = object.__new__(BlendfulRenderer)
    renderer._readout = True
    renderer._rect_relative = False
    renderer._center_points = CENTER
    renderer._trust = 1.0
    self.renderer = renderer
    self.lines, self.readouts = [], []
    patchers = (
      mock.patch.object(UIStateSP, 'lateral_active', staticmethod(lambda _ui_state: True)),
      mock.patch.object(blendful, 'draw_polygon', lambda rect, points, color=None: self.lines.append(points)),
      mock.patch.object(BlendfulRenderer, '_color', lambda _renderer, rgb, alpha: None),
      mock.patch.object(BlendfulRenderer, '_draw_readout', lambda _renderer, rect: self.readouts.append(rect)),
      mock.patch.object(ui_state, 'blendful_readout', True),
    )
    for patcher in patchers:
      patcher.start()
      self.addCleanup(patcher.stop)

  def _draw(self, readout_setting: bool):
    ui_state.blendful_readout = readout_setting
    self.lines.clear()
    self.readouts.clear()
    self.renderer.draw(rl.Rectangle(0, 0, 536, 240))

  def test_readout_shown_when_setting_on(self):
    self._draw(readout_setting=True)
    assert len(self.lines) == 1
    assert len(self.readouts) == 1

  def test_readout_hidden_when_setting_off_keeps_center_line(self):
    self._draw(readout_setting=False)
    assert len(self.lines) == 1
    assert len(self.readouts) == 0
