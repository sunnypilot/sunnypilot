"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

from typing import Any

import raylib_nb as rl

from openpilot.selfdrive.ui.sunnypilot.gamification.pit_board import (
  PB_BLACK,
  PB_CYAN,
  PB_DARK_BORDER,
  PB_DARK_CARD,
  PB_EMERALD,
  PB_WHITE,
  draw_badge_card,
  draw_drives_card,
  draw_home_tile,
  draw_pb_board,
  draw_stat_hero_card,
  draw_streak_board,
  draw_trip_gauge,
  draw_unlock_poster,
  format_distance,
)
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.sunnypilot.gamification.snapshot_store import SnapshotStore
from openpilot.system.ui.lib.application import FontWeight, MousePos, gui_app
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.widgets import Widget
from openpilot.system.ui.widgets.scroller_tici import Scroller

TRIP_SWEEP_S = 0.55
ASCII_FLIP_S = 0.55


class TiciPitBoardModal(Widget):
  """Comma 3X (2160x1080) offroad post-drive 2x2 Pit Board Mosaic overlay."""

  def __init__(self, snapshot_store: SnapshotStore):
    super().__init__()
    self._store = snapshot_store
    self._snapshot: dict[str, Any] | None = None
    self._show_t: float = 0.0
    self._unlock_idx: int = 0
    self._close_rect = rl.Rectangle(0, 0, 0, 0)
    self._unlock_rect = rl.Rectangle(0, 0, 0, 0)

  @property
  def covers_screen(self) -> bool:
    return True

  def load_latest(self) -> bool:
    snap = self._store.get_snapshot(force=True)
    if not snap or not snap.get("last_trip"):
      return False
    self._snapshot = snap
    self._unlock_idx = 0
    self._show_t = rl.get_time()
    return True

  def _handle_mouse_release(self, mouse_pos: MousePos):
    pt = rl.Vector2(mouse_pos.x, mouse_pos.y)
    if rl.check_collision_point_rec(pt, self._close_rect):
      gui_app.pop_widget()
      return

    if self._snapshot and rl.check_collision_point_rec(pt, self._unlock_rect):
      unlocks = (self._snapshot.get("last_trip") or {}).get("new_unlocks") or []
      if len(unlocks) > 1:
        self._unlock_idx = (self._unlock_idx + 1) % len(unlocks)
        return

    if mouse_pos.y < self._rect.y + 110:
      gui_app.pop_widget()

  def _render(self, rect: rl.Rectangle):
    if ui_state.started:
      gui_app.pop_widget()
      return
    rl.draw_rectangle_rec(rect, PB_BLACK)
    if not self._snapshot:
      return

    snap = self._snapshot
    last_trip = snap.get("last_trip") or {}
    trip = last_trip.get("trip") or {}
    profile = snap.get("profile") or {}
    streak = profile.get("streak") or {}
    pbs = last_trip.get("personal_bests") or []
    unlocks = last_trip.get("new_unlocks") or []
    model_bests = snap.get("model_bests") or []

    is_metric = ui_state.is_metric
    now = rl.get_time()
    elapsed = max(0.0, now - self._show_t)
    anim_frame = int(now / ASCII_FLIP_S) % 2

    pad = 40
    hdr_h = 84
    font_bold = gui_app.font(FontWeight.BOLD)
    font_mono = gui_app.font(FontWeight.MONO)

    rl.draw_text_ex(font_bold, "DRIVE RECAP", rl.Vector2(rect.x + pad, rect.y + 24), 48, 0, PB_WHITE)

    close_w, close_h = 220, 68
    self._close_rect = rl.Rectangle(rect.x + rect.width - pad - close_w, rect.y + 18, close_w, close_h)
    rl.draw_rectangle_rounded(self._close_rect, 0.25, 6, PB_DARK_CARD)
    rl.draw_rectangle_lines_ex(self._close_rect, 2, PB_DARK_BORDER)
    c_txt = "CLOSE"
    cm = measure_text_cached(font_mono, c_txt, 28)
    rl.draw_text_ex(
      font_mono, c_txt,
      rl.Vector2(self._close_rect.x + (close_w - cm.x) / 2, self._close_rect.y + (close_h - cm.y) / 2),
      28, 0, PB_WHITE,
    )

    gap = 28
    grid_y = rect.y + hdr_h + 24
    cell_w = (rect.width - 2 * pad - gap) / 2.0
    cell_h = (rect.height - hdr_h - 24 - pad - gap) / 2.0

    r_tl = rl.Rectangle(rect.x + pad, grid_y, cell_w, cell_h)
    r_tr = rl.Rectangle(rect.x + pad + cell_w + gap, grid_y, cell_w, cell_h)
    r_bl = rl.Rectangle(rect.x + pad, grid_y + cell_h + gap, cell_w, cell_h)
    r_br = rl.Rectangle(rect.x + pad + cell_w + gap, grid_y + cell_h + gap, cell_w, cell_h)
    self._unlock_rect = r_bl

    target_pct = int(trip.get("engagement_pct", 0))
    u = min(1.0, elapsed / TRIP_SWEEP_S)
    shown_pct = int(round(target_pct * (1.0 - (1.0 - u) ** 3)))
    draw_trip_gauge(r_tl, shown_pct, float(trip.get("assisted_m", 0.0)), is_metric, dm_nags=int(trip.get("dm_nags", 0)))

    draw_streak_board(r_tr, streak)

    if unlocks:
      idx = min(self._unlock_idx, len(unlocks) - 1)
      rem = max(0, len(unlocks) - 1 - idx)
      draw_unlock_poster(r_bl, unlocks[idx], anim_frame=anim_frame, more_count=rem)
    else:
      draw_drives_card(r_bl, profile)

    if pbs:
      draw_pb_board(r_br, pbs[0], is_metric)
    elif model_bests:
      top_m = model_bests[0]
      fallback_pb = {
        "header": "BEST . LONGEST RUN",
        "scope": top_m.get("scope", "MODEL"),
        "unit_type": "distance",
        "value": top_m.get("longest_run_m", 0.0),
        "prev_value": top_m.get("best_clean_run_m", 0.0),
        "delta": 0.0,
      }
      draw_pb_board(r_br, fallback_pb, is_metric)
    else:
      draw_home_tile(r_br, profile, is_metric)


class _PitBoardRowWidget(Widget):
  """Two side-by-side OLED Pit Board cards inside a tici Scroller."""

  def __init__(self, left_item: tuple[str, Any], right_item: tuple[str, Any] | None, row_height: int = 330):
    super().__init__()
    self._left = left_item
    self._right = right_item
    self._row_height = row_height
    self.set_rect(rl.Rectangle(0, 0, 1400, row_height))

  def _draw_slot(self, rect: rl.Rectangle, item: tuple[str, Any], is_metric: bool, anim_frame: int) -> None:
    kind, payload = item
    if kind == "assisted":
      lifetime = payload.get("lifetime") or {}
      total_m = float(lifetime.get("total_m", 0.0))
      assisted_m = float(lifetime.get("assisted_m", 0.0))
      pct = int(round((assisted_m / total_m) * 100.0)) if total_m > 1.0 else 0
      dist_val, dist_unit = format_distance(assisted_m, is_metric)
      draw_stat_hero_card(rect, "ASSISTED", f"{pct}% OVERALL", dist_val, dist_unit, PB_EMERALD, fill_ratio=pct / 100.0)
    elif kind == "streak":
      draw_streak_board(rect, payload)
    elif kind == "drives":
      draw_drives_card(rect, payload)
    elif kind == "longest":
      lifetime = payload.get("lifetime") or {}
      run_val, run_unit = format_distance(float(lifetime.get("max_smooth_run_m", 0.0)), is_metric)
      draw_stat_hero_card(rect, "LONGEST RUN", "SMOOTH", run_val, run_unit, PB_CYAN, sub_text="UNINTERRUPTED ASSISTED")
    elif kind == "trip":
      draw_trip_gauge(rect, int(payload.get("engagement_pct", 0)), float(payload.get("assisted_m", 0.0)), is_metric, dm_nags=int(payload.get("dm_nags", 0)))
    elif kind == "pb":
      draw_pb_board(rect, payload, is_metric)
    elif kind == "badge":
      draw_badge_card(rect, payload, is_metric, anim_frame=anim_frame, more_count=0)

  def _render(self, rect: rl.Rectangle):
    gap = 24
    col_w = (rect.width - gap) / 2.0
    is_metric = ui_state.is_metric
    anim_frame = int(rl.get_time() / ASCII_FLIP_S) % 2

    self._draw_slot(rl.Rectangle(rect.x, rect.y, col_w, rect.height), self._left, is_metric, anim_frame)
    if self._right is not None:
      self._draw_slot(rl.Rectangle(rect.x + col_w + gap, rect.y, col_w, rect.height), self._right, is_metric, anim_frame)


class TiciPitBoardPanel(Widget):
  """Dedicated 'Pit Board' tab in SettingsLayoutSP on comma 3X (scrollable OLED Trophy Wall)."""

  def __init__(self, snapshot_store: SnapshotStore | None = None):
    super().__init__()
    self._store = snapshot_store or SnapshotStore()
    self._scroller = Scroller([], line_separator=False, spacing=24)
    self._built_updated_at: int = -1

  def show_event(self):
    super().show_event()
    self._rebuild_if_needed(force=True)
    self._scroller.show_event()

  def _rebuild_if_needed(self, force: bool = False):
    snap = self._store.get_or_empty_snapshot(force=force)
    updated_at = int(snap.get("updated_at_epoch", 0))
    if not force and updated_at == self._built_updated_at:
      return
    self._built_updated_at = updated_at

    rows: list[Widget] = []
    profile = snap.get("profile") or {}
    streak = profile.get("streak") or {}
    rows.append(_PitBoardRowWidget(("assisted", profile), ("streak", streak), row_height=330))
    rows.append(_PitBoardRowWidget(("drives", profile), ("longest", profile), row_height=330))

    last_trip = snap.get("last_trip")
    all_time = snap.get("all_time_bests") or {}
    pb_cards: list[dict[str, Any]] = []
    if last_trip and (last_trip.get("personal_bests") or []):
      pb_cards.extend(last_trip["personal_bests"])
    else:
      for metric, header in (("longest_run_m", "PB . LONGEST RUN"), ("clean_run_m", "PB . CLEAN RUN")):
        entry = all_time.get(metric)
        val = float(entry.get("value", 0.0)) if isinstance(entry, dict) else 0.0
        prev = float(entry.get("prev_value", 0.0)) if isinstance(entry, dict) else 0.0
        pb_cards.append({
          "header": header,
          "scope": "ALL TIME",
          "unit_type": "distance",
          "value": val,
          "prev_value": prev,
          "delta": max(0.0, val - prev),
        })

    if last_trip and last_trip.get("trip"):
      right = ("pb", pb_cards[0]) if pb_cards else None
      rows.append(_PitBoardRowWidget(("trip", last_trip["trip"]), right, row_height=330))
    elif pb_cards:
      right = ("pb", pb_cards[1]) if len(pb_cards) > 1 else None
      rows.append(_PitBoardRowWidget(("pb", pb_cards[0]), right, row_height=330))

    # Trophy Wall: unlocked first (animated ASCII), then locked (ghosted ASCII + progress)
    achs = list(snap.get("achievements") or [])
    unlocked = [a for a in achs if a.get("unlocked")]
    locked = [a for a in achs if not a.get("unlocked")]
    locked.sort(
      key=lambda a: (
        int(a.get("tier", 0)),
        -(float(a.get("progress", 0.0)) / max(1.0, float(a.get("target", 1.0)))),
      )
    )

    ordered_cards: list[tuple[str, Any]] = [("badge", a) for a in (*unlocked, *locked)]
    for i in range(0, len(ordered_cards), 2):
      left_c = ordered_cards[i]
      right_c = ordered_cards[i + 1] if i + 1 < len(ordered_cards) else None
      rows.append(_PitBoardRowWidget(left_c, right_c, row_height=300))

    self._scroller = Scroller(rows, line_separator=False, spacing=24)

  def _render(self, rect: rl.Rectangle):
    self._rebuild_if_needed(force=False)
    self._scroller.render(rect)
