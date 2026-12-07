"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

from typing import Any

import raylib_nb as rl

from openpilot.selfdrive.ui.mici.widgets.button import BigButton, BigParamControl
from openpilot.selfdrive.ui.sunnypilot.gamification.pit_board import (
  PB_BLACK,
  PB_CYAN,
  PB_EMERALD,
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
from openpilot.system.ui.lib.application import MousePos, gui_app
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.widgets import Widget
from openpilot.system.ui.widgets.nav_widget import NavWidget
from openpilot.system.ui.widgets.scroller import NavScroller

TRIP_SWEEP_S = 0.45
ASCII_FLIP_S = 0.55
BEAT_DURATIONS = {
  "trip": 3.0,
  "streak": 2.8,
  "pb": 3.2,
  "unlock": 3.5,
  "tile": 3.0,
}


class MiciPitBoardRecap(NavWidget):
  """Offroad-only post-drive Pit Board reel for comma four (536x240 OLED)."""

  def __init__(self, snapshot_store: SnapshotStore):
    super().__init__()
    self._store = snapshot_store
    self._snapshot: dict[str, Any] | None = None
    self._beats: list[tuple[str, Any]] = []
    self._beat_idx: int = 0
    self._beat_start_t: float = 0.0
    self._unlock_cycle_idx: int = 0
    self._auto_play: bool = True

  def load_latest(self, auto_play: bool = True) -> bool:
    snap = self._store.get_snapshot(force=True)
    if not snap:
      return False
    self._snapshot = snap
    self._auto_play = auto_play
    self._beats = self._build_beats(snap)
    self._beat_idx = 0
    self._unlock_cycle_idx = 0
    self._beat_start_t = rl.get_time()
    return bool(self._beats)

  def _build_beats(self, snap: dict[str, Any]) -> list[tuple[str, Any]]:
    beats: list[tuple[str, Any]] = []
    last_trip = snap.get("last_trip")
    profile = snap.get("profile", {})

    if last_trip and last_trip.get("trip"):
      beats.append(("trip", last_trip["trip"]))

    if profile.get("streak"):
      beats.append(("streak", profile["streak"]))

    if last_trip:
      pbs = last_trip.get("personal_bests") or []
      if pbs:
        beats.append(("pb", pbs[0]))

      unlocks = last_trip.get("new_unlocks") or []
      if unlocks:
        beats.append(("unlock", unlocks))

    if not beats:
      beats.append(("tile", profile))
    return beats

  def show_event(self):
    super().show_event()
    self._beat_start_t = rl.get_time()

  def _handle_mouse_release(self, mouse_pos: MousePos):
    if self.is_dismissing or not self._beats:
      return
    rel_x = mouse_pos.x - self._rect.x
    self._auto_play = False
    kind, payload = self._beats[self._beat_idx]
    if rel_x >= self._rect.width * 0.35:
      if kind == "unlock" and isinstance(payload, list) and self._unlock_cycle_idx + 1 < len(payload):
        self._unlock_cycle_idx += 1
      elif self._beat_idx + 1 < len(self._beats):
        self._beat_idx += 1
        self._unlock_cycle_idx = 0
      else:
        self.dismiss()
        return
    else:
      if kind == "unlock" and self._unlock_cycle_idx > 0:
        self._unlock_cycle_idx -= 1
      elif self._beat_idx > 0:
        self._beat_idx -= 1
        self._unlock_cycle_idx = 0
    self._beat_start_t = rl.get_time()

  def _render(self, rect: rl.Rectangle):
    if ui_state.started and not self.is_dismissing:
      self.dismiss()
      return
    rl.draw_rectangle_rec(rect, PB_BLACK)
    if not self._beats:
      return

    now = rl.get_time()
    elapsed = max(0.0, now - self._beat_start_t)
    kind, payload = self._beats[self._beat_idx]
    dur = BEAT_DURATIONS.get(kind, 3.0)

    if self._auto_play and elapsed >= dur and not self.is_dismissing:
      if self._beat_idx + 1 < len(self._beats):
        self._beat_idx += 1
        self._unlock_cycle_idx = 0
        self._beat_start_t = now
        elapsed = 0.0
        kind, payload = self._beats[self._beat_idx]
        dur = BEAT_DURATIONS.get(kind, 3.0)
      else:
        self.dismiss()
        return

    is_metric = ui_state.is_metric
    anim_frame = int(now / ASCII_FLIP_S) % 2
    card_rect = rl.Rectangle(rect.x + 12, rect.y + 16, rect.width - 24, rect.height - 32)

    if kind == "trip":
      target_pct = int(payload.get("engagement_pct", 0))
      u = min(1.0, elapsed / TRIP_SWEEP_S)
      eased = 1.0 - (1.0 - u) ** 3
      shown_pct = max(0, int(round(target_pct * eased)))
      draw_trip_gauge(card_rect, shown_pct, float(payload.get("assisted_m", 0.0)), is_metric, dm_nags=int(payload.get("dm_nags", 0)))
    elif kind == "streak":
      draw_streak_board(card_rect, payload)
    elif kind == "pb":
      draw_pb_board(card_rect, payload, is_metric)
    elif kind == "unlock":
      unlocks = payload if isinstance(payload, list) else [payload]
      idx = min(self._unlock_cycle_idx, len(unlocks) - 1)
      rem = max(0, len(unlocks) - 1 - idx)
      draw_unlock_poster(card_rect, unlocks[idx], anim_frame=anim_frame, more_count=rem)
    elif kind == "tile":
      draw_home_tile(card_rect, payload, is_metric)

    # Subtle 3px top progress bar during auto-play
    if self._auto_play and dur > 0:
      ratio = min(1.0, elapsed / dur)
      rl.draw_rectangle_rec(rl.Rectangle(rect.x, rect.y, rect.width * ratio, 3), rl.Color(255, 255, 255, 140))


def _build_bests_cards(snap: dict[str, Any], include_empty_slots: bool = False) -> list[tuple[str, Any]]:
  cards: list[tuple[str, Any]] = []
  all_time = snap.get("all_time_bests") or {}
  at_specs = (
    ("longest_run_m", "PB . LONGEST RUN"),
    ("clean_run_m", "PB . CLEAN RUN"),
    ("trip_assisted_m", "PB . TRIP MILES"),
  )
  for metric, header in at_specs:
    entry = all_time.get(metric)
    val = float(entry.get("value", 0.0)) if isinstance(entry, dict) else 0.0
    prev = float(entry.get("prev_value", 0.0)) if isinstance(entry, dict) else 0.0
    if val > 0.0 or include_empty_slots:
      cards.append((
        "pb",
        {
          "header": header,
          "scope": "ALL TIME",
          "unit_type": "distance",
          "value": val,
          "prev_value": prev,
          "delta": max(0.0, val - prev),
        },
      ))

  for mb in (snap.get("model_bests") or []):
    scope = str(mb.get("scope", "MODEL"))
    longest = float(mb.get("longest_run_m", 0.0))
    if longest > 0.0:
      cards.append((
        "pb",
        {
          "header": "BEST . LONGEST RUN",
          "scope": scope,
          "unit_type": "distance",
          "value": longest,
          "prev_value": float(mb.get("best_clean_run_m", 0.0)),
          "delta": max(0.0, longest - float(mb.get("best_clean_run_m", 0.0))),
        },
      ))
    eng = float(mb.get("best_engagement_pct", 0.0))
    if eng > 0.0:
      cards.append((
        "pb",
        {
          "header": "BEST . ENGAGEMENT",
          "scope": scope,
          "unit_type": "percent",
          "value": eng,
          "prev_value": 0.0,
          "delta": eng,
        },
      ))

  return cards


class MiciPitBoardCard(Widget):
  """Single Pit Board card sized cleanly for native comma four horizontal NavScroller."""

  def __init__(self, kind: str, payload: Any, width: int = 436, height: int = 190):
    super().__init__()
    self._kind = kind
    self._payload = payload
    self.set_rect(rl.Rectangle(0, 0, width, height))

  def _render(self, rect: rl.Rectangle):
    is_metric = ui_state.is_metric
    anim_frame = int(rl.get_time() / ASCII_FLIP_S) % 2

    if self._kind == "assisted":
      lifetime = self._payload.get("lifetime") or {}
      total_m = float(lifetime.get("total_m", 0.0))
      assisted_m = float(lifetime.get("assisted_m", 0.0))
      pct = int(round((assisted_m / total_m) * 100.0)) if total_m > 1.0 else 0
      dist_val, dist_unit = format_distance(assisted_m, is_metric)
      draw_stat_hero_card(
        rect,
        label="ASSISTED",
        right_label=f"{pct}% OVERALL",
        value_str=dist_val,
        unit_str=dist_unit,
        accent=PB_EMERALD,
        fill_ratio=pct / 100.0,
      )
    elif self._kind == "streak":
      draw_streak_board(rect, self._payload)
    elif self._kind == "drives":
      draw_drives_card(rect, self._payload)
    elif self._kind == "longest":
      lifetime = self._payload.get("lifetime") or {}
      run_val, run_unit = format_distance(float(lifetime.get("max_smooth_run_m", 0.0)), is_metric)
      draw_stat_hero_card(
        rect,
        label="LONGEST RUN",
        right_label="SMOOTH",
        value_str=run_val,
        unit_str=run_unit,
        accent=PB_CYAN,
        sub_text="UNINTERRUPTED ASSISTED",
      )
    elif self._kind == "trip":
      draw_trip_gauge(
        rect,
        int(self._payload.get("engagement_pct", 0)),
        float(self._payload.get("assisted_m", 0.0)),
        is_metric,
        dm_nags=int(self._payload.get("dm_nags", 0)),
      )
    elif self._kind == "pb":
      draw_pb_board(rect, self._payload, is_metric)
    elif self._kind == "badge":
      draw_badge_card(rect, self._payload, is_metric, anim_frame=anim_frame, more_count=0)


class MiciPitBoardScroller(NavScroller):
  """Native comma four horizontal swipe carousel of OLED Pit Board cards."""

  def __init__(self, cards: list[MiciPitBoardCard]):
    super().__init__()
    self._scroller.add_widgets(cards)

  def _update_state(self):
    if ui_state.started and not self.is_dismissing:
      self.dismiss()
      return
    super()._update_state()


class MiciPitBoardMenu(NavScroller):
  """Native comma four offroad Pit Board hub: stats, badges, personal bests, and recap."""

  def __init__(self, snapshot_store: SnapshotStore):
    super().__init__()
    self._store = snapshot_store
    self._snap: dict[str, Any] = self._store.get_or_empty_snapshot(force=False)
    self._recap = MiciPitBoardRecap(self._store)

    self._stats_btn = BigButton(tr("stats"), value="0 drives")
    self._stats_btn.set_click_callback(self._open_stats)

    self._badges_btn = BigButton(tr("badges"), value="0/26 unlocked")
    self._badges_btn.set_click_callback(self._open_badges)

    self._bests_btn = BigButton(tr("bests"), value="drive to set")
    self._bests_btn.set_click_callback(self._open_bests)

    self._recap_btn = BigButton(tr("last recap"), value="")
    self._recap_btn.set_click_callback(self._open_last_recap)
    self._recap_btn.set_visible(False)

    self._toggle = BigParamControl(
      tr("post-drive recap"),
      "DrivingGamification",
      description=tr("Show an offroad Pit Board recap of your assisted miles, streak, personal bests, and newly unlocked badges after driving."),
    )

    self._scroller.add_widgets([
      self._stats_btn,
      self._badges_btn,
      self._bests_btn,
      self._recap_btn,
      self._toggle,
    ])

  def _refresh_summary(self):
    snap = self._store.get_or_empty_snapshot(force=True)
    self._snap = snap
    is_metric = ui_state.is_metric
    profile = snap.get("profile") or {}
    lifetime = profile.get("lifetime") or {}
    streak = profile.get("streak") or {}
    trips = int(lifetime.get("trips", 0))
    days = int(streak.get("current_days", 0))
    unlocked = int(profile.get("unlocked_count", 0))
    total_ach = int(profile.get("total_achievements", 26))

    if trips > 0:
      dist_val, dist_unit = format_distance(float(lifetime.get("assisted_m", 0.0)), is_metric)
      self._stats_btn.set_value(f"{dist_val} {dist_unit.lower()} . {days}d")
    else:
      self._stats_btn.set_value("0 drives")

    self._badges_btn.set_value(f"{unlocked}/{total_ach} unlocked")

    recorded_bests = _build_bests_cards(snap, include_empty_slots=False)
    if recorded_bests:
      n_bests = len(recorded_bests)
      self._bests_btn.set_value(f"{n_bests} {'record' if n_bests == 1 else 'records'}")
    else:
      self._bests_btn.set_value("drive to set")

    last_trip = snap.get("last_trip")
    if last_trip and last_trip.get("trip"):
      trip = last_trip["trip"]
      pct = int(trip.get("engagement_pct", 0))
      td_val, td_unit = format_distance(float(trip.get("assisted_m", 0.0)), is_metric)
      self._recap_btn.set_value(f"{pct}% . {td_val} {td_unit.lower()}")
      self._recap_btn.set_visible(True)
    else:
      self._recap_btn.set_visible(False)

  def show_event(self):
    super().show_event()
    self._refresh_summary()
    self._toggle.refresh()

  def _open_stats(self):
    snap = self._store.get_or_empty_snapshot(force=True)
    profile = snap.get("profile") or {}
    cards = [
      MiciPitBoardCard("assisted", profile),
      MiciPitBoardCard("streak", profile.get("streak") or {}),
      MiciPitBoardCard("drives", profile),
      MiciPitBoardCard("longest", profile),
    ]
    last_trip = snap.get("last_trip")
    if last_trip and last_trip.get("trip"):
      cards.append(MiciPitBoardCard("trip", last_trip["trip"]))
    gui_app.push_widget(MiciPitBoardScroller(cards))

  def _open_badges(self):
    snap = self._store.get_or_empty_snapshot(force=True)
    achs = list(snap.get("achievements") or [])
    unlocked = [a for a in achs if a.get("unlocked")]
    locked = [a for a in achs if not a.get("unlocked")]
    locked.sort(
      key=lambda a: (
        int(a.get("tier", 0)),
        -(float(a.get("progress", 0.0)) / max(1.0, float(a.get("target", 1.0)))),
      )
    )
    cards = [MiciPitBoardCard("badge", a, width=456, height=190) for a in (*unlocked, *locked)]
    gui_app.push_widget(MiciPitBoardScroller(cards))

  def _open_bests(self):
    snap = self._store.get_or_empty_snapshot(force=True)
    bests = _build_bests_cards(snap, include_empty_slots=True)
    cards = [MiciPitBoardCard(kind, payload) for kind, payload in bests]
    gui_app.push_widget(MiciPitBoardScroller(cards))

  def _open_last_recap(self):
    if self._recap.load_latest(auto_play=True):
      gui_app.push_widget(self._recap)


MiciPitBoardViewer = MiciPitBoardMenu
