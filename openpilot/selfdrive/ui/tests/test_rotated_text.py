"""Exercise the software renderer's finite framebuffer pool in a hidden window."""
import unittest
from unittest.mock import patch

import numpy as np
import raylib_nb as rl


class TestRotatedText(unittest.TestCase):
  def test_more_labels_than_framebuffers(self):
    from openpilot.selfdrive.ui.sunnypilot.onroad import developer_ui as ui

    labels = ("m", "km/h", "mph", "m/s^2", "deg", "Nm", "rpm", "kW", "V", "psi")
    rl.set_config_flags(rl.ConfigFlags.FLAG_WINDOW_HIDDEN)
    rl.init_window(600, 200, "rotated label test")
    self.addCleanup(ui.gui_app.close)
    font = rl.get_font_default()
    unload = rl.unload_render_texture

    def release(target):
      self.assertTrue(rl.is_window_ready())
      unload(target)

    def draw(i, text):
      ui.draw_text_rotated(font, text, rl.Vector2(60 * i + 5, 180), -90., 20, rl.WHITE)

    with patch.object(rl, "unload_render_texture", side_effect=release) as released:
      rl.begin_drawing()
      try:
        rl.clear_background(rl.BLACK)
        for i, label in enumerate(labels[:6]):
          draw(i, label)
        for i, label in enumerate(labels[:6]):
          draw(i, label)
        released.assert_not_called()  # The current set stays warm.
        for i, label in enumerate(labels[6:], 6):
          draw(i, label)

        rl.cpu.target_raylib()
        screen = rl.cpu.screen().copy()
        for i, label in enumerate(labels):
          rows, cols = np.nonzero(screen[:, 60 * i:60 * (i + 1), 0])
          self.assertTrue(rows.size, label)
          if label == "km/h":
            self.assertGreater(np.ptp(rows), np.ptp(cols))  # vertical, not horizontal

        with patch.object(rl, "load_render_texture", return_value=rl.RenderTexture()):
          draw(0, "failed")
        with patch.object(rl, "_orig_draw_text_ex", side_effect=RuntimeError, create=True), self.assertRaises(RuntimeError):
          draw(0, "interrupted")
        rl.cpu.target_raylib()
        np.testing.assert_array_equal(rl.cpu.screen(), screen)
        rl.draw_rectangle(0, 0, 2, 2, rl.WHITE)
        rl.cpu.target_raylib()
        self.assertTrue(np.any(rl.cpu.screen() != screen))  # Restored the drawing target.
      finally:
        rl.end_drawing()
      ui.gui_app.close()
      self.assertEqual(released.call_count, len(labels) + 1)  # Includes the interrupted draw.
      self.assertFalse(ui._rotated_text_cache)
