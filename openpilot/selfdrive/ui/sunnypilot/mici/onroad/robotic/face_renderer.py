"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math

import raylib_nb as rl

from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.props import (
  draw_capsule,
  draw_edge_glow,
  draw_floating_hearts,
  draw_floating_notes,
  draw_floating_zzz,
  draw_headphones,
  draw_nightcap,
  draw_sparkle,
  draw_speed_lines,
  fill_polygon,
  heart_points,
)
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.scene import (
  EyeGlyph,
  MouthGlyph,
  Pose,
  SpringBus,
  clamp,
)


def _rotated(x: float, y: float, ca: float, sa: float) -> tuple[float, float]:
  return x * ca - y * sa, x * sa + y * ca


class ProceduralFaceRenderer:
  """Spring-driven, prop-wearing face renderer for the 536x240 MICI OLED."""

  def __init__(self):
    self._bus = SpringBus()
    self._first_frame = True
    self._glyph: EyeGlyph | None = None
    self._pop_start = -1.0

  def render(self, rect: rl.Rectangle, target: Pose, alpha: float = 1.0, y_shift: float = 0.0) -> None:
    if alpha < 0.01:
      return

    now = rl.get_time()
    if self._first_frame:
      self._bus.snap(target)
      self._first_frame = False
      dt = 0.0
    else:
      dt = max(0.0, min(0.1, now - self._last_t))
    self._last_t = now

    p = self._bus.step(target, dt)
    t = now

    # A short squash-pop masks the instant eye-glyph swap when the mood changes.
    if self._glyph is not None and target.glyph != self._glyph:
      self._pop_start = now
    self._glyph = target.glyph
    pop = 1.0
    pop_t = now - self._pop_start
    if 0.0 <= pop_t < 0.22:
      pop = 1.0 + 0.09 * math.sin(math.pi * pop_t / 0.22)

    pulse = 1.0
    if p.pulse > 0.0:
      pulse = 0.80 + 0.20 * (0.5 + 0.5 * math.sin(t * p.pulse * math.tau))
    eff = clamp(alpha, 0.0, 1.0)
    # Pulse in brightness, never in alpha: translucent overlapping strokes would seam.
    color = (int(p.color[0] * pulse * eff), int(p.color[1] * pulse * eff), int(p.color[2] * pulse * eff))
    core = rl.Color(color[0], color[1], color[2], int(255 * eff))

    angle = math.pi * clamp(p.flip, 0.0, 1.0)
    ca, sa = math.cos(angle), math.sin(angle)
    mirror = 1.0 if ca >= 0.0 else -1.0
    vscale = max(0.10, abs(ca))

    squish = clamp(p.squish, -1.0, 1.0)
    squish_abs = abs(squish)

    if p.edge_glow > 0.02 and p.blind_spot_side != 0:
      draw_edge_glow(rect, p.blind_spot_side, rl.Color(255, 160, 30, int(145 * p.edge_glow * alpha)), p.edge_glow * alpha)
    if p.speed_lines > 0.02:
      draw_speed_lines(rect, core, p.speed_lines * eff, t)

    cx = rect.x + rect.width / 2.0 + p.lean + p.gaze_x * 0.18 + squish * 62.0
    cy = rect.y + rect.height / 2.0 - 8.0 + p.gaze_y * 0.12 + y_shift

    w = max(20.0, p.eye_w * p.scale_x) * pop
    h = max(16.0, p.eye_h * p.scale_y * vscale) * pop
    spacing = p.spacing * (1.0 - 0.22 * squish_abs)
    eye_top = cy - h * 0.5 * mirror

    # Crescent eyes sit low in their box, so the cap rides just above the visible arcs.
    cap_top = cy - h * 0.12 if p.glyph == EyeGlyph.CRESCENT else eye_top
    draw_nightcap(cx, cap_top, w * 1.02, p.nightcap, color, t, mirror)
    draw_headphones(cx, cy, w, h, spacing, p.headphones, color, t, mirror, p.beat, layer="band")

    eyes = []
    for side, is_right in ((-1.0, False), (1.0, True)):
      dx = side * spacing / 2.0
      dy = side * p.tilt * vscale
      ex, ey = _rotated(dx, dy, ca, sa)
      eyes.append((cx + ex, cy + ey, is_right))

    left_w = w * (1.0 - 0.36 * max(0.0, -squish)) * (1.0 - 0.14 * max(0.0, squish))
    left_h = h * (1.0 + 0.16 * max(0.0, -squish)) * (1.0 - 0.05 * max(0.0, squish))
    right_w = w * (1.0 - 0.36 * max(0.0, squish)) * (1.0 - 0.14 * max(0.0, -squish))
    right_h = h * (1.0 + 0.16 * max(0.0, squish)) * (1.0 - 0.05 * max(0.0, -squish))

    lid_a = p.lid_top if mirror > 0.0 else p.lid_bottom
    lid_b = p.lid_bottom if mirror > 0.0 else p.lid_top

    for ecx, ecy, is_right in eyes:
      ew, eh = (right_w, right_h) if is_right else (left_w, left_h)
      glyph = p.glyph
      arrow = 1.0 if glyph in (EyeGlyph.ARROW_LEFT, EyeGlyph.ARROW_RIGHT) else 0.0
      if p.arrow > 0.01 and p.blinker_side != 0:
        glyph = EyeGlyph.ARROW_LEFT if p.blinker_side < 0 else EyeGlyph.ARROW_RIGHT
        arrow = p.arrow
      if is_right and p.wink_right:
        glyph = EyeGlyph.CRESCENT
      lid_slant = p.slant * (1.0 if not is_right else -1.0)
      self._draw_eye(ecx, ecy, ew, eh, p.roundness, lid_a, lid_b, lid_slant, glyph, core, eff,
                     p.gaze_x, p.gaze_y, t, p.bloom, angle, arrow)

    draw_headphones(cx, cy, w, h, spacing, p.headphones, color, t, mirror, p.beat, layer="cups")

    if p.mouth != MouthGlyph.NONE:
      self._draw_mouth(cx, cy + h * 0.74 * mirror, p.mouth, core, mirror)

    if p.flip > 0.55:
      for i in range(3):
        phase = t * 1.6 + i * 2.1
        sx = cx + math.cos(phase) * w * 1.05
        sy = cy + math.sin(phase * 0.8) * h * 0.85
        draw_sparkle(sx, sy, 7.0 + 2.0 * math.sin(t * 6.0 + i), eff * min(1.0, (p.flip - 0.55) * 3.0))

    draw_floating_hearts(cx, cy - h * 0.62 * mirror, p.hearts, color, t)
    draw_floating_zzz(cx + w * 0.92, cy - h * 0.30 * mirror, p.zzz, color, t)
    draw_floating_notes(rect, p.notes, color, t, p.beat)

  def _draw_eye(self, cx: float, cy: float, w: float, h: float, roundness: float,
                lid_top: float, lid_bottom: float, lid_slant: float, glyph: EyeGlyph,
                color: rl.Color, alpha: float, gaze_x: float, gaze_y: float, t: float,
                bloom: float, view_angle: float, arrow: float) -> None:
    if glyph == EyeGlyph.STAR:
      self._draw_star_eye(cx, cy, min(w, h) * 0.48, color, alpha, t)
      return
    if glyph == EyeGlyph.HEART:
      self._draw_heart_eye(cx, cy, min(w, h) * 0.48, color, alpha)
      return
    if glyph == EyeGlyph.CRESCENT:
      self._draw_crescent_eye(cx, cy, w, h, color, alpha, view_angle)
      return
    if glyph in (EyeGlyph.ARROW_LEFT, EyeGlyph.ARROW_RIGHT):
      self._draw_arrow_eye(cx, cy, w, h, -1.0 if glyph == EyeGlyph.ARROW_LEFT else 1.0, color, alpha, t, arrow)
      if arrow > 0.92:
        return

    body_alpha = alpha * (1.0 - arrow)
    visible = max(0.10, 1.0 - lid_top - lid_bottom) * (1.0 - arrow)
    bloom_r = max(w, h) * 0.80 * (0.62 + 0.38 * max(visible, 0.1)) * bloom
    rl.draw_circle_gradient(rl.Vector2(cx, cy), bloom_r,
                            rl.Color(color.r, color.g, color.b, int(92 * visible)),
                            rl.Color(color.r, color.g, color.b, 0))

    core_rec = rl.Rectangle(cx - w / 2.0, cy - h / 2.0, w, h)
    body = rl.Color(color.r, color.g, color.b, int(255 * body_alpha))
    rl.draw_rectangle_rounded(core_rec, clamp(roundness, 0.15, 0.85), 24, body)

    ca, sa = math.cos(view_angle), math.sin(view_angle)

    glint_fade = (0.30 + 0.70 * visible) * (1.0 - arrow) * alpha
    gx = gaze_x * 0.16 + math.sin(t * 3.0) * 1.6
    gy = gaze_y * 0.14 + math.cos(t * 2.4) * 1.2 + lid_top * h * 0.30
    ox, oy = _rotated(-w * 0.16 + gx, -h * 0.30 + gy, ca, sa)
    gx_main = cx + ox
    gy_main = cy + oy
    rl.begin_scissor_mode(int(cx - w * 0.5) + 1, int(cy - h * 0.5) + 1, int(w) - 2, int(h) - 2)
    rl.draw_circle_gradient(rl.Vector2(gx_main + w * 0.06, gy_main + h * 0.04), max(w, h) * 0.21,
                            rl.Color(255, 255, 255, int(66 * glint_fade)),
                            rl.Color(255, 255, 255, 0))
    rl.end_scissor_mode()
    rl.draw_rectangle_rounded(
      rl.Rectangle(gx_main - w * 0.15, gy_main - h * 0.09, w * 0.30, h * 0.18),
      0.95, 16, rl.Color(255, 255, 255, int(244 * glint_fade)),
    )
    sdx, sdy = _rotated(w * 0.19 + gx * 0.6, h * 0.21 + gy * 0.6, ca, sa)
    rl.draw_circle(int(cx + sdx), int(cy + sdy), max(3.5, min(w, h) * 0.058),
                   rl.Color(255, 255, 255, int(185 * glint_fade)))

    if glyph == EyeGlyph.SPARKLE_BOOST:
      draw_sparkle(cx, cy, min(w, h) * 0.22 * (0.85 + 0.25 * math.sin(t * 14.0)), alpha)
    if glyph == EyeGlyph.LASER_ALERT:
      rl.draw_rectangle_rounded(
        rl.Rectangle(cx - w * 0.36, cy - 5.0, w * 0.72, 10.0), 0.85, 12,
        rl.Color(255, 235, 235, int(215 * alpha)),
      )

    eye_top = cy - h / 2.0
    if lid_top > 0.02 or abs(lid_slant) > 0.5:
      self._draw_lid(cx, eye_top, w, h, lid_top, lid_slant, from_top=True)
    if lid_bottom > 0.02:
      self._draw_lid(cx, eye_top, w, h, lid_bottom, -lid_slant, from_top=False)

  def _draw_lid(self, cx: float, eye_top: float, w: float, h: float, cover: float,
                slant_deg: float, from_top: bool) -> None:
    """Slanted brow cut out of a fat round-capped capsule, so the lid edge is angled but never square."""
    covered = clamp(cover, 0.0, 0.92) * h
    thickness = covered + 44.0
    length = w + 12.0
    ang = math.radians(slant_deg if from_top else -slant_deg)
    dx, dy = math.cos(ang), math.sin(ang)
    px, py = -dy, dx
    edge_y = eye_top + covered if from_top else eye_top + h - covered
    sign = 1.0 if from_top else -1.0
    mx = cx - px * thickness * 0.5 * sign
    my = edge_y - py * thickness * 0.5 * sign
    draw_capsule(rl.Vector2(mx - dx * length * 0.5, my - dy * length * 0.5),
                 rl.Vector2(mx + dx * length * 0.5, my + dy * length * 0.5), thickness, rl.BLACK)

  def _draw_arrow_eye(self, cx: float, cy: float, w: float, h: float, direction: float,
                      color: rl.Color, alpha: float, t: float, amount: float) -> None:
    """Both eyes become rounded arrows that point where the car is about to go."""
    pulse = 1.0 + 0.09 * math.sin(t * 7.0)
    length = w * 0.80 * (0.58 + 0.42 * amount) * pulse
    thick = max(7.0, h * 0.28) * (0.62 + 0.38 * amount)
    tip_x = cx + direction * length * 0.5
    tail_x = cx - direction * length * 0.5
    head = length * 0.32
    col = rl.Color(color.r, color.g, color.b, int(255 * alpha * amount))
    glow = rl.Color(color.r, color.g, color.b, int(64 * alpha * amount))
    rl.draw_circle_gradient(rl.Vector2(tip_x, cy), thick * 1.7, glow, rl.Color(color.r, color.g, color.b, 0))
    draw_capsule(rl.Vector2(tail_x, cy), rl.Vector2(tip_x, cy), thick, col)
    draw_capsule(rl.Vector2(tip_x, cy), rl.Vector2(tip_x - direction * head, cy - head * 0.78), thick * 0.92, col)
    draw_capsule(rl.Vector2(tip_x, cy), rl.Vector2(tip_x - direction * head, cy + head * 0.78), thick * 0.92, col)

  def _draw_star_eye(self, cx: float, cy: float, outer_r: float, color: rl.Color, alpha: float, t: float) -> None:
    spin = math.sin(t * 7.0) * 0.10
    pts: list[rl.Vector2] = []
    for i in range(64):
      a = (i / 64.0) * math.tau + spin
      r = outer_r * (0.34 + 0.66 * abs(math.cos(2.0 * a)) ** 1.35)
      pts.append(rl.Vector2(cx + math.cos(a) * r, cy + math.sin(a) * r))

    rl.draw_circle_gradient(rl.Vector2(cx, cy), outer_r * 1.25,
                            rl.Color(color.r, color.g, color.b, int(90 * alpha)),
                            rl.Color(color.r, color.g, color.b, 0))
    fill_polygon(pts, color)

  def _draw_heart_eye(self, cx: float, cy: float, radius: float, color: rl.Color, alpha: float) -> None:
    rl.draw_circle_gradient(rl.Vector2(cx, cy), radius * 1.4,
                            rl.Color(color.r, color.g, color.b, int(92 * alpha)),
                            rl.Color(color.r, color.g, color.b, 0))
    fill_polygon(heart_points(cx, cy, radius), color)

  def _draw_crescent_eye(self, cx: float, cy: float, w: float, h: float, color: rl.Color,
                         alpha: float, view_angle: float) -> None:
    radius = min(w, h) * 0.36
    mirror = 1.0 if math.cos(view_angle) >= 0.0 else -1.0
    arc_cy = cy + radius * 0.94 * mirror
    start, end = (200.0, 340.0) if mirror > 0.0 else (20.0, 160.0)
    rl.draw_ring(rl.Vector2(cx, arc_cy), radius - 15.0, radius + 5.0, start, end, 30,
                 rl.Color(color.r, color.g, color.b, int(55 * alpha)))
    self._capped_ring(rl.Vector2(cx, arc_cy), radius - 10.0, radius, start + 2.0, end - 2.0, color)

  def _capped_ring(self, center: rl.Vector2, r0: float, r1: float, start: float, end: float,
                   color: rl.Color) -> None:
    rl.draw_ring(center, r0, r1, start, end, 30, color)
    mid = (r0 + r1) * 0.5
    cap = (r1 - r0) * 0.5
    for deg in (start, end):
      a = math.radians(deg)
      rl.draw_circle(int(center.x + mid * math.cos(a)), int(center.y + mid * math.sin(a)), cap, color)

  def _stroke_arc(self, cx: float, cy: float, radius: float, start: float, end: float,
                  thickness: float, color: rl.Color, mirror: float) -> None:
    s, e = (start, end) if mirror > 0 else (-end, -start)
    self._capped_ring(rl.Vector2(cx, cy), radius - thickness * 0.5, radius + thickness * 0.5, s, e, color)

  def _draw_mouth(self, cx: float, cy: float, mouth: MouthGlyph, color: rl.Color, mirror: float) -> None:
    if mouth == MouthGlyph.SMILE:
      self._stroke_arc(cx, cy - 10.0 * mirror, 20.0, 25.0, 155.0, 6.0, color, mirror)
    elif mouth == MouthGlyph.BIG_GRIN:
      self._stroke_arc(cx, cy - 12.0 * mirror, 23.0, 14.0, 166.0, 10.5, color, mirror)
    elif mouth == MouthGlyph.FROWN:
      self._stroke_arc(cx, cy + 16.0 * mirror, 20.0, 205.0, 335.0, 6.0, color, mirror)
    elif mouth == MouthGlyph.SURPRISED:
      rl.draw_ring(rl.Vector2(cx, cy + 2.0 * mirror), 9.0, 15.0, 0.0, 360.0, 26, color)
