"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

import json
import os
import time
from pathlib import Path
from typing import Any

from openpilot.sunnypilot.gamification.models import SCHEMA_VERSION
from openpilot.sunnypilot.gamification.paths import seen_trip_path, ui_snapshot_path
from openpilot.sunnypilot.gamification.rules import load_catalog


def build_empty_snapshot() -> dict[str, Any]:
  """Build a zero-state Pit Board snapshot directly from the static catalog."""
  catalog = load_catalog()
  achievements_list = [
    {
      "id": entry["id"],
      "title": entry["title"],
      "lines": entry["lines"],
      "category": entry["category"],
      "tier": entry["tier"],
      "priority": entry["priority"],
      "color": entry["color"],
      "description": entry["description"],
      "frames": entry["frames"],
      "unlocked": False,
      "unlocked_date": None,
      "progress": 0.0,
      "target": float(entry["rule"].get("threshold", 1.0)),
      "index": idx + 1,
      "total_catalog": len(catalog),
    }
    for idx, entry in enumerate(catalog)
  ]
  return {
    "schema_version": SCHEMA_VERSION,
    "updated_at_epoch": 0,
    "last_trip": None,
    "profile": {
      "streak": {
        "current_days": 0,
        "longest_days": 0,
        "grace_used_this_week": 0,
        "grace_days_left": 2,
        "is_new_best": False,
        "blocks": ["open"] * 7,
      },
      "lifetime": {
        "trips": 0,
        "total_m": 0.0,
        "assisted_m": 0.0,
        "duration_s": 0.0,
        "mads_only_m": 0.0,
        "mads_only_s": 0.0,
        "clean_trips": 0,
        "clean_m": 0.0,
        "max_smooth_run_m": 0.0,
      },
      "unlocked_count": 0,
      "total_achievements": len(catalog),
      "unsynced_trips": 0,
    },
    "all_time_bests": {},
    "model_bests": [],
    "achievements": achievements_list,
    "recent_trips": [],
  }


class SnapshotStore:
  """Zero-SQLite, mtime-cached offroad UI reader for ui_snapshot.json."""

  POLL_INTERVAL_S = 1.0

  def __init__(self, snapshot_file: Path | None = None, seen_file: Path | None = None) -> None:
    self._snapshot_file = snapshot_file or ui_snapshot_path()
    self._seen_file = seen_file or seen_trip_path()
    self._last_poll_t: float = 0.0
    self._last_mtime: float = -1.0
    self._cached: dict[str, Any] | None = None
    self._empty_cache: dict[str, Any] | None = None
    self._seen_trip_id: str | None = self._read_seen_trip_id()

  def _read_seen_trip_id(self) -> str | None:
    try:
      txt = self._seen_file.read_text(encoding="utf-8").strip()
      return txt or None
    except OSError:
      return None

  def get_snapshot(self, force: bool = False) -> dict[str, Any] | None:
    now = time.monotonic()
    if not force and (now - self._last_poll_t) < self.POLL_INTERVAL_S:
      return self._cached
    self._last_poll_t = now

    try:
      mtime = os.path.getmtime(self._snapshot_file)
    except OSError:
      self._cached = None
      self._last_mtime = -1.0
      return None

    if force or mtime != self._last_mtime:
      try:
        self._cached = json.loads(self._snapshot_file.read_text(encoding="utf-8"))
        self._last_mtime = mtime
        # Re-read seen marker in case CLI reset/demo cleared it
        self._seen_trip_id = self._read_seen_trip_id()
      except Exception:
        return self._cached
    return self._cached

  def get_or_empty_snapshot(self, force: bool = False) -> dict[str, Any]:
    snap = self.get_snapshot(force=force)
    if snap is not None:
      return snap
    if self._empty_cache is None:
      self._empty_cache = build_empty_snapshot()
    return self._empty_cache

  def latest_trip_id(self) -> str | None:
    snap = self.get_snapshot()
    if not snap or not snap.get("last_trip"):
      return None
    trip = snap["last_trip"].get("trip")
    return trip.get("trip_id") if isinstance(trip, dict) else None

  def has_unseen_trip(self) -> bool:
    tid = self.latest_trip_id()
    return tid is not None and tid != self._seen_trip_id

  def mark_trip_seen(self, trip_id: str | None = None) -> None:
    tid = trip_id or self.latest_trip_id()
    if not tid:
      return
    self._seen_trip_id = tid
    try:
      self._seen_file.parent.mkdir(parents=True, exist_ok=True)
      self._seen_file.write_text(tid, encoding="utf-8")
    except OSError:
      pass
