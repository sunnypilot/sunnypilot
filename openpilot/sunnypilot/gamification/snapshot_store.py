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

from openpilot.sunnypilot.gamification.paths import seen_trip_path, ui_snapshot_path


class SnapshotStore:
  """Zero-SQLite, mtime-cached offroad UI reader for ui_snapshot.json."""

  POLL_INTERVAL_S = 1.0

  def __init__(self, snapshot_file: Path | None = None, seen_file: Path | None = None) -> None:
    self._snapshot_file = snapshot_file or ui_snapshot_path()
    self._seen_file = seen_file or seen_trip_path()
    self._last_poll_t: float = 0.0
    self._last_mtime: float = -1.0
    self._cached: dict[str, Any] | None = None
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
