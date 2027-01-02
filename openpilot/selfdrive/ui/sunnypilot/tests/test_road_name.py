"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import unittest
from types import SimpleNamespace as NS
from unittest.mock import patch

from openpilot.system.ui.lib import application as app
from openpilot.selfdrive.ui.sunnypilot.onroad import road_name


class TestRoadName(unittest.TestCase):
  def setUp(self):
    self.base = app.rl.Font()
    self.ui = app.gui_app
    self.enterContext(patch.object(self.ui, "_fonts", {app.FontWeight.SEMI_BOLD: self.base}))
    self.enterContext(patch.object(self.ui, "_font_chars", set(map(chr, range(32, 127)))))
    self.enterContext(patch.object(self.ui, "_road_font", None, create=True))
    self.enterContext(patch.object(self.ui, "_road_text", "", create=True))
    self.enterContext(patch.object(app.rl, "set_texture_filter"))
    self.enterContext(patch.object(app.rl, "get_font_default", return_value=NS(texture=NS(id=0))))
    self.load = self.enterContext(patch.object(app.rl, "load_font_ex"))
    self.unload = self.enterContext(patch.object(app.rl, "unload_font"))
    self.enterContext(patch.object(app.multilang, "requires_font_fallback", return_value=False))

  def test_latin_roads_and_reuse(self):
    self.assertIs(self.ui.road_name_font("Main Street"), self.base)
    self.load.assert_not_called()
    for label in ("Đường Nguyễn Huệ", "Ulica Świętokrzyska"):
      self.load.side_effect = lambda path, size, points, count: NS(texture=NS(id=3), glyphCount=count)
      font = self.ui.road_name_font(label)
      path, _, points, count = self.load.call_args.args
      self.assertTrue(path.endswith("Inter-SemiBold.ttf"))
      self.assertEqual(set(points), set(map(ord, label + ".?")))
      self.assertEqual(count, len(points))
      self.assertIs(self.ui.road_name_font(label), font)
    self.assertEqual(self.load.call_count, 2)
    self.assertEqual(self.unload.call_count, 1)

  def test_road_script_is_independent_of_ui_language(self):
    label = "강남대로"
    partial = NS(texture=NS(id=2), glyphCount=2)
    complete = NS(texture=NS(id=3), glyphCount=len(set(label + ".?")))
    self.load.side_effect = [partial, complete]
    with patch.object(app.multilang, "requires_font_fallback", return_value=True), patch.object(self.ui, "fallback_font") as fallback:
      font = self.ui.road_name_font(label)
      self.assertIs(font, complete)
      self.assertIs(app.font_fallback(font), complete)
      self.assertIs(app.font_fallback(self.base), fallback.return_value)
    self.assertTrue(self.load.call_args.args[0].endswith('unifont.otf'))
    self.unload.assert_called_once_with(partial)

  def test_failed_load_never_frees_borrowed_font_or_retries_each_frame(self):
    self.load.return_value = NS(texture=NS(id=0), glyphCount=0)
    for _ in range(3):
      self.assertIs(self.ui.road_name_font("Đường"), self.base)
    self.assertEqual(self.load.call_count, 2)
    self.unload.assert_not_called()

  def test_shutdown_releases_only_owned_road_font(self):
    custom = NS(texture=NS(id=3), glyphCount=6)
    self.load.return_value = custom
    self.ui.road_name_font("강남대로")
    with patch.object(self.ui, "_textures", {}), patch.object(self.ui, "_fallback_fonts", {}), \
         patch.object(self.ui, "close_ffmpeg"), patch.object(app, "PC", True), \
         patch.object(app.rl, "is_window_ready", return_value=True), patch.object(app.rl, "close_window"):
      self.ui.close()
    self.assertIsNone(self.ui.road_font)
    self.assertEqual(sum(call.args[0] is custom for call in self.unload.call_args_list), 1)

  def test_compose_before_fitting_and_draw_with_same_font(self):
    widget = road_name.RoadNameRenderer()
    widget.road_name = "Nguye\u0302\u0303n " + "a" * 200
    custom = NS(texture=NS(id=7))
    with patch.object(road_name, "ui_state", NS(road_name_toggle=True)), \
         patch.object(self.ui, "road_name_font", return_value=custom) as select, \
         patch.object(road_name, "measure_text_cached", side_effect=lambda f, text, size: NS(x=20*len(text), y=42)) as measure, \
         patch.object(app.rl, "draw_rectangle_rounded"), patch.object(app.rl, "draw_text_ex") as draw:
      widget._render(app.rl.Rectangle(0, 0, 340, 100))
    self.assertTrue(select.call_args.args[0].startswith("Nguyễn"))
    self.assertTrue(all(call.args[0] is custom for call in measure.call_args_list))
    self.assertIs(draw.call_args.args[0], custom)
    self.assertTrue(draw.call_args.args[1].endswith("..."))
    self.assertLessEqual(20 * len(draw.call_args.args[1]), 280)
