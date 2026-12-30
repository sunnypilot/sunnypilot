"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import numpy as np
import raylib_nb as rl
from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.common.realtime import DT_MDL
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.selfdrive.ui.sunnypilot.ui_state import UIStateSP
from openpilot.sunnypilot.modeld_v2.blendful import LANE_WIDTH_CLIP
from openpilot.system.ui.lib.polygon import draw_polygon

BLENDFUL_COLOR = (0, 200, 255)


class BlendfulRenderer:
  def __init__(self, rect_relative: bool = False):
    self._rect_relative = rect_relative
    self._center_points = np.empty((0, 2), dtype=np.float32)
    self._trust = 0.0
    self._alpha = FirstOrderFilter(0.0, 0.3, DT_MDL)

  def update(self, renderer, max_idx: int, *map_args) -> None:
    blendful = ui_state.sm['modelDataV2SP']
    if ui_state.sm.updated['modelDataV2SP']:
      self._alpha.update(float(blendful.blendfulTrust > 0.0))
      if blendful.blendfulTrust > 0.0:
        self._trust = blendful.blendfulTrust

    left, right = renderer._lane_lines[1].raw_points, renderer._lane_lines[2].raw_points
    stds = list(ui_state.sm['modelV2'].laneLineStds)
    if self._alpha.x < 0.01 or len(left) == 0 or len(right) != len(left) or len(stds) < 3:
      self._center_points = np.empty((0, 2), dtype=np.float32)
      return

    l_prob, r_prob = blendful.blendfulLeftProb, blendful.blendfulRightProb
    if blendful.blendfulTrust > 0.0 and l_prob + r_prob > 0.0:
      half_width = np.clip(right[:, 1] - left[:, 1], *LANE_WIDTH_CLIP) / 2 if l_prob * r_prob > 0.5 else blendful.blendfulLaneWidth / 2
      l_var = stds[1] ** 2 / max(l_prob, 1e-4)
      r_var = stds[2] ** 2 / max(r_prob, 1e-4)
      center = left.copy()
      center[:, 1] = (r_var * (left[:, 1] + half_width) + l_var * (right[:, 1] - half_width)) / (l_var + r_var)
      self._center_points = renderer._map_line_to_polygon(center, 0.15, 0.0, max_idx, *map_args)

  def _color(self, rgb, alpha: float) -> rl.Color:
    return rl.Color(*rgb, int(alpha * self._alpha.x))

  def draw(self, rect: rl.Rectangle) -> None:
    if not UIStateSP.lateral_active(ui_state):
      return
    if self._center_points.size and self._trust > 0.05:
      points = self._center_points + (rect.x, rect.y) if self._rect_relative else self._center_points
      draw_polygon(rect, points, self._color(BLENDFUL_COLOR, np.clip(self._trust, 0.2, 1.0) * 255))
