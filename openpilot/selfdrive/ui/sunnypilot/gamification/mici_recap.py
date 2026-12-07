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
  PB_MUTED,
  PB_WHITE,
  draw_deck_counter,
  draw_home_tile,
  draw_lifetime_stats_board,
  draw_locked_achievement_card,
  draw_pb_board,
  draw_streak_board,
  draw_trip_gauge,
  draw_unlock_poster,
  format_distance,
)
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.sunnypilot.gamification.snapshot_store import SnapshotStore
from openpilot.system.ui.lib.application import FontWeight, MousePos, gui_app
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.lib.text_measure import measure_text_cached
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
    # Manual tap pauses auto-dismiss countdown and steps through beats (or extra unlocks)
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

    if kind == "trip":
      target_pct = int(payload.get("engagement_pct", 0))
      u = min(1.0, elapsed / TRIP_SWEEP_S)
      eased = 1.0 - (1.0 - u) ** 3
      shown_pct = max(0, int(round(target_pct * eased)))
      draw_trip_gauge(rect, shown_pct, float(payload.get("assisted_m", 0.0)), is_metric)
    elif kind == "streak":
      draw_streak_board(rect, payload)
    elif kind == "pb":
      draw_pb_board(rect, payload, is_metric)
    elif kind == "unlock":
      unlocks = payload if isinstance(payload, list) else [payload]
      idx = min(self._unlock_cycle_idx, len(unlocks) - 1)
      rem = max(0, len(unlocks) - 1 - idx)
      draw_unlock_poster(rect, unlocks[idx], anim_frame=anim_frame, more_count=rem)
    elif kind == "tile":
      draw_home_tile(rect, payload, is_metric)

    # Subtle 3px top beat progress scrubber during auto-play
    if self._auto_play and dur > 0:
      ratio = min(1.0, elapsed / dur)
      rl.draw_rectangle_rec(rl.Rectangle(rect.x, rect.y, rect.width * ratio, 3), rl.Color(255, 255, 255, 160))


def _build_bests_cards(snap: dict[str, Any]) -> list[tuple[str, Any]]:
  cards: list[tuple[str, Any]] = []
  all_time = snap.get("all_time_bests") or {}
  at_specs = (
    ("longest_run_m", "PB . LONGEST RUN"),
    ("clean_run_m", "PB . CLEAN RUN"),
    ("trip_assisted_m", "PB . TRIP MILES"),
  )
  for metric, header in at_specs:
    entry = all_time.get(metric)
    if isinstance(entry, dict) and float(entry.get("value", 0.0)) > 0.0:
      val = float(entry["value"])
      prev = float(entry.get("prev_value", 0.0))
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

  if not cards:
    last_trip = snap.get("last_trip") or {}
    for pb in (last_trip.get("personal_bests") or []):
      cards.append(("pb", pb))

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


class MiciPitBoardDeck(NavWidget):
  """Full-screen offroad Pit Board card browser (tap right=next, tap left=prev, swipe down=back)."""

  def __init__(self, cards: list[tuple[str, Any]]):
    super().__init__()
    self._cards: list[tuple[str, Any]] = list(cards)
    self._idx: int = 0

  def _handle_mouse_release(self, mouse_pos: MousePos):
    if self.is_dismissing or not self._cards:
      return
    rel_x = mouse_pos.x - self._rect.x
    if rel_x >= self._rect.width * 0.4:
      self._idx = (self._idx + 1) % len(self._cards)
    else:
      self._idx = (self._idx - 1) % len(self._cards)

  def _render(self, rect: rl.Rectangle):
    if ui_state.started and not self.is_dismissing:
      self.dismiss()
      return
    rl.draw_rectangle_rec(rect, PB_BLACK)
    if not self._cards:
      font = gui_app.font(FontWeight.BOLD)
      font_m = gui_app.font(FontWeight.MONO)
      t1 = "PIT BOARD READY"
      m1 = measure_text_cached(font, t1, 44)
      rl.draw_text_ex(font, t1, rl.Vector2(rect.x + (rect.width - m1.x) / 2, rect.y + 76), 44, 0, PB_WHITE)
      t2 = "TAKE A DRIVE TO START"
      m2 = measure_text_cached(font_m, t2, 18)
      rl.draw_text_ex(font_m, t2, rl.Vector2(rect.x + (rect.width - m2.x) / 2, rect.y + 144), 18, 0, PB_MUTED)
      return

    kind, payload = self._cards[self._idx]
    is_metric = ui_state.is_metric
    anim_frame = int(rl.get_time() / ASCII_FLIP_S) % 2

    if kind == "tile":
      draw_home_tile(rect, payload, is_metric, right_label="NEXT")
    elif kind == "lifetime":
      draw_lifetime_stats_board(rect, payload, is_metric)
    elif kind == "streak":
      draw_streak_board(rect, payload)
    elif kind == "trip":
      draw_trip_gauge(rect, int(payload.get("engagement_pct", 0)), float(payload.get("assisted_m", 0.0)), is_metric)
    elif kind == "pb":
      draw_pb_board(rect, payload, is_metric)
    elif kind == "unlock":
      draw_unlock_poster(rect, payload, anim_frame=anim_frame, more_count=0)
    elif kind == "locked":
      draw_locked_achievement_card(rect, payload, is_metric)

    draw_deck_counter(rect, self._idx, len(self._cards))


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

    bests_cards = _build_bests_cards(snap)
    if bests_cards:
      n_bests = len(bests_cards)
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
    cards: list[tuple[str, Any]] = [
      ("tile", profile),
      ("lifetime", profile),
      ("streak", profile.get("streak") or {}),
    ]
    last_trip = snap.get("last_trip")
    if last_trip and last_trip.get("trip"):
      cards.append(("trip", last_trip["trip"]))
    gui_app.push_widget(MiciPitBoardDeck(cards))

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
    cards: list[tuple[str, Any]] = [("unlock", a) for a in unlocked] + [("locked", a) for a in locked]
    gui_app.push_widget(MiciPitBoardDeck(cards))

  def _open_bests(self):
    snap = self._store.get_or_empty_snapshot(force=True)
    cards = _build_bests_cards(snap)
    if not cards:
      cards = [("lifetime", snap.get("profile") or {})]
    gui_app.push_widget(MiciPitBoardDeck(cards))

  def _open_last_recap(self):
    if self._recap.load_latest(auto_play=True):
      gui_app.push_widget(self._recap)


MiciPitBoardViewer = MiciPitBoardMenu
