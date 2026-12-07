"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

from typing import Any

import raylib_nb as rl

from openpilot.sunnypilot.gamification.models import METERS_PER_KM, METERS_PER_MILE
from openpilot.system.ui.lib.application import FontWeight, gui_app
from openpilot.system.ui.lib.text_measure import measure_text_cached

# Pit Board signal palette (OLED-optimized)
PB_BLACK = rl.Color(0, 0, 0, 255)
PB_WHITE = rl.Color(255, 255, 255, 255)
PB_EMERALD = rl.Color(16, 185, 129, 255)
PB_ORANGE = rl.Color(255, 106, 0, 255)
PB_CYAN = rl.Color(56, 189, 248, 255)
PB_GOLD = rl.Color(250, 204, 21, 255)
PB_MUTED = rl.Color(148, 163, 184, 255)
PB_DIM_WHITE = rl.Color(255, 255, 255, 82)
PB_DARK_CARD = rl.Color(20, 26, 34, 255)
PB_DARK_BORDER = rl.Color(48, 58, 72, 255)
PB_BLACK_SUB = rl.Color(0, 0, 0, 175)
PB_BLACK_LINE = rl.Color(0, 0, 0, 52)
PB_WHITE_LINE = rl.Color(255, 255, 255, 56)


def hex_to_color(hex_str: str, fallback: rl.Color = PB_GOLD) -> rl.Color:
  s = (hex_str or "").lstrip("#")
  if len(s) != 6:
    return fallback
  try:
    return rl.Color(int(s[0:2], 16), int(s[2:4], 16), int(s[4:6], 16), 255)
  except ValueError:
    return fallback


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
  """Draw text shrinking font size only if needed so it never clips inside max_w."""
  size = max(10, int(round(target_size)))
  measured = measure_text_cached(font, text, size, spacing)
  if max_w > 0 and measured.x > max_w and measured.x > 0:
    size = max(10, int(size * (max_w / measured.x)))
    measured = measure_text_cached(font, text, size, spacing)

  if align == "right":
    draw_x = x - measured.x
  elif align == "center":
    draw_x = x - measured.x / 2.0
  else:
    draw_x = x

  rl.draw_text_ex(font, text, rl.Vector2(round(draw_x), round(y)), size, spacing, color)
  return measured


def draw_trip_gauge(rect: rl.Rectangle, pct: int, assisted_m: float, is_metric: bool) -> None:
  """Full-bleed horizontal emerald fill gauge using dual Raylib scissor-invert passes."""
  pct_clamped = max(0, min(100, int(round(pct))))
  fill_w = int(round(rect.width * pct_clamped / 100.0))
  s = rect.height / 240.0

  font_bold = gui_app.font(FontWeight.BOLD)
  font_mono = gui_app.font(FontWeight.MONO)

  pct_str = f"{pct_clamped}%"
  dist_val, dist_unit = format_distance(assisted_m, is_metric)
  dist_str = f"{dist_val} {dist_unit}"

  pct_size = (114 if pct_clamped == 100 else 130) * s
  dist_size = 38 * s
  sub_size = 18 * s

  pct_x = rect.x + 18 * s
  pct_y = rect.y + (rect.height - measure_text_cached(font_bold, pct_str, max(10, int(pct_size))).y) / 2.0
  right_x = rect.x + rect.width - 20 * s
  dist_y = rect.y + rect.height * 0.30
  sub_y = rect.y + rect.height * 0.56

  def _draw_pass(bg: rl.Color, pct_col: rl.Color, dist_col: rl.Color, sub_col: rl.Color) -> None:
    rl.draw_rectangle_rec(rect, bg)
    _draw_text_fitted(font_bold, pct_str, pct_x, pct_y, rect.width * 0.58, pct_size, pct_col, align="left")
    _draw_text_fitted(font_bold, dist_str, right_x, dist_y, rect.width * 0.36, dist_size, dist_col, align="right")
    _draw_text_fitted(font_mono, "ASSISTED", right_x, sub_y, rect.width * 0.36, sub_size, sub_col, align="right", spacing=1.5 * s)

  # Pass 1: Left assisted emerald zone (black ink on emerald)
  if fill_w > 0:
    rl.begin_scissor_mode(int(rect.x), int(rect.y), fill_w, int(rect.height))
    try:
      _draw_pass(PB_EMERALD, PB_BLACK, PB_BLACK, PB_BLACK_SUB)
    finally:
      rl.end_scissor_mode()

  # Pass 2: Right unassisted black zone (emerald/white ink on black)
  rem_w = int(rect.width) - fill_w
  if rem_w > 0:
    rl.begin_scissor_mode(int(rect.x) + fill_w, int(rect.y), rem_w, int(rect.height))
    try:
      _draw_pass(PB_BLACK, PB_EMERALD, PB_WHITE, rl.Color(16, 185, 129, 200))
    finally:
      rl.end_scissor_mode()


def _draw_hatched_block(block_rect: rl.Rectangle, color: rl.Color, s: float) -> None:
  rl.draw_rectangle_rec(block_rect, rl.Color(28, 16, 8, 255))
  rl.begin_scissor_mode(int(block_rect.x), int(block_rect.y), max(1, int(block_rect.width)), max(1, int(block_rect.height)))
  try:
    step = max(6.0, 12.0 * s)
    thick = max(2.0, 3.5 * s)
    x = block_rect.x - block_rect.height
    end_x = block_rect.x + block_rect.width + block_rect.height
    while x < end_x:
      rl.draw_line_ex(
        rl.Vector2(x, block_rect.y + block_rect.height),
        rl.Vector2(x + block_rect.height, block_rect.y),
        thick,
        color,
      )
      x += step
  finally:
    rl.end_scissor_mode()
  rl.draw_rectangle_lines_ex(block_rect, max(1.5, 2.0 * s), color)


def draw_streak_board(rect: rl.Rectangle, streak: dict[str, Any]) -> None:
  """Daily streak Pit Board with 7 grace-aware bottom blocks."""
  s = rect.height / 240.0
  rl.draw_rectangle_rec(rect, PB_BLACK)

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

  # Top-right badge
  if is_new_best:
    badge_w = 132 * s
    badge_h = 30 * s
    badge_rect = rl.Rectangle(rect.x + rect.width - badge_w - 16 * s, rect.y + 14 * s, badge_w, badge_h)
    rl.draw_rectangle_rounded(badge_rect, 0.25, 4, PB_ORANGE)
    _draw_text_fitted(font_mono, "NEW BEST", badge_rect.x + badge_w / 2, badge_rect.y + 5 * s, badge_w - 8 * s, 16 * s, PB_BLACK, align="center")
  else:
    badge_txt = f"{grace_left} GRACE LEFT" if grace_used > 0 else f"BEST {longest}"
    _draw_text_fitted(font_mono, badge_txt, rect.x + rect.width - 16 * s, rect.y + 16 * s, rect.width * 0.42, 17 * s, PB_MUTED, align="right")

  # Giant streak numeral + stacked DAY / STREAK
  days_str = str(days)
  num_size = (122 if len(days_str) >= 3 else 142) * s
  num_meas = _draw_text_fitted(font_bold, days_str, rect.x + 18 * s, rect.y + 24 * s, rect.width * 0.42, num_size, PB_WHITE, align="left")

  label_x = max(rect.x + rect.width * 0.43, rect.x + 18 * s + num_meas.x + 16 * s)
  max_label_w = (rect.x + rect.width - 16 * s) - label_x
  _draw_text_fitted(font_bold, "DAY", label_x, rect.y + 54 * s, max_label_w, 46 * s, PB_ORANGE, align="left")
  _draw_text_fitted(font_bold, "STREAK", label_x, rect.y + 106 * s, max_label_w, 46 * s, PB_WHITE, align="left")

  # Bottom 7 chunky horizontal blocks
  pad_x = 16 * s
  gap = 8 * s
  bar_h = 22 * s
  bar_y = rect.y + rect.height - bar_h - 14 * s
  bar_w = (rect.width - 2 * pad_x - 6 * gap) / 7.0

  for i, kind in enumerate(blocks):
    bx = rect.x + pad_x + i * (bar_w + gap)
    brect = rl.Rectangle(bx, bar_y, bar_w, bar_h)
    if kind == "done":
      rl.draw_rectangle_rounded(brect, 0.2, 4, PB_ORANGE)
    elif kind == "today":
      rl.draw_rectangle_rounded(brect, 0.2, 4, PB_WHITE)
    elif kind == "grace":
      _draw_hatched_block(brect, PB_ORANGE, s)
    else:
      rl.draw_rectangle_lines_ex(brect, max(1.5, 2.2 * s), PB_DIM_WHITE)


def draw_pb_board(rect: rl.Rectangle, pb: dict[str, Any], is_metric: bool) -> None:
  """Explicit Personal Best board: Cyan top pit-strip + huge hero + emerald delta + PREV."""
  s = rect.height / 240.0
  rl.draw_rectangle_rec(rect, PB_BLACK)

  font_bold = gui_app.font(FontWeight.BOLD)
  font_mono = gui_app.font(FontWeight.MONO)

  header = str(pb.get("header", "PB . LONGEST RUN"))
  scope = str(pb.get("scope", "DEFAULT"))
  unit_type = pb.get("unit_type", "distance")
  value = float(pb.get("value", 0.0))
  prev_val = float(pb.get("prev_value", 0.0))
  delta = float(pb.get("delta", 0.0))

  if unit_type == "percent":
    val_str = str(int(round(value)))
    unit_str = "%"
    delta_str = f"+{int(round(delta))}%"
    prev_str = f"PREV {int(round(prev_val))}%"
  else:
    val_str, unit_str = format_distance(value, is_metric)
    delta_val, _ = format_distance(abs(delta), is_metric)
    prev_f, _ = format_distance(prev_val, is_metric)
    delta_str = f"+{delta_val}"
    prev_str = f"PREV {prev_f}"

  # Top cyan pit strip
  hdr_h = 54 * s
  rl.draw_rectangle_rec(rl.Rectangle(rect.x, rect.y, rect.width, hdr_h), PB_CYAN)
  hdr_y = rect.y + (hdr_h - measure_text_cached(font_mono, header, max(10, int(20 * s))).y) / 2.0
  _draw_text_fitted(font_mono, header, rect.x + 18 * s, hdr_y, rect.width * 0.62, 20 * s, PB_BLACK, align="left", spacing=1.0 * s)
  _draw_text_fitted(font_mono, scope, rect.x + rect.width - 18 * s, hdr_y, rect.width * 0.30, 20 * s, PB_BLACK, align="right", spacing=1.0 * s)

  # Split at ~64% width
  split_x = rect.x + rect.width * 0.64
  rl.draw_line_ex(
    rl.Vector2(split_x, rect.y + hdr_h + 18 * s),
    rl.Vector2(split_x, rect.y + rect.height - 20 * s),
    max(1.5, 2.0 * s),
    PB_WHITE_LINE,
  )

  # Left hero value + unit
  hero_max_w = (split_x - rect.x) - 34 * s
  unit_size = (64 if unit_str == "%" else 38) * s
  unit_meas = measure_text_cached(font_bold, unit_str, max(10, int(unit_size)))
  val_meas = _draw_text_fitted(
    font_bold, val_str, rect.x + 18 * s, rect.y + hdr_h + 28 * s,
    hero_max_w - unit_meas.x - 8 * s, 108 * s, PB_WHITE, align="left",
  )
  unit_y = rect.y + hdr_h + 28 * s + (val_meas.y - unit_meas.y) * 0.78
  _draw_text_fitted(font_bold, unit_str, rect.x + 18 * s + val_meas.x + 8 * s, unit_y, unit_meas.x + 10 * s, unit_size, PB_CYAN, align="left")

  # Right delta + PREV
  right_x = split_x + 18 * s
  right_w = (rect.x + rect.width - 16 * s) - right_x
  _draw_text_fitted(font_bold, delta_str, right_x, rect.y + hdr_h + 36 * s, right_w, 50 * s, PB_EMERALD, align="left")
  _draw_text_fitted(font_mono, prev_str, right_x, rect.y + hdr_h + 114 * s, right_w, 20 * s, PB_MUTED, align="left")


def draw_unlock_poster(
  rect: rl.Rectangle,
  unlock: dict[str, Any],
  anim_frame: int = 0,
  more_count: int = 0,
) -> None:
  """Full-bleed category color flood + 2-line display title + Terminal Box 2-frame ASCII art."""
  s = rect.height / 240.0
  bg = hex_to_color(unlock.get("color", "#facc15"), PB_GOLD)
  rl.draw_rectangle_rec(rect, bg)

  font_bold = gui_app.font(FontWeight.BOLD)
  font_mono = gui_app.font(FontWeight.MONO)

  idx = int(unlock.get("unlocked_index", unlock.get("index", 1)))
  total = int(unlock.get("total_catalog", 26))
  kicker = f"UNLOCKED . {idx:02d}/{total:02d}"
  _draw_text_fitted(font_mono, kicker, rect.x + 20 * s, rect.y + 18 * s, rect.width * 0.62, 18 * s, PB_BLACK_SUB, align="left", spacing=1.0 * s)

  tag_txt = f"+{more_count} MORE" if more_count > 0 else "NEW"
  tag_w = (114 if more_count > 0 else 74) * s
  tag_h = 32 * s
  tag_rect = rl.Rectangle(rect.x + rect.width - tag_w - 18 * s, rect.y + 13 * s, tag_w, tag_h)
  rl.draw_rectangle_rounded(tag_rect, 0.22, 4, PB_BLACK)
  _draw_text_fitted(font_mono, tag_txt, tag_rect.x + tag_w / 2, tag_rect.y + 6 * s, tag_w - 10 * s, 17 * s, bg, align="center")

  div_y = rect.y + 56 * s
  rl.draw_line_ex(rl.Vector2(rect.x + 18 * s, div_y), rl.Vector2(rect.x + rect.width - 18 * s, div_y), max(1.5, 2.0 * s), PB_BLACK_LINE)

  # Right Terminal Box cutout (x ~ 64% .. right-16)
  box_w = rect.width * 0.33
  box_h = rect.height - 76 * s
  box_x = rect.x + rect.width - box_w - 16 * s
  box_y = rect.y + 66 * s
  box_rect = rl.Rectangle(box_x, box_y, box_w, box_h)
  rl.draw_rectangle_rounded(box_rect, 0.10, 6, PB_BLACK)

  # Left colossal 2-line headline
  lines = list(unlock.get("lines") or [unlock.get("title", "UNLOCKED"), ""])
  if len(lines) == 1:
    lines.append("")
  left_w = (box_x - rect.x) - 32 * s
  _draw_text_fitted(font_bold, str(lines[0]), rect.x + 20 * s, rect.y + 68 * s, left_w, 66 * s, PB_BLACK, align="left")
  if lines[1]:
    _draw_text_fitted(font_bold, str(lines[1]), rect.x + 20 * s, rect.y + 138 * s, left_w, 66 * s, PB_BLACK, align="left")

  # 2-frame pure 7-bit ASCII art centered inside Terminal Box
  frames = unlock.get("frames") or [["  *  ", " [*] ", "  *  ", "     "]]
  frame_lines = frames[anim_frame % len(frames)]
  max_cols = max((len(ln) for ln in frame_lines), default=6)
  ascii_size = (21 if max_cols >= 8 else 24) * s
  n_rows = max(1, len(frame_lines))
  row_step = min(30 * s, (box_h - 16 * s) / n_rows)
  total_h = row_step * n_rows
  start_y = box_y + (box_h - total_h) / 2.0

  for i, ln in enumerate(frame_lines):
    _draw_text_fitted(
      font_mono, ln, box_x + box_w / 2.0, start_y + i * row_step,
      box_w - 14 * s, ascii_size, bg, align="center",
    )


def draw_locked_achievement_card(rect: rl.Rectangle, ach: dict[str, Any], is_metric: bool) -> None:
  """Compact dark monochrome Pit Board card for locked achievements (used on tici Trophy Wall)."""
  s = rect.height / 240.0
  rl.draw_rectangle_rounded(rect, 0.08, 6, PB_DARK_CARD)
  rl.draw_rectangle_lines_ex(rect, max(1.5, 2.0 * s), PB_DARK_BORDER)

  font_bold = gui_app.font(FontWeight.BOLD)
  font_mono = gui_app.font(FontWeight.MONO)

  tier = int(ach.get("tier", 0))
  _draw_text_fitted(font_mono, f"LOCKED . TIER {tier}", rect.x + 20 * s, rect.y + 18 * s, rect.width - 40 * s, 18 * s, PB_MUTED, align="left")
  _draw_text_fitted(font_bold, str(ach.get("title", "")), rect.x + 20 * s, rect.y + 52 * s, rect.width - 40 * s, 46 * s, rl.Color(210, 218, 230, 255), align="left")
  _draw_text_fitted(font_mono, str(ach.get("description", "")), rect.x + 20 * s, rect.y + 114 * s, rect.width - 40 * s, 17 * s, PB_MUTED, align="left")

  prog = float(ach.get("progress", 0.0))
  target = max(1.0, float(ach.get("target", 1.0)))
  ratio = max(0.0, min(1.0, prog / target))

  bar_x = rect.x + 20 * s
  bar_w = rect.width - 40 * s
  bar_y = rect.y + rect.height - 40 * s
  bar_h = 18 * s
  rl.draw_rectangle_rounded(rl.Rectangle(bar_x, bar_y, bar_w, bar_h), 0.3, 4, rl.Color(35, 44, 58, 255))
  if ratio > 0.01:
    accent = hex_to_color(ach.get("color", "#10b981"), PB_EMERALD)
    rl.draw_rectangle_rounded(rl.Rectangle(bar_x, bar_y, max(bar_h, bar_w * ratio), bar_h), 0.3, 4, accent)

  pct_txt = f"{int(round(ratio * 100))}%"
  _draw_text_fitted(font_mono, pct_txt, rect.x + rect.width - 20 * s, rect.y + 18 * s, 100 * s, 18 * s, PB_WHITE, align="right")


def draw_home_tile(rect: rl.Rectangle, profile: dict[str, Any], is_metric: bool, right_label: str = "STATS") -> None:
  """3-zone hard-edged Pit Board strip: Left Orange Streak | Center Lifetime | Right Emerald Action."""
  s = rect.height / 240.0
  rl.draw_rectangle_rec(rect, PB_BLACK)

  font_bold = gui_app.font(FontWeight.BOLD)
  font_mono = gui_app.font(FontWeight.MONO)

  streak = profile.get("streak", {})
  lifetime = profile.get("lifetime", {})
  days = int(streak.get("current_days", 0))
  assisted_m = float(lifetime.get("assisted_m", 0.0))
  unlocked = int(profile.get("unlocked_count", 0))
  total_ach = int(profile.get("total_achievements", 26))
  dist_val, dist_unit = format_distance(assisted_m, is_metric)

  left_w = rect.width * 0.26
  right_w = rect.width * 0.19
  center_x = rect.x + left_w
  center_w = rect.width - left_w - right_w

  # Left orange streak block
  rl.draw_rectangle_rec(rl.Rectangle(rect.x, rect.y, left_w, rect.height), PB_ORANGE)
  _draw_text_fitted(font_bold, f"{days}D", rect.x + left_w / 2.0, rect.y + 68 * s, left_w - 16 * s, 56 * s, PB_BLACK, align="center")
  _draw_text_fitted(font_mono, "STREAK", rect.x + left_w / 2.0, rect.y + 148 * s, left_w - 14 * s, 17 * s, PB_BLACK_SUB, align="center")

  # Center lifetime block
  _draw_text_fitted(font_bold, dist_val, center_x + 20 * s, rect.y + 58 * s, center_w - 32 * s, 70 * s, PB_WHITE, align="left")
  _draw_text_fitted(font_mono, f"{dist_unit} . {unlocked:02d}/{total_ach:02d}", center_x + 22 * s, rect.y + 150 * s, center_w - 32 * s, 20 * s, PB_MUTED, align="left")

  # Right emerald tap strip
  rx = rect.x + rect.width - right_w
  rl.draw_rectangle_rec(rl.Rectangle(rx, rect.y, right_w, rect.height), PB_EMERALD)
  _draw_text_fitted(font_bold, right_label, rx + right_w / 2.0, rect.y + 84 * s, right_w - 12 * s, 26 * s, PB_BLACK, align="center")
  _draw_text_fitted(font_bold, "->", rx + right_w / 2.0, rect.y + 128 * s, right_w - 12 * s, 32 * s, PB_BLACK, align="center")


def draw_lifetime_stats_board(rect: rl.Rectangle, profile: dict[str, Any], is_metric: bool) -> None:
  """2x2 Pit Board telemetry grid of car-agnostic lifetime driving stats."""
  s = rect.height / 240.0
  rl.draw_rectangle_rec(rect, PB_BLACK)

  font_bold = gui_app.font(FontWeight.BOLD)
  font_mono = gui_app.font(FontWeight.MONO)

  lifetime = profile.get("lifetime") or {}
  streak = profile.get("streak") or {}
  total_m = float(lifetime.get("total_m", 0.0))
  assisted_m = float(lifetime.get("assisted_m", 0.0))
  overall_pct = int(round((assisted_m / total_m) * 100.0)) if total_m > 1.0 else 0
  trips = int(lifetime.get("trips", 0))
  clean_trips = int(lifetime.get("clean_trips", 0))
  max_run_m = float(lifetime.get("max_smooth_run_m", 0.0))
  longest_days = int(streak.get("longest_days", 0))
  current_days = int(streak.get("current_days", 0))
  unlocked = int(profile.get("unlocked_count", 0))
  total_ach = int(profile.get("total_achievements", 26))

  dist_val, dist_unit = format_distance(assisted_m, is_metric)
  run_val, run_unit = format_distance(max_run_m, is_metric)

  # Top header strip
  hdr_h = 34 * s
  _draw_text_fitted(font_mono, "LIFETIME . PIT BOARD", rect.x + 16 * s, rect.y + 10 * s, rect.width * 0.58, 16 * s, PB_MUTED, align="left")
  _draw_text_fitted(font_mono, f"{unlocked:02d}/{total_ach:02d} BADGES", rect.x + rect.width - 16 * s, rect.y + 10 * s, rect.width * 0.36, 16 * s, PB_WHITE, align="right")
  rl.draw_line_ex(
    rl.Vector2(rect.x + 14 * s, rect.y + hdr_h),
    rl.Vector2(rect.x + rect.width - 14 * s, rect.y + hdr_h),
    max(1.0, 1.5 * s),
    PB_WHITE_LINE,
  )

  # 2x2 grid hairlines
  grid_top = rect.y + hdr_h + 6 * s
  grid_h = rect.height - hdr_h - 14 * s
  mid_x = rect.x + rect.width / 2.0
  mid_y = grid_top + grid_h / 2.0
  rl.draw_line_ex(rl.Vector2(mid_x, grid_top + 6 * s), rl.Vector2(mid_x, rect.y + rect.height - 10 * s), max(1.0, 1.5 * s), PB_WHITE_LINE)
  rl.draw_line_ex(rl.Vector2(rect.x + 14 * s, mid_y), rl.Vector2(rect.x + rect.width - 14 * s, mid_y), max(1.0, 1.5 * s), PB_WHITE_LINE)

  cell_w = rect.width / 2.0 - 28 * s

  def _cell(cx: float, cy: float, label: str, val: str, sub: str, val_col: rl.Color) -> None:
    _draw_text_fitted(font_mono, label, cx, cy + 4 * s, cell_w, 13 * s, PB_MUTED, align="left")
    _draw_text_fitted(font_bold, val, cx, cy + 20 * s, cell_w, 40 * s, val_col, align="left")
    _draw_text_fitted(font_mono, sub, cx, cy + 68 * s, cell_w, 14 * s, PB_MUTED, align="left")

  _cell(rect.x + 16 * s, grid_top + 2 * s, "ASSISTED", f"{dist_val} {dist_unit}", f"{overall_pct}% OVERALL", PB_EMERALD)
  _cell(mid_x + 14 * s, grid_top + 2 * s, "DRIVES", f"{trips}", f"{clean_trips} CLEAN 0-NAG", PB_WHITE)
  _cell(rect.x + 16 * s, mid_y + 4 * s, "LONGEST RUN", f"{run_val} {run_unit}", "CONTINUOUS SMOOTH", PB_CYAN)
  _cell(mid_x + 14 * s, mid_y + 4 * s, "BEST STREAK", f"{longest_days}D", f"NOW {current_days}D", PB_ORANGE)


def draw_deck_counter(rect: rl.Rectangle, idx: int, total: int) -> None:
  """Compact monospace page counter pill at bottom-right for mici Pit Board decks."""
  if total <= 1:
    return
  s = rect.height / 240.0
  font_mono = gui_app.font(FontWeight.MONO)
  txt = f"{idx + 1:02d}/{total:02d}"
  pill_w = 72 * s
  pill_h = 26 * s
  pill = rl.Rectangle(rect.x + rect.width - pill_w - 12 * s, rect.y + rect.height - pill_h - 10 * s, pill_w, pill_h)
  rl.draw_rectangle_rounded(pill, 0.3, 4, rl.Color(0, 0, 0, 195))
  rl.draw_rectangle_lines_ex(pill, max(1.0, 1.5 * s), rl.Color(255, 255, 255, 72))
  _draw_text_fitted(font_mono, txt, pill.x + pill_w / 2.0, pill.y + 5 * s, pill_w - 10 * s, 15 * s, PB_WHITE, align="center")
