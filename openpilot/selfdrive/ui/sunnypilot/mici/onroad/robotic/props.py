"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math

import raylib_nb as rl


def _v(x: float, y: float) -> rl.Vector2:
  return rl.Vector2(x, y)


def _c(color: tuple[int, int, int], alpha: float) -> rl.Color:
  return rl.Color(color[0], color[1], color[2], int(max(0.0, min(1.0, alpha)) * 255))


def _white(alpha: float) -> rl.Color:
  return rl.Color(255, 255, 255, int(max(0.0, min(1.0, alpha)) * 255))


def _fade(color: tuple[int, int, int], amount: float) -> rl.Color:
  # Dim toward black at full opacity: overlapping strokes of a glyph must not seam.
  a = max(0.0, min(1.0, amount))
  return rl.Color(int(color[0] * a), int(color[1] * a), int(color[2] * a), 255)


def draw_capsule(a: rl.Vector2, b: rl.Vector2, thickness: float, color: rl.Color) -> None:
  """Stroke with round caps, so no prop ever ends in a corner."""
  rl.draw_line_ex(a, b, thickness, color)
  r = max(0.8, thickness * 0.5)
  rl.draw_circle(int(a.x), int(a.y), r, color)
  rl.draw_circle(int(b.x), int(b.y), r, color)


def bezier_points(p0: rl.Vector2, p1: rl.Vector2, p2: rl.Vector2, p3: rl.Vector2, n: int = 20) -> list[rl.Vector2]:
  pts: list[rl.Vector2] = []
  for i in range(n + 1):
    u = i / n
    iu = 1.0 - u
    x = iu ** 3 * p0.x + 3.0 * iu * iu * u * p1.x + 3.0 * iu * u * u * p2.x + u ** 3 * p3.x
    y = iu ** 3 * p0.y + 3.0 * iu * iu * u * p1.y + 3.0 * iu * u * u * p2.y + u ** 3 * p3.y
    pts.append(_v(x, y))
  return pts


def ellipse_points(cx: float, cy: float, rx: float, ry: float, rot: float = 0.0, n: int = 40) -> list[rl.Vector2]:
  c, s = math.cos(rot), math.sin(rot)
  pts: list[rl.Vector2] = []
  for i in range(n):
    a = (i / n) * math.tau
    x, y = rx * math.cos(a), ry * math.sin(a)
    pts.append(_v(cx + x * c - y * s, cy + x * s + y * c))
  return pts


def fill_polygon(pts: list[rl.Vector2], color: rl.Color) -> None:
  if len(pts) < 3:
    return
  cx = sum(p.x for p in pts) / len(pts)
  cy = sum(p.y for p in pts) / len(pts)
  fan = [_v(cx, cy), *reversed(pts), pts[0]]
  rl.draw_triangle_fan(fan, len(fan), color)


def heart_points(cx: float, cy: float, radius: float, n: int = 40) -> list[rl.Vector2]:
  scale = radius / 16.0
  pts: list[rl.Vector2] = []
  for i in range(n):
    ang = (i / n) * math.tau
    s = math.sin(ang)
    hx = 16.0 * s * s * s
    hy = -(13.0 * math.cos(ang) - 5.0 * math.cos(2.0 * ang) - 2.0 * math.cos(3.0 * ang) - math.cos(4.0 * ang)) - 2.2
    pts.append(_v(cx + hx * scale, cy + hy * scale))
  return pts


def draw_heart(cx: float, cy: float, radius: float, color: rl.Color) -> None:
  fill_polygon(heart_points(cx, cy, radius), color)


def headphone_anchor(cy: float, eye_w: float, eye_h: float, spacing: float, mirror: float = 1.0) -> tuple[float, float, float]:
  """Cup offset from centre, cup centre y, and the band's crown y, shared with the layout tests."""
  return spacing * 0.5 + eye_w * 0.5 - 4.0, cy + 18.0 * mirror, cy - eye_h * 1.02 * mirror


def nightcap_geometry(top_y: float, amount: float, mirror: float = 1.0) -> tuple[float, float]:
  y0 = top_y + (1.0 - amount) * 26.0 * mirror
  return y0, y0 - 22.0 * amount * mirror


def draw_headphones(cx: float, cy: float, eye_w: float, eye_h: float, spacing: float, amount: float,
                    color: tuple[int, int, int], t: float, mirror: float = 1.0, beat: float = 0.0,
                    layer: str = "all") -> None:
  """Cushioned over-ear headphones: the band is drawn behind the eyes, the cups in front."""
  if amount < 0.02:
    return
  drop = (1.0 - amount) * -64.0 * mirror
  wobble = math.sin(t * 2.2) * 1.0 * amount
  cup_off, cup_y, crown_y = headphone_anchor(cy, eye_w, eye_h, spacing, mirror)
  cup_y += drop
  left_x = cx - cup_off * mirror
  right_x = cx + cup_off * mirror

  # One continuous curve from cup to cup, so the band is never a floating arc.
  band = bezier_points(_v(left_x, cup_y - 14.0 * mirror), _v(cx - eye_w * 0.60 + wobble, crown_y + drop),
                       _v(cx + eye_w * 0.60 + wobble, crown_y + drop), _v(right_x, cup_y - 14.0 * mirror), 34)

  if layer in ("all", "band"):
    thickness = 10.0 + 0.7 * beat
    for i in range(len(band) - 1):
      draw_capsule(band[i], band[i + 1], thickness, _fade(color, 0.97 * amount))
    for i in range(len(band) - 1):
      draw_capsule(_v(band[i].x, band[i].y - 3.0 * mirror), _v(band[i + 1].x, band[i + 1].y - 3.0 * mirror),
                   2.6, _white(0.16 * amount))

  if layer == "band":
    return

  cup_scale = 1.0 + 0.05 * beat
  for side in (-1.0, 1.0):
    cup_x = cx + side * cup_off * mirror
    rl.draw_circle_gradient(_v(cup_x, cup_y), 38.0 * cup_scale, _c(color, 0.14 * amount), _c(color, 0.0))
    draw_capsule(_v(cup_x, cup_y - 9.0 * cup_scale), _v(cup_x, cup_y + 9.0 * cup_scale), 38.0 * cup_scale, _fade(color, 0.90 * amount))
    draw_capsule(_v(cup_x + side * 6.0 * mirror, cup_y - 7.0 * cup_scale), _v(cup_x + side * 6.0 * mirror, cup_y + 7.0 * cup_scale),
                 18.0 * cup_scale, _fade(color, 0.50 * amount))
    draw_capsule(_v(cup_x - side * 6.0, cup_y - 16.0 * mirror), _v(cup_x - side * 6.0, cup_y - 3.0 * mirror),
                 3.0, _white(0.30 * amount))


def draw_nightcap(cx: float, top_y: float, width: float, amount: float,
                  color: tuple[int, int, int], t: float, mirror: float = 1.0) -> None:
  """Droopy stocking cap: soft cone that curls to one side, band and pom included."""
  if amount < 0.02:
    return
  y0, tip_y = nightcap_geometry(top_y, amount, mirror)
  sway = math.sin(t * 1.3) * 5.0
  peak = 50.0 * amount
  tip = _v(cx + width * 0.55 + sway, tip_y)
  base_y = y0 - 5.0 * mirror
  half = width * 0.31

  # Soft cone with a flat base: a stocking cap, not a ball.
  left = bezier_points(_v(cx - half, base_y), _v(cx - half * 0.95, base_y - peak * 0.55 * mirror),
                       _v(cx - width * 0.05, base_y - peak * 0.92 * mirror), tip, 16)
  right = bezier_points(tip, _v(cx + width * 0.18, base_y - peak * 0.55 * mirror),
                        _v(cx + half * 0.9, base_y - peak * 0.18 * mirror), _v(cx + half, base_y), 16)
  skirt = [_v(cx + half * math.cos(a), base_y + half * 0.10 * math.sin(a))
           for a in (math.pi * i / 10.0 for i in range(11))]
  fill_polygon(left + right + skirt, _fade(color, 0.95 * amount))

  rl.draw_rectangle_rounded(rl.Rectangle(cx - width * 0.36, y0 - 5.0 * mirror, width * 0.72, 10.0), 0.95, 14, _white(0.92 * amount))
  rl.draw_circle_gradient(_v(tip.x, tip.y), 18.0 * amount, _white(0.20 * amount), _white(0.0))
  rl.draw_circle(int(tip.x), int(tip.y), 10.0 * amount, _white(0.95 * amount))


def draw_floating_hearts(cx: float, y: float, amount: float, color: tuple[int, int, int], t: float) -> None:
  if amount < 0.02:
    return
  for idx, dx in enumerate((-70.0, 0.0, 70.0)):
    phase = (t * 0.9 + idx * 0.33) % 1.0
    fade = math.sin(phase * math.pi) * amount
    hx = cx + dx + math.sin(phase * math.tau) * 7.0
    hy = y - phase * 34.0
    draw_heart(hx, hy, 9.0 + 2.0 * fade, _fade(color, fade))


def draw_z(cx: float, cy: float, size: float, color: rl.Color) -> None:
  """One continuous rounded Z: the diagonal grows out of the bars, so no stub pokes past a corner."""
  stroke = max(2.4, size * 0.18)
  top, bottom = cy - size * 0.5 + stroke * 0.5, cy + size * 0.5 - stroke * 0.5
  left, right = cx - size * 0.5 + stroke * 0.5, cx + size * 0.5 - stroke * 0.5
  draw_capsule(_v(left, top), _v(right, top), stroke, color)
  draw_capsule(_v(right, top), _v(left, bottom), stroke, color)
  draw_capsule(_v(left, bottom), _v(right, bottom), stroke, color)


def draw_floating_zzz(cx: float, y: float, amount: float, color: tuple[int, int, int], t: float) -> None:
  if amount < 0.02:
    return
  for idx, size in enumerate((16.0, 22.0)):
    phase = (t * 0.42 + idx * 0.5) % 1.0
    fade = math.sin(phase * math.pi) * amount
    draw_z(cx + phase * 24.0 + math.sin(phase * math.tau) * 5.0, y - phase * 46.0, size, _fade(color, 0.85 * fade))


def draw_note(cx: float, cy: float, r: float, color: rl.Color) -> None:
  fill_polygon(ellipse_points(cx, cy, r * 0.92, r * 0.66, rot=-0.35, n=28), color)
  stem_x = cx + r * 0.72
  stem_top = cy - r * 2.6
  draw_capsule(_v(stem_x, cy), _v(stem_x, stem_top), max(2.2, r * 0.34), color)
  flag = bezier_points(_v(stem_x, stem_top), _v(stem_x + r * 0.9, stem_top - r * 0.05),
                       _v(stem_x + r * 1.2, stem_top + r * 0.75), _v(stem_x + r * 1.35, stem_top + r * 1.5), 12)
  for i in range(len(flag) - 1):
    draw_capsule(flag[i], flag[i + 1], max(2.2, r * 0.34), color)


def draw_floating_notes(rect: rl.Rectangle, amount: float, color: tuple[int, int, int], t: float, beat: float) -> None:
  if amount < 0.02:
    return
  specs = (
    (rect.x + 54.0, 0.0, 1.0),
    (rect.x + rect.width - 54.0, 0.5, -1.0),
    (rect.x + 92.0, 0.28, 0.8),
    (rect.x + rect.width - 92.0, 0.76, -0.8),
  )
  for base_x, phase_off, sway in specs:
    phase = (t * 0.42 + phase_off) % 1.0
    fade = math.sin(phase * math.pi) * amount
    nx = base_x + math.sin(phase * math.tau) * 11.0 * sway
    ny = rect.y + 168.0 - phase * 104.0
    draw_note(nx, ny, (7.0 + 2.2 * beat) * amount, _fade(color, 0.85 * fade))


def draw_sparkle(cx: float, cy: float, size: float, alpha: float) -> None:
  """Four soft petals instead of a hard cross, so the glint reads as light, not geometry."""
  pts: list[rl.Vector2] = []
  for i in range(48):
    a = (i / 48.0) * math.tau
    r = size * (0.34 + 0.66 * abs(math.cos(2.0 * a)) ** 1.35)
    pts.append(_v(cx + math.cos(a) * r, cy + math.sin(a) * r))
  rl.draw_circle_gradient(_v(cx, cy), size * 1.35, _white(0.30 * alpha), _white(0.0))
  fill_polygon(pts, _white(0.9 * alpha))


def draw_speed_lines(rect: rl.Rectangle, color: rl.Color, alpha: float, t: float) -> None:
  for i in range(4):
    phase = (t * 4.5 + i * 0.25) % 1.0
    y = rect.y + 68.0 + i * 44.0
    line_len = 26.0 + 22.0 * math.sin(phase * math.pi)
    fade = 0.67 * math.sin(phase * math.pi) * alpha
    col = _fade((color.r, color.g, color.b), fade)
    lx = rect.x + 12.0 + (1.0 - phase) * 28.0
    rx = rect.x + rect.width - 12.0 - (1.0 - phase) * 28.0
    draw_capsule(_v(lx, y), _v(lx + line_len, y), 3.5, col)
    draw_capsule(_v(rx - line_len, y), _v(rx, y), 3.5, col)


def draw_edge_glow(rect: rl.Rectangle, side: int, color: rl.Color, alpha: float) -> None:
  glow_w = 56
  clear = rl.Color(color.r, color.g, color.b, 0)
  if side < 0:
    rl.draw_rectangle_gradient_h(int(rect.x), int(rect.y), glow_w, int(rect.height), color, clear)
  else:
    rl.draw_rectangle_gradient_h(int(rect.x + rect.width - glow_w), int(rect.y), glow_w, int(rect.height), clear, color)
