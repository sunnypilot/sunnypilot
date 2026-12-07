"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

from typing import Any

import raylib_nb as rl

from openpilot.sunnypilot.gamification.models import METERS_PER_KM, METERS_PER_MILE
from openpilot.system.ui.lib.application import FONT_SCALE, FontWeight, gui_app
from openpilot.system.ui.lib.text_measure import measure_text_cached

# Calm OLED-native Pit Board palette (dark glass surfaces + crisp signal accents)
PB_BLACK = rl.Color(0, 0, 0, 255)
PB_WHITE = rl.Color(245, 248, 252, 255)
PB_SOFT_WHITE = rl.Color(218, 226, 236, 255)
PB_EMERALD = rl.Color(16, 185, 129, 255)
PB_ORANGE = rl.Color(255, 122, 26, 255)
PB_CYAN = rl.Color(56, 189, 248, 255)
PB_GOLD = rl.Color(250, 204, 21, 255)
PB_MUTED = rl.Color(148, 163, 184, 255)
PB_DIM_WHITE = rl.Color(255, 255, 255, 68)
PB_CARD_BG = rl.Color(17, 21, 28, 255)
PB_CARD_RIM = rl.Color(42, 50, 64, 255)
PB_TERM_BG = rl.Color(6, 8, 13, 255)
PB_TRACK_BG = rl.Color(32, 40, 54, 255)
PB_DARK_CARD = PB_CARD_BG
PB_DARK_BORDER = PB_CARD_RIM
PB_BLACK_SUB = rl.Color(0, 0, 0, 175)
PB_BLACK_LINE = rl.Color(0, 0, 0, 52)
PB_WHITE_LINE = rl.Color(255, 255, 255, 36)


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
    unit = "KM"
  else:
    val = meters / METERS_PER_MILE
    unit = "MI"
  if val >= 100.0:
    return f"{int(round(val)):,}", unit
  return f"{val:.1f}", unit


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
) -> rl.Vector2:
  """Draw text scaled consistently with openpilot's FONT_SCALE so measured and drawn sizes match 1:1."""
  size = max(12, int(round(target_size)))
  measured = measure_text_cached(font, text, size, spacing)
  if max_w > 0 and measured.x > max_w and measured.x > 0:
    size = max(12, int(size * (max_w / measured.x)))
    measured = measure_text_cached(font, text, size, spacing)

  if align == "right":
    draw_x = x - measured.x
  elif align == "center":
    draw_x = x - measured.x / 2.0
  else:
    draw_x = x

  rl.draw_text_ex(font, text, rl.Vector2(round(draw_x), round(y)), size * FONT_SCALE, spacing, color)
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
  line_gap: float = 4.0,
  spacing: float = 0.0,
) -> None:
  """Word-wrap text cleanly to at most max_lines at fixed readable size."""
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
  remaining_idx = sum(len(ln.split()) for ln in lines)
  tail = " ".join(words[remaining_idx:]) if remaining_idx < len(words) else ""
  if tail:
    lines.append(tail)

  lines = lines[:max_lines]
  # Ellipsize last line only if it still overflows max_w
  if lines and measure_text_cached(font, lines[-1], sz, spacing).x > max_w:
    last = lines[-1]
    while len(last) > 3 and measure_text_cached(font, last + "...", sz, spacing).x > max_w:
      last = last[:-1].rstrip()
    lines[-1] = last + "..."

  line_h = measure_text_cached(font, "Ag", sz, spacing).y
  for i, ln in enumerate(lines):
    rl.draw_text_ex(font, ln, rl.Vector2(round(x), round(y + i * (line_h + line_gap))), sz * FONT_SCALE, spacing, color)


def _draw_oled_card(
  rect: rl.Rectangle,
  accent: rl.Color,
  s: float,
  accent_side: str = "top",
  corner_roundness: float = 0.16,
) -> None:
  """Sleek dark OLED glass card with crisp subtle rim and inset color signal bar (scissor-safe)."""
  rl.draw_rectangle_rounded(rect, corner_roundness, 8, PB_CARD_BG)
  rl.draw_rectangle_rounded_lines_ex(rect, corner_roundness, 8, max(1.0, 1.5 * s), PB_CARD_RIM)

  bar = max(4.0, 5.0 * s)
  if accent_side == "top":
    inset = 18 * s
    rl.draw_rectangle_rounded(rl.Rectangle(rect.x + inset, rect.y + 3 * s, max(8.0, rect.width - 2 * inset), bar), 1.0, 4, accent)
  elif accent_side == "left":
    inset = 16 * s
    rl.draw_rectangle_rounded(rl.Rectangle(rect.x + 5 * s, rect.y + inset, bar, max(8.0, rect.height - 2 * inset)), 1.0, 4, accent)


def _draw_hatched_block(block_rect: rl.Rectangle, color: rl.Color, s: float) -> None:
  rl.draw_rectangle_rounded(block_rect, 0.25, 4, rl.Color(34, 20, 10, 255))
  thick = max(1.5, 2.5 * s)
  step = max(8.0, 12.0 * s)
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
  rl.draw_rectangle_rounded_lines_ex(block_rect, 0.25, 4, max(1.5, 2.0 * s), color)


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
  """Calm dark OLED single-metric card with huge hero numeral and readable labels."""
  s = rect.height / 214.0
  _draw_oled_card(rect, accent, s, accent_side="top")

  font_bold = gui_app.font(FontWeight.BOLD)
  font_mono = gui_app.font(FontWeight.MONO)

  pad_x = 22 * s
  _draw_text_fitted(font_mono, label, rect.x + pad_x, rect.y + 18 * s, rect.width * 0.54, 20 * s, PB_MUTED, align="left")
  if right_label:
    _draw_text_fitted(font_mono, right_label, rect.x + rect.width - pad_x, rect.y + 18 * s, rect.width * 0.42, 20 * s, accent, align="right")

  # Huge hero numeral + baseline-aligned unit
  hero_y = rect.y + 54 * s
  content_w = rect.width - 2 * pad_x
  if unit_str:
    unit_size = (52 if unit_str == "%" else 38) * s
    unit_meas = measure_text_cached(font_bold, unit_str, max(12, int(round(unit_size))))
    val_meas = _draw_text_fitted(
      font_bold, value_str, rect.x + pad_x, hero_y,
      content_w - unit_meas.x - 12 * s, 92 * s, PB_WHITE, align="left",
    )
    unit_y = hero_y + (val_meas.y - unit_meas.y) * 0.78
    _draw_text_fitted(font_bold, unit_str, rect.x + pad_x + val_meas.x + 10 * s, unit_y, unit_meas.x + 12 * s, unit_size, accent, align="left")
  else:
    _draw_text_fitted(font_bold, value_str, rect.x + pad_x, hero_y, content_w, 92 * s, PB_WHITE, align="left")

  # Bottom bar or caption
  if fill_ratio is not None:
    bar_h = 10 * s
    bar_y = rect.y + rect.height - bar_h - 18 * s
    rl.draw_rectangle_rounded(rl.Rectangle(rect.x + pad_x, bar_y, content_w, bar_h), 0.4, 4, PB_TRACK_BG)
    clamped = max(0.0, min(1.0, float(fill_ratio)))
    if clamped > 0.01:
      rl.draw_rectangle_rounded(rl.Rectangle(rect.x + pad_x, bar_y, max(bar_h, content_w * clamped), bar_h), 0.4, 4, accent)
  elif sub_text:
    _draw_text_fitted(font_mono, sub_text, rect.x + pad_x, rect.y + rect.height - 38 * s, content_w, 20 * s, PB_MUTED, align="left")


def draw_drives_card(rect: rl.Rectangle, profile: dict[str, Any]) -> None:
  """Spacious 2-column huge-number card for Total Drives and Clean 0-Nag Drives."""
  s = rect.height / 214.0
  _draw_oled_card(rect, PB_EMERALD, s, accent_side="top")

  font_bold = gui_app.font(FontWeight.BOLD)
  font_mono = gui_app.font(FontWeight.MONO)

  lifetime = profile.get("lifetime") or {}
  trips = int(lifetime.get("trips", 0))
  clean_trips = int(lifetime.get("clean_trips", 0))

  pad_x = 22 * s
  _draw_text_fitted(font_mono, "DRIVES", rect.x + pad_x, rect.y + 18 * s, rect.width * 0.44, 20 * s, PB_MUTED, align="left")
  _draw_text_fitted(font_mono, "0-NAG CLEAN", rect.x + rect.width - pad_x, rect.y + 18 * s, rect.width * 0.48, 20 * s, PB_EMERALD, align="right")

  mid_x = rect.x + rect.width * 0.5
  rl.draw_line_ex(
    rl.Vector2(mid_x, rect.y + 56 * s),
    rl.Vector2(mid_x, rect.y + rect.height - 20 * s),
    max(1.0, 1.5 * s),
    PB_WHITE_LINE,
  )

  col_w = rect.width * 0.5 - pad_x - 14 * s
  _draw_text_fitted(font_bold, str(trips), rect.x + pad_x, rect.y + 56 * s, col_w, 84 * s, PB_WHITE, align="left")
  _draw_text_fitted(font_mono, "TOTAL", rect.x + pad_x, rect.y + rect.height - 38 * s, col_w, 20 * s, PB_MUTED, align="left")

  _draw_text_fitted(font_bold, str(clean_trips), mid_x + 18 * s, rect.y + 56 * s, col_w, 84 * s, PB_EMERALD, align="left")
  _draw_text_fitted(font_mono, "CLEAN", mid_x + 18 * s, rect.y + rect.height - 38 * s, col_w, 20 * s, PB_EMERALD, align="left")


def draw_trip_gauge(rect: rl.Rectangle, pct: int, assisted_m: float, is_metric: bool, dm_nags: int = 0) -> None:
  """Calm dark OLED drive engagement gauge with translucent emerald sweep and crisp bar."""
  pct_clamped = max(0, min(100, int(round(pct))))
  s = rect.height / 214.0
  _draw_oled_card(rect, PB_EMERALD, s, accent_side="top")

  # Subtle translucent emerald sweep behind the assisted percentage (scissor-safe)
  if pct_clamped > 0:
    inner_w = rect.width - 12 * s
    fill_w = max(16 * s, inner_w * pct_clamped / 100.0)
    rl.draw_rectangle_rounded(
      rl.Rectangle(rect.x + 6 * s, rect.y + 10 * s, fill_w, rect.height - 20 * s),
      0.14,
      6,
      _tint_color(PB_EMERALD, 30),
    )

  font_bold = gui_app.font(FontWeight.BOLD)
  font_mono = gui_app.font(FontWeight.MONO)

  pad_x = 22 * s
  nag_txt = "0 NAGS" if dm_nags == 0 else f"{dm_nags} {'NAG' if dm_nags == 1 else 'NAGS'}"
  nag_col = PB_EMERALD if dm_nags == 0 else PB_ORANGE
  _draw_text_fitted(font_mono, "LAST DRIVE", rect.x + pad_x, rect.y + 18 * s, rect.width * 0.50, 20 * s, PB_MUTED, align="left")
  _draw_text_fitted(font_mono, nag_txt, rect.x + rect.width - pad_x, rect.y + 18 * s, rect.width * 0.42, 20 * s, nag_col, align="right")

  pct_str = f"{pct_clamped}%"
  dist_val, dist_unit = format_distance(assisted_m, is_metric)
  dist_str = f"{dist_val} {dist_unit}"

  _draw_text_fitted(font_bold, pct_str, rect.x + pad_x, rect.y + 52 * s, rect.width * 0.54, 92 * s, PB_WHITE, align="left")
  _draw_text_fitted(font_bold, dist_str, rect.x + rect.width - pad_x, rect.y + 74 * s, rect.width * 0.38, 40 * s, PB_EMERALD, align="right")
  _draw_text_fitted(font_mono, "ASSISTED", rect.x + rect.width - pad_x, rect.y + 124 * s, rect.width * 0.38, 19 * s, PB_MUTED, align="right")

  # Bottom emerald gauge track
  bar_h = 10 * s
  bar_y = rect.y + rect.height - bar_h - 18 * s
  bar_w = rect.width - 2 * pad_x
  rl.draw_rectangle_rounded(rl.Rectangle(rect.x + pad_x, bar_y, bar_w, bar_h), 0.4, 4, PB_TRACK_BG)
  if pct_clamped > 0:
    rl.draw_rectangle_rounded(rl.Rectangle(rect.x + pad_x, bar_y, max(bar_h, bar_w * pct_clamped / 100.0), bar_h), 0.4, 4, PB_EMERALD)


def draw_streak_board(rect: rl.Rectangle, streak: dict[str, Any]) -> None:
  """Daily streak card on dark OLED glass with huge numeral and 7 grace-aware bottom blocks."""
  s = rect.height / 214.0
  _draw_oled_card(rect, PB_ORANGE, s, accent_side="top")

  font_bold = gui_app.font(FontWeight.BOLD)
  font_mono = gui_app.font(FontWeight.MONO)

  days = int(streak.get("current_days", 0))
  longest = int(streak.get("longest_days", days))
  grace_used = int(streak.get("grace_used_this_week", 0))
  grace_left = int(streak.get("grace_days_left", 2))
  is_new_best = bool(streak.get("is_new_best", False))
  blocks = list(streak.get("blocks", ["open"] * 7))
  if len(blocks) != 7:
    blocks = (blocks + ["open"] * 7)[:7]

  pad_x = 22 * s
  _draw_text_fitted(font_mono, "STREAK", rect.x + pad_x, rect.y + 18 * s, rect.width * 0.40, 20 * s, PB_MUTED, align="left")
  if is_new_best:
    right_txt = "NEW BEST"
    right_col = PB_ORANGE
  elif grace_used > 0:
    right_txt = f"{grace_left} GRACE LEFT"
    right_col = PB_ORANGE
  else:
    right_txt = f"BEST {longest}D"
    right_col = PB_ORANGE if longest > 0 else PB_MUTED
  _draw_text_fitted(font_mono, right_txt, rect.x + rect.width - pad_x, rect.y + 18 * s, rect.width * 0.52, 20 * s, right_col, align="right")

  # Huge streak numeral + DAYS label
  hero_y = rect.y + 50 * s
  days_str = str(days)
  unit_str = "DAY" if days == 1 else "DAYS"
  unit_size = 40 * s
  unit_meas = measure_text_cached(font_bold, unit_str, max(12, int(round(unit_size))))
  num_meas = _draw_text_fitted(
    font_bold, days_str, rect.x + pad_x, hero_y,
    rect.width - 2 * pad_x - unit_meas.x - 16 * s, 90 * s, PB_WHITE, align="left",
  )
  unit_y = hero_y + (num_meas.y - unit_meas.y) * 0.78
  _draw_text_fitted(font_bold, unit_str, rect.x + pad_x + num_meas.x + 12 * s, unit_y, unit_meas.x + 16 * s, unit_size, PB_ORANGE, align="left")

  # Bottom 7 horizontal blocks (cleanly padded, zero overlap)
  gap = 8 * s
  bar_h = 20 * s
  bar_y = rect.y + rect.height - bar_h - 18 * s
  bar_w = (rect.width - 2 * pad_x - 6 * gap) / 7.0

  for i, kind in enumerate(blocks):
    bx = rect.x + pad_x + i * (bar_w + gap)
    brect = rl.Rectangle(bx, bar_y, bar_w, bar_h)
    if kind == "done":
      rl.draw_rectangle_rounded(brect, 0.25, 4, PB_ORANGE)
    elif kind == "today":
      rl.draw_rectangle_rounded(brect, 0.25, 4, PB_WHITE)
    elif kind == "grace":
      _draw_hatched_block(brect, PB_ORANGE, s)
    else:
      rl.draw_rectangle_rounded(brect, 0.25, 4, PB_TRACK_BG)
      rl.draw_rectangle_rounded_lines_ex(brect, 0.25, 4, max(1.0, 1.5 * s), PB_DIM_WHITE)


def draw_pb_board(rect: rl.Rectangle, pb: dict[str, Any], is_metric: bool) -> None:
  """Explicit Personal Best card: calm dark OLED glass + massive hero numeral + emerald delta."""
  s = rect.height / 214.0
  _draw_oled_card(rect, PB_CYAN, s, accent_side="top")

  font_bold = gui_app.font(FontWeight.BOLD)
  font_mono = gui_app.font(FontWeight.MONO)

  header = str(pb.get("header", "PB . LONGEST RUN"))
  scope = str(pb.get("scope", "ALL TIME"))
  unit_type = pb.get("unit_type", "distance")
  value = float(pb.get("value", 0.0))
  prev_val = float(pb.get("prev_value", 0.0))
  delta = float(pb.get("delta", 0.0))
  has_record = value > 0.0

  if unit_type == "percent":
    val_str = str(int(round(value))) if has_record else "--"
    unit_str = "%"
    delta_str = f"+{int(round(delta))}%" if delta > 0 else ""
    prev_str = f"PREV {int(round(prev_val))}%" if prev_val > 0 else ""
  else:
    val_str, unit_str = format_distance(value, is_metric) if has_record else ("--", "KM" if is_metric else "MI")
    delta_val, _ = format_distance(abs(delta), is_metric)
    prev_f, _ = format_distance(prev_val, is_metric)
    delta_str = f"+{delta_val} {unit_str}" if delta > 0.5 else ""
    prev_str = f"PREV {prev_f}" if prev_val > 0.5 else ""

  pad_x = 22 * s
  _draw_text_fitted(font_mono, header, rect.x + pad_x, rect.y + 18 * s, rect.width * 0.62, 20 * s, PB_CYAN, align="left")
  _draw_text_fitted(font_mono, scope, rect.x + rect.width - pad_x, rect.y + 18 * s, rect.width * 0.34, 20 * s, PB_MUTED, align="right")

  # Massive centered-left hero numeral + cyan unit
  hero_y = rect.y + 50 * s
  content_w = rect.width - 2 * pad_x
  unit_size = (52 if unit_str == "%" else 40) * s
  unit_meas = measure_text_cached(font_bold, unit_str, max(12, int(round(unit_size))))
  val_col = PB_WHITE if has_record else PB_MUTED
  val_meas = _draw_text_fitted(
    font_bold, val_str, rect.x + pad_x, hero_y,
    content_w - unit_meas.x - 14 * s, 96 * s, val_col, align="left",
  )
  unit_y = hero_y + (val_meas.y - unit_meas.y) * 0.78
  _draw_text_fitted(font_bold, unit_str, rect.x + pad_x + val_meas.x + 10 * s, unit_y, unit_meas.x + 12 * s, unit_size, PB_CYAN, align="left")

  # Bottom delta / PREV row
  bot_y = rect.y + rect.height - 38 * s
  if not has_record:
    _draw_text_fitted(font_mono, "DRIVE TO SET RECORD", rect.x + pad_x, bot_y, content_w, 20 * s, PB_MUTED, align="left")
  elif delta_str and prev_str:
    _draw_text_fitted(font_bold, delta_str, rect.x + pad_x, bot_y - 2 * s, content_w * 0.52, 24 * s, PB_EMERALD, align="left")
    _draw_text_fitted(font_mono, prev_str, rect.x + rect.width - pad_x, bot_y, content_w * 0.44, 20 * s, PB_MUTED, align="right")
  elif delta_str:
    _draw_text_fitted(font_bold, delta_str, rect.x + pad_x, bot_y - 2 * s, content_w, 24 * s, PB_EMERALD, align="left")
  else:
    _draw_text_fitted(font_mono, "PERSONAL BEST", rect.x + pad_x, bot_y, content_w, 20 * s, PB_EMERALD, align="left")


def draw_badge_card(
  rect: rl.Rectangle,
  ach: dict[str, Any],
  is_metric: bool,
  anim_frame: int = 0,
  more_count: int = 0,
) -> None:
  """Unified OLED Trophy Card for both unlocked (animated) and locked (ghosted) ASCII badges."""
  s = rect.height / 214.0
  unlocked = bool(ach.get("unlocked", False))
  accent = hex_to_color(ach.get("color", "#facc15"), PB_GOLD)
  edge_col = accent if unlocked else _tint_color(accent, 110)

  _draw_oled_card(rect, edge_col, s, accent_side="left")

  font_bold = gui_app.font(FontWeight.BOLD)
  font_med = gui_app.font(FontWeight.MEDIUM)
  font_mono = gui_app.font(FontWeight.MONO)

  # Right Terminal Box cutout (shown for BOTH unlocked and locked badges!)
  box_w = rect.width * 0.36
  box_h = rect.height - 28 * s
  box_x = rect.x + rect.width - box_w - 14 * s
  box_y = rect.y + 14 * s
  box_rect = rl.Rectangle(box_x, box_y, box_w, box_h)
  rl.draw_rectangle_rounded(box_rect, 0.14, 6, PB_TERM_BG)
  box_border = _tint_color(accent, 195) if unlocked else _tint_color(accent, 58)
  rl.draw_rectangle_rounded_lines_ex(box_rect, 0.14, 6, max(1.0, 1.5 * s), box_border)

  # Pure 7-bit ASCII art inside Terminal Box
  frames = ach.get("frames") or [["  *  ", " [*] ", "  *  ", "     "]]
  frame_lines = frames[anim_frame % len(frames)] if unlocked else frames[0]
  max_cols = max((len(ln) for ln in frame_lines), default=6)
  ascii_size = (21 if max_cols >= 8 else 24) * s
  n_rows = max(1, len(frame_lines))
  row_step = min(32 * s, (box_h - 20 * s) / n_rows)
  total_h = row_step * n_rows
  start_y = box_y + (box_h - total_h) / 2.0
  art_col = accent if unlocked else _tint_color(accent, 118)

  for i, ln in enumerate(frame_lines):
    _draw_text_fitted(
      font_mono, ln, box_x + box_w / 2.0, start_y + i * row_step,
      box_w - 14 * s, ascii_size, art_col, align="center",
    )

  # Left column hierarchy
  left_x = rect.x + 22 * s
  left_w = (box_x - left_x) - 14 * s

  idx = int(ach.get("unlocked_index", ach.get("index", 1)))
  total = int(ach.get("total_catalog", 26))
  tier = int(ach.get("tier", 0))
  prog = float(ach.get("progress", 0.0))
  target = max(1.0, float(ach.get("target", 1.0)))
  ratio = max(0.0, min(1.0, prog / target))

  if unlocked:
    kicker = f"{idx:02d}/{total:02d} . UNLOCKED"
    _draw_text_fitted(font_mono, kicker, left_x, rect.y + 18 * s, left_w * 0.74, 18 * s, accent, align="left")
    if more_count > 0:
      _draw_text_fitted(font_mono, f"+{more_count}", left_x + left_w, rect.y + 18 * s, left_w * 0.24, 18 * s, PB_WHITE, align="right")
  else:
    kicker = f"{idx:02d}/{total:02d} . TIER {tier}"
    _draw_text_fitted(font_mono, kicker, left_x, rect.y + 18 * s, left_w * 0.72, 18 * s, PB_MUTED, align="left")
    _draw_text_fitted(font_mono, f"{int(round(ratio * 100))}%", left_x + left_w, rect.y + 18 * s, left_w * 0.26, 18 * s, accent, align="right")

  # Crisp bold title
  title = str(ach.get("title", "BADGE"))
  title_col = PB_WHITE if unlocked else PB_SOFT_WHITE
  _draw_text_fitted(font_bold, title, left_x, rect.y + 48 * s, left_w, 38 * s, title_col, align="left")

  # Readable 2-line wrapped description (never squished!)
  desc = str(ach.get("description", ""))
  _draw_text_wrapped(font_med, desc, left_x, rect.y + 102 * s, left_w, 19 * s, PB_MUTED, max_lines=2, line_gap=4 * s)

  # Bottom strip inside left column
  if unlocked:
    u_date = ach.get("unlocked_date")
    foot = f"EARNED {u_date}" if u_date else "UNLOCKED"
    _draw_text_fitted(font_mono, foot, left_x, rect.y + rect.height - 34 * s, left_w, 17 * s, _tint_color(accent, 210), align="left")
  else:
    bar_h = 10 * s
    bar_y = rect.y + rect.height - bar_h - 20 * s
    rl.draw_rectangle_rounded(rl.Rectangle(left_x, bar_y, left_w, bar_h), 0.4, 4, PB_TRACK_BG)
    if ratio > 0.01:
      rl.draw_rectangle_rounded(rl.Rectangle(left_x, bar_y, max(bar_h, left_w * ratio), bar_h), 0.4, 4, accent)


def draw_unlock_poster(
  rect: rl.Rectangle,
  unlock: dict[str, Any],
  anim_frame: int = 0,
  more_count: int = 0,
) -> None:
  """Post-drive & trophy wall unlocked badge card (delegates to calm OLED draw_badge_card)."""
  payload = dict(unlock)
  payload["unlocked"] = True
  draw_badge_card(rect, payload, is_metric=False, anim_frame=anim_frame, more_count=more_count)


def draw_locked_achievement_card(rect: rl.Rectangle, ach: dict[str, Any], is_metric: bool) -> None:
  """Locked badge card with ghosted Terminal Box ASCII art and progress bar."""
  payload = dict(ach)
  payload["unlocked"] = False
  draw_badge_card(rect, payload, is_metric=is_metric, anim_frame=0, more_count=0)


def draw_home_tile(rect: rl.Rectangle, profile: dict[str, Any], is_metric: bool, right_label: str = "STATS") -> None:
  """Calm dark OLED summary card showing Assisted Distance, Streak, and Unlocked count."""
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
    label="ASSISTED",
    right_label=f"{overall_pct}% . {days}D STREAK",
    value_str=dist_val,
    unit_str=dist_unit,
    accent=PB_EMERALD,
    sub_text=f"{unlocked:02d}/{total_ach:02d} BADGES UNLOCKED",
  )


def draw_lifetime_stats_board(rect: rl.Rectangle, profile: dict[str, Any], is_metric: bool) -> None:
  """Alias for compact lifetime hero card (kept for backwards compatibility)."""
  draw_home_tile(rect, profile, is_metric)


def draw_deck_counter(rect: rl.Rectangle, idx: int, total: int) -> None:
  """No-op kept for backwards compatibility; NavScroller renders native scroll indicator."""
  return None
