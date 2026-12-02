"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math

import raylib_nb as rl

from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.music_analyzer import NUM_BANDS, MusicState
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.scene import groove_prism_color
from openpilot.system.ui.lib.application import gui_app

class MusicVisualizerRenderer:
  """Ambient bass aura and a 12-band pill equalizer along the bottom edge."""

  def __init__(self):
    dt = 1.0 / max(gui_app.target_fps, 1)
    self._alpha = FirstOrderFilter(0.0, 0.16, dt)
    self._bar_filters = [FirstOrderFilter(0.0, 0.06, dt) for _ in range(NUM_BANDS)]

  def render_background(self, rect: rl.Rectangle, music: MusicState, active: bool) -> float:
    alpha = self._alpha.update(1.0 if active else 0.0)
    if alpha < 0.01:
      return 0.0

    t = rl.get_time()
    cr, cg, cb = groove_prism_color(t)

    aura_r = 140.0 + 75.0 * music.beat_pulse + 35.0 * music.energy
    rl.draw_circle_gradient(
      rl.Vector2(rect.x + rect.width / 2.0, rect.y + rect.height + 10.0),
      aura_r,
      rl.Color(cr, cg, cb, int((42 + 52 * music.beat_pulse) * alpha)),
      rl.Color(cr, cg, cb, 0),
    )

    total_w = rect.width - 76.0
    gap = 10.0
    bar_w = (total_w - gap * (NUM_BANDS - 1)) / NUM_BANDS
    start_x = rect.x + (rect.width - total_w) / 2.0
    base_y = rect.y + rect.height - 8.0
    max_bar_h = 44.0

    for i in range(NUM_BANDS):
      raw_level = music.bands[i] if i < len(music.bands) else 0.0
      wave = 0.14 + 0.10 * math.sin(t * 5.0 + i * 0.65)
      beat_lift = music.beat_pulse * (0.28 if i < 6 else 0.16)
      level = self._bar_filters[i].update(min(1.0, max(wave, raw_level + beat_lift)))
      bar_h = max(8.0, level * max_bar_h)

      bx = start_x + i * (bar_w + gap)
      by = base_y - bar_h

      frac = i / max(1, NUM_BANDS - 1)
      br = int(min(255, cr * (1.0 - frac * 0.25) + 255 * frac * 0.25))
      bg = int(min(255, cg * (1.0 - frac * 0.30) + 120 * frac * 0.30))
      bb = int(min(255, cb * 0.85 + 255 * 0.15))

      if level > 0.35:
        rl.draw_circle_gradient(
          rl.Vector2(bx + bar_w / 2.0, by + 4.0),
          bar_w * 1.15,
          rl.Color(br, bg, bb, int(75 * level * alpha)),
          rl.Color(br, bg, bb, 0),
        )

      rl.draw_rectangle_rounded(
        rl.Rectangle(bx, by, bar_w, bar_h), 0.9, 10,
        rl.Color(br, bg, bb, int((155 + 90 * level) * alpha)),
      )

    return alpha
