"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math

import raylib_nb as rl

from openpilot.cereal import log
from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.selfdrive.ui.onroad.alert_renderer import Alert, get_alert
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import FontWeight, TextAlignment, gui_app
from openpilot.system.ui.widgets.label import UnifiedLabel

AlertStatus = log.SelfdriveState.AlertStatus


class RoboticAlertOverlay:
  """Alert text that fades in from the top edge, leaving the face unobstructed below."""

  def __init__(self):
    dt = 1.0 / max(gui_app.target_fps, 1)
    self._prev_alert: Alert | None = None
    self._alpha_filter = FirstOrderFilter(0.0, 0.05, dt)

    self._text1_label = UnifiedLabel(
      text="",
      font_size=40,
      font_weight=FontWeight.DISPLAY,
      alignment=TextAlignment.CENTER,
      line_height=0.9,
    )
    self._text2_label = UnifiedLabel(
      text="",
      font_size=24,
      font_weight=FontWeight.MEDIUM,
      alignment=TextAlignment.CENTER,
      line_height=0.95,
    )

  def get_alert(self) -> Alert | None:
    alert = get_alert(ui_state.sm)
    if gui_app.sunnypilot_ui():
      ui_state.onroad_brightness_handle_alerts(ui_state, alert)
    return alert

  def render(self, rect: rl.Rectangle, alert: Alert | None) -> float:
    """Render the top alert text and return its alpha so the caller can make room for it."""
    alpha = self._alpha_filter.update(1.0 if alert is not None else 0.0)
    if alert is not None:
      self._prev_alert = alert
    elif alpha > 0.02 and self._prev_alert is not None:
      alert = self._prev_alert
    else:
      self._prev_alert = None
      return 0.0

    is_critical = alert.status == AlertStatus.critical
    is_prompt = alert.status == AlertStatus.userPrompt
    t = rl.get_time()
    slide = (1.0 - alpha) * -20.0

    # Feathered scrims only: no box, no band, no hard edge on the 240 px panel.
    rl.draw_rectangle_gradient_v(int(rect.x), int(rect.y - 4), int(rect.width), 86,
                                 rl.Color(0, 0, 0, int(140 * alpha)), rl.Color(0, 0, 0, 0))
    if is_critical:
      pulse = 0.60 + 0.40 * (0.5 + 0.5 * math.sin(t * 13.0))
      rl.draw_rectangle_gradient_v(int(rect.x), int(rect.y - 4), int(rect.width), 92,
                                   rl.Color(206, 6, 24, int(58 * alpha * pulse)), rl.Color(206, 6, 24, 0))
    elif is_prompt:
      rl.draw_rectangle_gradient_v(int(rect.x), int(rect.y - 4), int(rect.width), 86,
                                   rl.Color(236, 108, 12, int(46 * alpha)), rl.Color(236, 108, 12, 0))

    self._draw_alert_text(rect, alert, alpha, slide, is_critical)
    return alpha

  def _draw_alert_text(self, rect: rl.Rectangle, alert: Alert, alpha: float, slide: float,
                       critical: bool) -> None:
    text1 = alert.text1.lower()
    text2 = alert.text2.lower()
    top = rect.y + 8.0 + slide

    if critical:
      font1 = 34 if len(text1) <= 18 else (29 if len(text1) <= 25 else 24)
      color1 = rl.Color(255, 104, 112, int(250 * alpha))
    elif alert.status == AlertStatus.userPrompt:
      font1 = 32 if len(text1) <= 20 else 27
      color1 = rl.Color(255, 206, 158, int(248 * alpha))
    else:
      font1 = 31 if len(text1) <= 22 else 25
      color1 = rl.Color(255, 255, 255, int(248 * alpha))

    margin_x = 26.0
    w = rect.width - margin_x * 2.0

    self._text1_label.set_text(text1)
    self._text1_label.set_font_size(font1)
    self._text1_label.set_text_color(color1)
    self._text1_label.render(rl.Rectangle(rect.x + margin_x, top, w, font1 + 4.0))

    if text2:
      font2 = 24 if len(text2) <= 30 else 20
      self._text2_label.set_text(text2)
      self._text2_label.set_font_size(font2)
      self._text2_label.set_text_color(rl.Color(255, 255, 255, int(185 * alpha)))
      self._text2_label.render(rl.Rectangle(rect.x + margin_x, top + font1 * 0.92, w, font2 + 6.0))
