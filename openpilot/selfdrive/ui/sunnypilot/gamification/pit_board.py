"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

import functools
import math
from datetime import datetime
from typing import Any

import numpy as np
import raylib_nb as rl

from openpilot.sunnypilot.gamification.models import METERS_PER_KM, METERS_PER_MILE
from openpilot.system.ui.lib.application import FontWeight, gui_app
from openpilot.system.ui.lib.text_measure import measure_text_cached

# Comma-four-native OLED Pit Board palette
PB_BLACK = rl.Color(0, 0, 0, 255)
PB_WHITE = rl.Color(246, 249, 252, 255)
PB_SOFT_WHITE = rl.Color(216, 224, 236, 255)
PB_EMERALD = rl.Color(16, 185, 129, 255)
PB_ORANGE = rl.Color(255, 126, 36, 255)
PB_CYAN = rl.Color(56, 189, 248, 255)
PB_GOLD = rl.Color(250, 204, 21, 255)
PB_MUTED = rl.Color(148, 163, 184, 255)
PB_DIM_WHITE = rl.Color(255, 255, 255, 62)
PB_CARD_BG = rl.Color(16, 20, 27, 255)
PB_CARD_RIM = rl.Color(48, 58, 74, 255)
PB_TERM_BG = rl.Color(7, 10, 15, 255)
PB_TRACK_BG = rl.Color(34, 42, 56, 255)
PB_DARK_CARD = PB_CARD_BG
PB_DARK_BORDER = PB_CARD_RIM
PB_WHITE_LINE = rl.Color(255, 255, 255, 34)

# Supersampled 9-slice squircle matching comma four Figma cards (offroad_alerts.py geometry)
_CARD_RADIUS = 36.0
_CARD_EXPONENT = 2.58
_CARD_SLICE = 48

_ACRONYMS = {"MADS", "DM", "24H", "PB", "V2", "V3", "V4", "AI", "5K", "10K", "50K", "100K"}


def hex_to_color(hex_str: str, fallback: rl.Color = PB_GOLD) -> rl.Color:
  s = (hex_str or "").lstrip("#")
  if len(s) != 6:
    return fallback
  try:
    return rl.Color(int(s[0:2], 16), int(s[2:4], 16), int(s[4:6], 16), 255)
  except ValueError:
    return fallback


def _tint_color(color: rl.Color, alpha: int) -> rl.Color:
  return rl.Color(color.r, color.g, color.b, max(0, min(255, int(alpha))))


def format_distance(meters: float, is_metric: bool) -> tuple[str, str]:
  if is_metric:
    val = meters / METERS_PER_KM
    unit = "km"
  else:
    val = meters / METERS_PER_MILE
    unit = "mi"
  if val >= 100.0:
    return f"{int(round(val)):,}", unit
  return f"{val:.1f}", unit


def _format_badge_title(raw: str) -> str:
  parts = []
  for tok in str(raw or "Badge").split():
    up = tok.upper()
    if up in _ACRONYMS:
      parts.append(up)
    elif tok[0].isdigit():
      parts.append(tok.lower() if up.endswith(("X", "D", "H", "K")) else tok.capitalize())
    else:
      parts.append(tok.capitalize())
  return " ".join(parts)


def _format_pb_label(raw_header: str) -> str:
  h = str(raw_header or "longest run").strip()
  for prefix in ("PB . ", "BEST . ", "PB ", "BEST "):
    if h.upper().startswith(prefix):
      h = h[len(prefix):]
      break
  return h.strip().lower()


def _format_short_date(iso_date: str | None) -> str:
  if not iso_date:
    return ""
  try:
    return datetime.strptime(str(iso_date)[:10], "%Y-%m-%d").strftime("%b %d")
  except ValueError:
    return str(iso_date)[:10]


def _squircle_mask(size: int, inset: float, px: float) -> np.ndarray:
  ss, n = 4, max(4, round(size * px))
  c = (np.arange(n * ss) + 0.5) / (ss * px)
  r = max(1.0, _CARD_RADIUS - inset)
  corner = np.clip(np.maximum(_CARD_RADIUS - c, c - (size - _CARD_RADIUS)) / r, 0.0, None) ** _CARD_EXPONENT
  inside = (c >= inset) & (c <= size - inset)
  mask = (corner[None, :] + corner[:, None] <= 1.0) & inside[None, :] & inside[:, None]
  return mask.reshape(n, ss, n, ss).mean(axis=(1, 3))


def _gaussian_blur(img: np.ndarray, sigma: float) -> np.ndarray:
  k = max(1, math.ceil(3.0 * sigma))
  x = np.arange(-k, k + 1)
  kernel = np.exp(-(x ** 2) / (2.0 * sigma * sigma))
  kernel /= kernel.sum()
  padded = np.pad(img, k, constant_values=1.0)
  for axis in (0, 1):
    padded = np.apply_along_axis(np.convolve, axis, padded, kernel, mode="same")
  return padded[k:-k, k:-k]


@functools.cache
def _squircle_card_texture() -> rl.Texture:
  """Cached 9-slice dark obsidian squircle with soft inner-edge sheen (native comma four feel)."""
  size = 2 * _CARD_SLICE + 1
  px = float(getattr(gui_app, "_scale", 1.0) or 1.0)
  shape = _squircle_mask(size, 0.0, px)

  # Deep obsidian fill (#10141B) with soft inner-lit rim matching comma four Figma glass cards
  base_r, base_g, base_b = 16.0 / 255.0, 20.0 / 255.0, 27.0 / 255.0
  rim = 0.26 * _gaussian_blur(1.0 - _squircle_mask(size, 2.8, px), 5.5 * px)
  r = np.clip(base_r * (1.0 - rim) + 0.85 * rim, 0.0, 1.0)
  g = np.clip(base_g * (1.0 - rim) + 0.90 * rim, 0.0, 1.0)
  b = np.clip(base_b * (1.0 - rim) + 1.00 * rim, 0.0, 1.0)
  alpha = np.clip(0.95 * shape, 0.0, 1.0)

  rgba = np.empty((*shape.shape, 4), dtype=np.uint8)
  rgba[..., 0] = np.rint(255.0 * r).astype(np.uint8)
  rgba[..., 1] = np.rint(255.0 * g).astype(np.uint8)
  rgba[..., 2] = np.rint(255.0 * b).astype(np.uint8)
  rgba[..., 3] = np.rint(255.0 * alpha).astype(np.uint8)

  img = rl.Image(None, rgba.shape[1], rgba.shape[0], 1, rl.PixelFormat.PIXELFORMAT_UNCOMPRESSED_R8G8B8A8)
  texture = rl.load_texture_from_image(img)
  rl.update_texture(texture, rgba)
  rl.set_texture_filter(texture, rl.TextureFilter.TEXTURE_FILTER_BILINEAR)
  rl.set_texture_wrap(texture, rl.TextureWrap.TEXTURE_WRAP_CLAMP)
  texture.width = texture.height = size
  return texture


def _nine_slices(start: float, length: float) -> list[tuple[float, float, float, float]]:
  s = min(float(_CARD_SLICE), length / 2.0)
  return [
    (0.0, s, start, s),
    (float(_CARD_SLICE), 1.0, start + s, max(0.0, length - 2.0 * s)),
    (float(2 * _CARD_SLICE + 1) - s, s, start + length - s, s),
  ]


def _draw_oled_card(rect: rl.Rectangle, s: float) -> None:
  """Render native comma four obsidian squircle glass card (scissor-safe)."""
  tex = _squircle_card_texture()
  for sy, sh, dy, dh in _nine_slices(rect.y, rect.height):
    for sx, sw, dx, dw in _nine_slices(rect.x, rect.width):
      if dw > 0.0 and dh > 0.0:
        rl.draw_texture_pro(
          tex,
          rl.Rectangle(sx, sy, sw, sh),
          rl.Rectangle(dx, dy, dw, dh),
          rl.Vector2(0, 0),
          0.0,
          rl.WHITE,
        )


def _draw_text_fitted(
  font: rl.Font,
  text: str,
  x: float,
  y: float,
  max_w: float,
  target_size: float,
  color: rl.Color,
  align: str = "left",
  spacing: float = 0.0,
  max_h: float = 0.0,
) -> rl.Vector2:
  """Draw text using plain size (gui_app already patches draw_text_ex with FONT_SCALE)."""
  size = max(12, int(round(target_size)))
  measured = measure_text_cached(font, text, size, spacing)
  if max_w > 0 and measured.x > max_w and measured.x > 0:
    size = max(12, int(size * (max_w / measured.x)))
    measured = measure_text_cached(font, text, size, spacing)
  if max_h > 0 and measured.y > max_h and measured.y > 0:
    size = max(12, int(size * (max_h / measured.y)))
    measured = measure_text_cached(font, text, size, spacing)

  if align == "right":
    draw_x = x - measured.x
  elif align == "center":
    draw_x = x - measured.x / 2.0
  else:
    draw_x = x

  rl.draw_text_ex(font, text, rl.Vector2(round(draw_x), round(y)), size, spacing, color)
  return measured


def _draw_text_wrapped(
  font: rl.Font,
  text: str,
  x: float,
  y: float,
  max_w: float,
  size: float,
  color: rl.Color,
  max_lines: int = 2,
  line_gap: float = 3.0,
  spacing: float = 0.0,
) -> None:
  """Word-wrap text cleanly to at most max_lines at readable size, never overflowing max_w."""
  words = str(text or "").split()
  if not words:
    return
  sz = max(12, int(round(size)))
  lines: list[str] = []
  cur = words[0]
  for w in words[1:]:
    cand = f"{cur} {w}"
    if measure_text_cached(font, cand, sz, spacing).x <= max_w:
      cur = cand
    else:
      lines.append(cur)
      cur = w
      if len(lines) >= max_lines - 1:
        break
  used = sum(len(ln.split()) for ln in lines)
  tail = " ".join(words[used:]) if used < len(words) else ""
  if tail:
    lines.append(tail)

  lines = lines[:max_lines]
  if lines and measure_text_cached(font, lines[-1], sz, spacing).x > max_w:
    last = lines[-1]
    while len(last) > 3 and measure_text_cached(font, last + "...", sz, spacing).x > max_w:
      last = last[:-1].rstrip()
    lines[-1] = last + "..."

  line_h = measure_text_cached(font, "Ag", sz, spacing).y
  for i, ln in enumerate(lines):
    rl.draw_text_ex(font, ln, rl.Vector2(round(x), round(y + i * (line_h + line_gap))), sz, spacing, color)


def _draw_header_row(
  rect: rl.Rectangle,
  s: float,
  label: str,
  right_label: str,
  accent: rl.Color,
  right_color: rl.Color | None = None,
) -> None:
  font_med = gui_app.font(FontWeight.MEDIUM)
  pad_x = 22 * s
  top_y = rect.y + 18 * s
  dot_r = max(3.5, 4.5 * s)
  lbl_h = measure_text_cached(font_med, label, max(12, int(round(20 * s)))).y
  rl.draw_circle(int(round(rect.x + pad_x + dot_r)), int(round(top_y + lbl_h * 0.50)), dot_r, accent)
  _draw_text_fitted(font_med, label, rect.x + pad_x + dot_r * 2 + 8 * s, top_y, rect.width * 0.50, 20 * s, PB_MUTED, align="left")
  if right_label:
    _draw_text_fitted(
      font_med, right_label, rect.x + rect.width - pad_x, top_y,
      rect.width * 0.40, 20 * s, right_color or accent, align="right",
    )


def _draw_hatched_block(block_rect: rl.Rectangle, color: rl.Color, s: float) -> None:
  rl.draw_rectangle_rounded(block_rect, 0.35, 4, rl.Color(34, 20, 10, 255))
  thick = max(1.5, 2.2 * s)
  step = max(8.0, 11.0 * s)
  x = block_rect.x + 4 * s
  while x < block_rect.x + block_rect.width - 4 * s:
    x2 = min(block_rect.x + block_rect.width - 3 * s, x + block_rect.height * 0.65)
    rl.draw_line_ex(
      rl.Vector2(x, block_rect.y + block_rect.height - 3 * s),
      rl.Vector2(x2, block_rect.y + 3 * s),
      thick,
      color,
    )
    x += step
  rl.draw_rectangle_rounded_lines_ex(block_rect, 0.35, 4, max(1.2, 1.8 * s), color)


def draw_stat_hero_card(
  rect: rl.Rectangle,
  label: str,
  right_label: str,
  value_str: str,
  unit_str: str,
  accent: rl.Color,
  sub_text: str = "",
  fill_ratio: float | None = None,
) -> None:
  """Comma-four-native dark squircle single-metric card with huge crisp numeral."""
  s = rect.height / 190.0
  _draw_oled_card(rect, s)
  _draw_header_row(rect, s, label.lower(), right_label.lower(), accent)

  font_bold = gui_app.font(FontWeight.BOLD)
  font_semi = gui_app.font(FontWeight.SEMI_BOLD)
  font_reg = gui_app.font(FontWeight.DISPLAY_REGULAR)

  pad_x = 22 * s
  content_w = rect.width - 2 * pad_x
  hero_y = rect.y + 50 * s
  hero_max_h = 84 * s

  if unit_str:
    u_txt = unit_str.lower()
    unit_size = (44 if u_txt == "%" else 32) * s
    unit_meas = measure_text_cached(font_semi, u_txt, max(12, int(round(unit_size))))
    val_meas = _draw_text_fitted(
      font_bold, value_str, rect.x + pad_x, hero_y,
      content_w - unit_meas.x - 14 * s, 78 * s, PB_WHITE, align="left", max_h=hero_max_h,
    )
    unit_y = hero_y + (val_meas.y - unit_meas.y) * 0.78
    _draw_text_fitted(font_semi, u_txt, rect.x + pad_x + val_meas.x + 10 * s, unit_y, unit_meas.x + 12 * s, unit_size, accent, align="left")
  else:
    _draw_text_fitted(font_bold, value_str, rect.x + pad_x, hero_y, content_w, 78 * s, PB_WHITE, align="left", max_h=hero_max_h)

  if fill_ratio is not None:
    bar_h = 8 * s
    bar_y = rect.y + rect.height - bar_h - 20 * s
    rl.draw_rectangle_rounded(rl.Rectangle(rect.x + pad_x, bar_y, content_w, bar_h), 1.0, 4, PB_TRACK_BG)
    clamped = max(0.0, min(1.0, float(fill_ratio)))
    if clamped > 0.01:
      rl.draw_rectangle_rounded(rl.Rectangle(rect.x + pad_x, bar_y, max(bar_h, content_w * clamped), bar_h), 1.0, 4, accent)
  elif sub_text:
    _draw_text_fitted(font_reg, sub_text.lower(), rect.x + pad_x, rect.y + rect.height - 38 * s, content_w, 19 * s, PB_MUTED, align="left")


def draw_drives_card(rect: rl.Rectangle, profile: dict[str, Any]) -> None:
  """Spacious 2-column dark squircle card for total drives and 0-nag clean drives."""
  s = rect.height / 190.0
  _draw_oled_card(rect, s)
  _draw_header_row(rect, s, "drives", "0-nag clean", PB_EMERALD)

  font_bold = gui_app.font(FontWeight.BOLD)
  font_reg = gui_app.font(FontWeight.DISPLAY_REGULAR)

  lifetime = profile.get("lifetime") or {}
  trips = int(lifetime.get("trips", 0))
  clean_trips = int(lifetime.get("clean_trips", 0))

  pad_x = 22 * s
  mid_x = rect.x + rect.width * 0.50
  rl.draw_line_ex(
    rl.Vector2(mid_x, rect.y + 54 * s),
    rl.Vector2(mid_x, rect.y + rect.height - 20 * s),
    max(1.0, 1.5 * s),
    PB_WHITE_LINE,
  )

  col_w = rect.width * 0.50 - pad_x - 14 * s
  _draw_text_fitted(font_bold, str(trips), rect.x + pad_x, rect.y + 52 * s, col_w, 72 * s, PB_WHITE, align="left", max_h=78 * s)
  _draw_text_fitted(font_reg, "total", rect.x + pad_x, rect.y + rect.height - 38 * s, col_w, 19 * s, PB_MUTED, align="left")

  _draw_text_fitted(font_bold, str(clean_trips), mid_x + 18 * s, rect.y + 52 * s, col_w, 72 * s, PB_EMERALD, align="left", max_h=78 * s)
  _draw_text_fitted(font_reg, "clean", mid_x + 18 * s, rect.y + rect.height - 38 * s, col_w, 19 * s, PB_EMERALD, align="left")


def draw_trip_gauge(rect: rl.Rectangle, pct: int, assisted_m: float, is_metric: bool, dm_nags: int = 0) -> None:
  """Calm dark squircle drive engagement card with huge percentage and crisp emerald gauge."""
  pct_clamped = max(0, min(100, int(round(pct))))
  s = rect.height / 190.0
  _draw_oled_card(rect, s)

  nag_txt = "0 nags" if dm_nags == 0 else f"{dm_nags} {'nag' if dm_nags == 1 else 'nags'}"
  nag_col = PB_EMERALD if dm_nags == 0 else PB_ORANGE
  _draw_header_row(rect, s, "last drive", nag_txt, PB_EMERALD, right_color=nag_col)

  font_bold = gui_app.font(FontWeight.BOLD)
  font_reg = gui_app.font(FontWeight.DISPLAY_REGULAR)

  pad_x = 22 * s
  dist_val, dist_unit = format_distance(assisted_m, is_metric)
  _draw_text_fitted(font_bold, f"{pct_clamped}%", rect.x + pad_x, rect.y + 50 * s, rect.width * 0.52, 76 * s, PB_WHITE, align="left", max_h=82 * s)
  _draw_text_fitted(font_bold, f"{dist_val} {dist_unit}", rect.x + rect.width - pad_x, rect.y + 66 * s, rect.width * 0.38, 34 * s, PB_EMERALD, align="right")
  _draw_text_fitted(font_reg, "assisted", rect.x + rect.width - pad_x, rect.y + 110 * s, rect.width * 0.38, 18 * s, PB_MUTED, align="right")

  bar_h = 8 * s
  bar_y = rect.y + rect.height - bar_h - 20 * s
  bar_w = rect.width - 2 * pad_x
  rl.draw_rectangle_rounded(rl.Rectangle(rect.x + pad_x, bar_y, bar_w, bar_h), 1.0, 4, PB_TRACK_BG)
  if pct_clamped > 0:
    rl.draw_rectangle_rounded(rl.Rectangle(rect.x + pad_x, bar_y, max(bar_h, bar_w * pct_clamped / 100.0), bar_h), 1.0, 4, PB_EMERALD)


def draw_streak_board(rect: rl.Rectangle, streak: dict[str, Any]) -> None:
  """Daily streak squircle card with huge numeral and 7 cleanly spaced grace-aware pill blocks."""
  s = rect.height / 190.0
  _draw_oled_card(rect, s)

  days = int(streak.get("current_days", 0))
  longest = int(streak.get("longest_days", days))
  grace_used = int(streak.get("grace_used_this_week", 0))
  grace_left = int(streak.get("grace_days_left", 2))
  is_new_best = bool(streak.get("is_new_best", False))
  blocks = list(streak.get("blocks", ["open"] * 7))
  if len(blocks) != 7:
    blocks = (blocks + ["open"] * 7)[:7]

  if is_new_best:
    right_txt, right_col = "new best", PB_ORANGE
  elif grace_used > 0:
    right_txt, right_col = f"{grace_left} grace left", PB_ORANGE
  else:
    right_txt, right_col = f"best {longest}d", (PB_ORANGE if longest > 0 else PB_MUTED)
  _draw_header_row(rect, s, "streak", right_txt, PB_ORANGE, right_color=right_col)

  font_bold = gui_app.font(FontWeight.BOLD)
  font_semi = gui_app.font(FontWeight.SEMI_BOLD)

  pad_x = 22 * s
  hero_y = rect.y + 46 * s
  unit_str = "day" if days == 1 else "days"
  unit_size = 32 * s
  unit_meas = measure_text_cached(font_semi, unit_str, max(12, int(round(unit_size))))
  num_meas = _draw_text_fitted(
    font_bold, str(days), rect.x + pad_x, hero_y,
    rect.width - 2 * pad_x - unit_meas.x - 16 * s, 76 * s, PB_WHITE, align="left", max_h=80 * s,
  )
  unit_y = hero_y + (num_meas.y - unit_meas.y) * 0.78
  _draw_text_fitted(font_semi, unit_str, rect.x + pad_x + num_meas.x + 10 * s, unit_y, unit_meas.x + 14 * s, unit_size, PB_ORANGE, align="left")

  gap = 8 * s
  bar_h = 16 * s
  bar_y = rect.y + rect.height - bar_h - 20 * s
  bar_w = (rect.width - 2 * pad_x - 6 * gap) / 7.0

  for i, kind in enumerate(blocks):
    bx = rect.x + pad_x + i * (bar_w + gap)
    brect = rl.Rectangle(bx, bar_y, bar_w, bar_h)
    if kind == "done":
      rl.draw_rectangle_rounded(brect, 0.35, 4, PB_ORANGE)
    elif kind == "today":
      rl.draw_rectangle_rounded(brect, 0.35, 4, PB_WHITE)
    elif kind == "grace":
      _draw_hatched_block(brect, PB_ORANGE, s)
    else:
      rl.draw_rectangle_rounded(brect, 0.35, 4, PB_TRACK_BG)
      rl.draw_rectangle_rounded_lines_ex(brect, 0.35, 4, max(1.0, 1.3 * s), PB_DIM_WHITE)


def draw_pb_board(rect: rl.Rectangle, pb: dict[str, Any], is_metric: bool) -> None:
  """Personal Best squircle card with huge hero numeral and clean bottom delta/prev row."""
  s = rect.height / 190.0
  _draw_oled_card(rect, s)

  label = _format_pb_label(str(pb.get("header", "longest run")))
  scope = str(pb.get("scope", "all time")).lower()
  unit_type = pb.get("unit_type", "distance")
  value = float(pb.get("value", 0.0))
  prev_val = float(pb.get("prev_value", 0.0))
  delta = float(pb.get("delta", 0.0))
  has_record = value > 0.0

  _draw_header_row(rect, s, label, scope, PB_CYAN, right_color=PB_MUTED)

  font_bold = gui_app.font(FontWeight.BOLD)
  font_semi = gui_app.font(FontWeight.SEMI_BOLD)
  font_reg = gui_app.font(FontWeight.DISPLAY_REGULAR)

  if unit_type == "percent":
    val_str = str(int(round(value))) if has_record else "--"
    unit_str = "%"
    delta_str = f"+{int(round(delta))}%" if delta > 0 else ""
    prev_str = f"prev {int(round(prev_val))}%" if prev_val > 0 else ""
  else:
    val_str, unit_str = format_distance(value, is_metric) if has_record else ("--", "km" if is_metric else "mi")
    delta_val, _ = format_distance(abs(delta), is_metric)
    prev_f, _ = format_distance(prev_val, is_metric)
    delta_str = f"+{delta_val} {unit_str}" if delta > 0.5 else ""
    prev_str = f"prev {prev_f}" if prev_val > 0.5 else ""

  pad_x = 22 * s
  content_w = rect.width - 2 * pad_x
  hero_y = rect.y + 48 * s
  unit_size = (44 if unit_str == "%" else 32) * s
  unit_meas = measure_text_cached(font_semi, unit_str, max(12, int(round(unit_size))))
  val_col = PB_WHITE if has_record else PB_MUTED
  val_meas = _draw_text_fitted(
    font_bold, val_str, rect.x + pad_x, hero_y,
    content_w - unit_meas.x - 14 * s, 80 * s, val_col, align="left", max_h=84 * s,
  )
  unit_y = hero_y + (val_meas.y - unit_meas.y) * 0.78
  _draw_text_fitted(font_semi, unit_str, rect.x + pad_x + val_meas.x + 10 * s, unit_y, unit_meas.x + 14 * s, unit_size, PB_CYAN, align="left")

  bot_y = rect.y + rect.height - 38 * s
  if not has_record:
    _draw_text_fitted(font_reg, "drive to set", rect.x + pad_x, bot_y, content_w, 19 * s, PB_MUTED, align="left")
  elif delta_str and prev_str:
    _draw_text_fitted(font_semi, delta_str, rect.x + pad_x, bot_y - 1 * s, content_w * 0.52, 21 * s, PB_EMERALD, align="left")
    _draw_text_fitted(font_reg, prev_str, rect.x + rect.width - pad_x, bot_y, content_w * 0.44, 19 * s, PB_MUTED, align="right")
  elif delta_str:
    _draw_text_fitted(font_semi, delta_str, rect.x + pad_x, bot_y - 1 * s, content_w, 21 * s, PB_EMERALD, align="left")
  else:
    _draw_text_fitted(font_reg, "personal best", rect.x + pad_x, bot_y, content_w, 19 * s, PB_EMERALD, align="left")


def draw_badge_card(
  rect: rl.Rectangle,
  ach: dict[str, Any],
  is_metric: bool,
  anim_frame: int = 0,
  more_count: int = 0,
) -> None:
  """Tactile OLED Trophy Card: left recessed ASCII emblem + right clean 3-item stack."""
  s = rect.height / 190.0
  unlocked = bool(ach.get("unlocked", False))
  accent = hex_to_color(ach.get("color", "#facc15"), PB_GOLD)

  _draw_oled_card(rect, s)

  font_bold = gui_app.font(FontWeight.BOLD)
  font_semi = gui_app.font(FontWeight.SEMI_BOLD)
  font_reg = gui_app.font(FontWeight.DISPLAY_REGULAR)
  font_mono = gui_app.font(FontWeight.MONO)

  # LEFT recessed Terminal Emblem (square ~154x154 at s=1.0)
  emb_pad = 18 * s
  emb_size = rect.height - 2 * emb_pad
  emb_rect = rl.Rectangle(rect.x + emb_pad, rect.y + emb_pad, emb_size, emb_size)
  rl.draw_rectangle_rounded(emb_rect, 0.22, 8, PB_TERM_BG)
  emb_border = _tint_color(accent, 180) if unlocked else _tint_color(accent, 60)
  rl.draw_rectangle_rounded_lines_ex(emb_rect, 0.22, 8, max(1.2, 1.6 * s), emb_border)

  # Centered 4-line pure 7-bit ASCII art fitted strictly inside emblem bounds
  frames = ach.get("frames") or [["  *  ", " [*] ", "  *  ", "     "]]
  frame_lines = frames[anim_frame % len(frames)] if unlocked else frames[0]
  n_rows = max(1, len(frame_lines))
  inner_w = emb_size - 20 * s
  inner_h = emb_size - 24 * s

  # Pick one uniform font size so all 4 rows align cleanly like a real monospace block
  art_size = max(12, int(round(22 * s)))
  widest = max((measure_text_cached(font_mono, ln, art_size).x for ln in frame_lines), default=1.0)
  if widest > inner_w and widest > 0:
    art_size = max(12, int(art_size * (inner_w / widest)))
  row_h = measure_text_cached(font_mono, "|M|", art_size).y
  if row_h * n_rows > inner_h and row_h > 0:
    art_size = max(12, int(art_size * (inner_h / (row_h * n_rows))))
    row_h = measure_text_cached(font_mono, "|M|", art_size).y

  row_step = min(row_h * 1.12, inner_h / n_rows)
  total_h = row_step * n_rows
  start_y = emb_rect.y + (emb_size - total_h) / 2.0
  art_col = accent if unlocked else _tint_color(accent, 138)

  for i, ln in enumerate(frame_lines):
    lw = measure_text_cached(font_mono, ln, art_size).x
    lx = emb_rect.x + (emb_size - lw) / 2.0
    rl.draw_text_ex(font_mono, ln, rl.Vector2(round(lx), round(start_y + i * row_step)), art_size, 0, art_col)

  # RIGHT Info Stack (strictly 3 clean elements, zero clutter)
  rx = emb_rect.x + emb_size + 18 * s
  rw = (rect.x + rect.width - 20 * s) - rx

  title = _format_badge_title(str(ach.get("title", "Badge")))
  title_col = PB_WHITE if unlocked else PB_SOFT_WHITE
  title_max_w = rw - (46 * s if more_count > 0 else 0.0)
  _draw_text_fitted(font_bold, title, rx, rect.y + 20 * s, title_max_w, 28 * s, title_col, align="left", max_h=38 * s)
  if more_count > 0:
    _draw_text_fitted(font_mono, f"+{more_count}", rx + rw, rect.y + 24 * s, 42 * s, 18 * s, accent, align="right")

  desc = str(ach.get("description", ""))
  _draw_text_wrapped(font_reg, desc, rx, rect.y + 62 * s, rw, 18 * s, PB_MUTED, max_lines=2, line_gap=3 * s)

  # Bottom status row
  prog = float(ach.get("progress", 0.0))
  target = max(1.0, float(ach.get("target", 1.0)))
  ratio = max(0.0, min(1.0, prog / target))

  if unlocked:
    pill_h = 28 * s
    pill_y = rect.y + rect.height - pill_h - 18 * s
    tag_txt = "✓ unlocked"
    tag_m = measure_text_cached(font_semi, tag_txt, max(12, int(round(16 * s))))
    pill_w = min(rw * 0.62, tag_m.x + 20 * s)
    pill_rect = rl.Rectangle(rx, pill_y, pill_w, pill_h)
    rl.draw_rectangle_rounded(pill_rect, 1.0, 6, _tint_color(accent, 38))
    _draw_text_fitted(font_semi, tag_txt, rx + pill_w / 2.0, pill_y + (pill_h - tag_m.y) / 2.0, pill_w - 10 * s, 16 * s, accent, align="center")

    date_txt = _format_short_date(ach.get("unlocked_date"))
    if date_txt:
      _draw_text_fitted(font_reg, date_txt, rx + rw, pill_y + (pill_h - tag_m.y) / 2.0, rw - pill_w - 8 * s, 16 * s, PB_MUTED, align="right")
  else:
    pct_txt = f"{int(round(ratio * 100))}%"
    pct_size = max(12, int(round(18 * s)))
    pct_m = measure_text_cached(font_mono, pct_txt, pct_size)
    row_y = rect.y + rect.height - 40 * s
    bar_h = 8 * s
    bar_w = max(24 * s, rw - pct_m.x - 14 * s)
    bar_y = row_y + (pct_m.y - bar_h) / 2.0 + 1 * s
    rl.draw_rectangle_rounded(rl.Rectangle(rx, bar_y, bar_w, bar_h), 1.0, 4, PB_TRACK_BG)
    if ratio > 0.01:
      rl.draw_rectangle_rounded(rl.Rectangle(rx, bar_y, max(bar_h, bar_w * ratio), bar_h), 1.0, 4, accent)
    _draw_text_fitted(font_mono, pct_txt, rx + rw, row_y, pct_m.x + 6 * s, pct_size, accent, align="right")


def draw_unlock_poster(
  rect: rl.Rectangle,
  unlock: dict[str, Any],
  anim_frame: int = 0,
  more_count: int = 0,
) -> None:
  payload = dict(unlock)
  payload["unlocked"] = True
  draw_badge_card(rect, payload, is_metric=False, anim_frame=anim_frame, more_count=more_count)


def draw_locked_achievement_card(rect: rl.Rectangle, ach: dict[str, Any], is_metric: bool) -> None:
  payload = dict(ach)
  payload["unlocked"] = False
  draw_badge_card(rect, payload, is_metric=is_metric, anim_frame=0, more_count=0)


def draw_home_tile(rect: rl.Rectangle, profile: dict[str, Any], is_metric: bool, right_label: str = "STATS") -> None:
  lifetime = profile.get("lifetime") or {}
  streak = profile.get("streak") or {}
  days = int(streak.get("current_days", 0))
  assisted_m = float(lifetime.get("assisted_m", 0.0))
  total_m = float(lifetime.get("total_m", 0.0))
  overall_pct = int(round((assisted_m / total_m) * 100.0)) if total_m > 1.0 else 0
  unlocked = int(profile.get("unlocked_count", 0))
  total_ach = int(profile.get("total_achievements", 26))
  dist_val, dist_unit = format_distance(assisted_m, is_metric)

  draw_stat_hero_card(
    rect,
    label="assisted",
    right_label=f"{overall_pct}% • {days}d",
    value_str=dist_val,
    unit_str=dist_unit,
    accent=PB_EMERALD,
    sub_text=f"{unlocked} of {total_ach} badges unlocked",
  )


def draw_lifetime_stats_board(rect: rl.Rectangle, profile: dict[str, Any], is_metric: bool) -> None:
  draw_home_tile(rect, profile, is_metric)


def draw_deck_counter(rect: rl.Rectangle, idx: int, total: int) -> None:
  return None
