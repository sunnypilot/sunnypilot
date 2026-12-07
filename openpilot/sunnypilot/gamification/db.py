"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

import json
import os
import sqlite3
import tempfile
import time
from pathlib import Path
from typing import Any

from openpilot.sunnypilot.gamification.models import METERS_PER_MILE, SCHEMA_VERSION, TripRecord
from openpilot.sunnypilot.gamification.paths import backup_path, db_path, gamification_root, seen_trip_path, ui_snapshot_path
from openpilot.sunnypilot.gamification.rules import (
  compute_streak,
  evaluate_achievements,
  evaluate_personal_bests,
  load_catalog,
  short_model_scope,
)

MIN_STREAK_ASSISTED_M = METERS_PER_MILE  # 1 mi assisted/day counts toward daily streak
MIN_STREAK_ASSISTED_S = 180.0  # or 3 min moving assisted

SCHEMA_SQL = """
PRAGMA journal_mode=WAL;
PRAGMA synchronous=NORMAL;

CREATE TABLE IF NOT EXISTS trips (
  trip_id TEXT PRIMARY KEY,
  trip_seq INTEGER NOT NULL,
  schema_version INTEGER NOT NULL DEFAULT 1,
  local_date TEXT NOT NULL,
  time_bucket TEXT NOT NULL,
  duration_s REAL NOT NULL,
  moving_s REAL NOT NULL,
  total_m REAL NOT NULL,
  assisted_m REAL NOT NULL,
  mads_only_m REAL NOT NULL,
  mads_only_s REAL NOT NULL,
  dm_nags INTEGER NOT NULL,
  max_smooth_run_m REAL NOT NULL,
  model_id TEXT NOT NULL,
  model_name TEXT NOT NULL,
  synced_at INTEGER DEFAULT NULL
);

CREATE INDEX IF NOT EXISTS idx_trips_seq ON trips(trip_seq);
CREATE INDEX IF NOT EXISTS idx_trips_unsynced ON trips(synced_at) WHERE synced_at IS NULL;

CREATE TABLE IF NOT EXISTS daily_stats (
  local_date TEXT PRIMARY KEY,
  assisted_m REAL NOT NULL DEFAULT 0.0,
  assisted_s REAL NOT NULL DEFAULT 0.0,
  trips_count INTEGER NOT NULL DEFAULT 0,
  streak_counted INTEGER NOT NULL DEFAULT 0
);

CREATE TABLE IF NOT EXISTS model_bests (
  model_id TEXT PRIMARY KEY,
  model_name TEXT NOT NULL,
  longest_run_m REAL NOT NULL DEFAULT 0.0,
  best_engagement_pct REAL NOT NULL DEFAULT 0.0,
  best_clean_run_m REAL NOT NULL DEFAULT 0.0,
  total_assisted_m REAL NOT NULL DEFAULT 0.0,
  trips_count INTEGER NOT NULL DEFAULT 0
);

CREATE TABLE IF NOT EXISTS all_time_bests (
  metric TEXT PRIMARY KEY,
  value REAL NOT NULL DEFAULT 0.0,
  prev_value REAL NOT NULL DEFAULT 0.0,
  trip_id TEXT
);

CREATE TABLE IF NOT EXISTS achievements (
  achievement_id TEXT PRIMARY KEY,
  unlocked_date TEXT NOT NULL,
  trip_id TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS meta (
  key TEXT PRIMARY KEY,
  value TEXT NOT NULL
);
"""


def _atomic_write_json(path: Path, payload: dict[str, Any]) -> None:
  path.parent.mkdir(parents=True, exist_ok=True)
  data = json.dumps(payload, separators=(",", ":")).encode("utf-8")
  fd, tmp_name = tempfile.mkstemp(prefix=f".{path.name}.", dir=str(path.parent))
  try:
    with os.fdopen(fd, "wb") as f:
      f.write(data)
      f.flush()
      os.fsync(f.fileno())
    os.replace(tmp_name, path)
  except Exception:
    try:
      os.unlink(tmp_name)
    except OSError:
      pass
    raise


class GamificationDB:
  """Local-first SQLite WAL store + outbox + atomic UI snapshot writer."""

  def __init__(self, root: Path | None = None) -> None:
    self.root = Path(root) if root is not None else gamification_root()
    self.root.mkdir(parents=True, exist_ok=True)
    self._db_file = self.root / "gamification.db" if root is not None else db_path()
    self._snapshot_file = self.root / "ui_snapshot.json" if root is not None else ui_snapshot_path()
    self._backup_file = self.root / "gamification_backup.json" if root is not None else backup_path()
    self._seen_file = self.root / "seen_trip.txt" if root is not None else seen_trip_path()
    self._init_schema()

  def _connect(self) -> sqlite3.Connection:
    conn = sqlite3.connect(str(self._db_file), timeout=5.0)
    conn.row_factory = sqlite3.Row
    return conn

  def _init_schema(self) -> None:
    with self._connect() as conn:
      conn.executescript(SCHEMA_SQL)

  def _next_seq(self, conn: sqlite3.Connection) -> int:
    row = conn.execute("SELECT COALESCE(MAX(trip_seq), 0) AS m FROM trips").fetchone()
    return int(row["m"]) + 1

  def record_trip(self, trip: TripRecord) -> dict[str, Any]:
    """Persist trip idempotently, evaluate streak/PBs/unlocks, and write atomic UI snapshot."""
    with self._connect() as conn:
      # Idempotency guard by UUID trip_id
      existing = conn.execute("SELECT 1 FROM trips WHERE trip_id = ?", (trip.trip_id,)).fetchone()
      if existing is not None:
        return self.build_ui_snapshot(conn=conn)

      if trip.trip_seq <= 0:
        trip.trip_seq = self._next_seq(conn)

      # Read prior baselines BEFORE inserting/updating so PB deltas compare against true previous bests
      prior_model_row = conn.execute(
        "SELECT * FROM model_bests WHERE model_id = ?", (trip.model_id,)
      ).fetchone()
      prior_model_best = dict(prior_model_row) if prior_model_row else None

      prior_all_time = {
        r["metric"]: float(r["value"])
        for r in conn.execute("SELECT metric, value FROM all_time_bests").fetchall()
      }
      prev_longest_streak_row = conn.execute(
        "SELECT value FROM meta WHERE key = 'longest_streak'"
      ).fetchone()
      prev_longest_streak = int(prev_longest_streak_row["value"]) if prev_longest_streak_row else 0

      already_unlocked = {
        r["achievement_id"]
        for r in conn.execute("SELECT achievement_id FROM achievements").fetchall()
      }

      # 1. Insert immutable trip row (synced_at stays NULL until future backend sync)
      conn.execute(
        """
        INSERT INTO trips (
          trip_id, trip_seq, schema_version, local_date, time_bucket,
          duration_s, moving_s, total_m, assisted_m, mads_only_m, mads_only_s,
          dm_nags, max_smooth_run_m, model_id, model_name, synced_at
        ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
        """,
        (
          trip.trip_id, trip.trip_seq, trip.schema_version, trip.local_date, trip.time_bucket,
          trip.duration_s, trip.moving_s, trip.total_m, trip.assisted_m, trip.mads_only_m,
          trip.mads_only_s, trip.dm_nags, trip.max_smooth_run_m, trip.model_id, trip.model_name,
          trip.synced_at,
        ),
      )

      # 2. Update daily_stats
      day_row = conn.execute(
        "SELECT assisted_m, assisted_s, trips_count FROM daily_stats WHERE local_date = ?",
        (trip.local_date,),
      ).fetchone()
      new_day_m = (float(day_row["assisted_m"]) if day_row else 0.0) + trip.assisted_m
      new_day_s = (float(day_row["assisted_s"]) if day_row else 0.0) + (
        trip.moving_s if trip.assisted_m > 0 else 0.0
      )
      new_day_trips = (int(day_row["trips_count"]) if day_row else 0) + 1
      streak_counted = 1 if (new_day_m >= MIN_STREAK_ASSISTED_M or new_day_s >= MIN_STREAK_ASSISTED_S) else 0

      conn.execute(
        """
        INSERT INTO daily_stats (local_date, assisted_m, assisted_s, trips_count, streak_counted)
        VALUES (?, ?, ?, ?, ?)
        ON CONFLICT(local_date) DO UPDATE SET
          assisted_m = excluded.assisted_m,
          assisted_s = excluded.assisted_s,
          trips_count = excluded.trips_count,
          streak_counted = MAX(daily_stats.streak_counted, excluded.streak_counted)
        """,
        (trip.local_date, new_day_m, new_day_s, new_day_trips, streak_counted),
      )

      # 3. Compute streak
      active_dates = {
        r["local_date"]
        for r in conn.execute("SELECT local_date FROM daily_stats WHERE streak_counted = 1").fetchall()
      }
      streak = compute_streak(active_dates, trip.local_date, prev_longest=prev_longest_streak)
      conn.execute(
        "INSERT INTO meta (key, value) VALUES ('longest_streak', ?) ON CONFLICT(key) DO UPDATE SET value = excluded.value",
        (str(streak.longest_days),),
      )

      # 4. Evaluate Personal Bests against prior baselines, then update model_bests & all_time_bests
      new_pbs = evaluate_personal_bests(trip, prior_model_best, prior_all_time)

      prev_mb_long = float((prior_model_best or {}).get("longest_run_m", 0.0))
      prev_mb_eng = float((prior_model_best or {}).get("best_engagement_pct", 0.0))
      prev_mb_clean = float((prior_model_best or {}).get("best_clean_run_m", 0.0))
      prev_mb_total = float((prior_model_best or {}).get("total_assisted_m", 0.0))
      prev_mb_trips = int((prior_model_best or {}).get("trips_count", 0))

      new_mb_long = max(prev_mb_long, trip.max_smooth_run_m)
      new_mb_eng = max(prev_mb_eng, float(trip.engagement_pct) if trip.total_m >= 800.0 else 0.0)
      new_mb_clean = max(prev_mb_clean, trip.assisted_m if trip.dm_nags == 0 else 0.0)
      conn.execute(
        """
        INSERT INTO model_bests (
          model_id, model_name, longest_run_m, best_engagement_pct, best_clean_run_m, total_assisted_m, trips_count
        ) VALUES (?, ?, ?, ?, ?, ?, ?)
        ON CONFLICT(model_id) DO UPDATE SET
          model_name = excluded.model_name,
          longest_run_m = excluded.longest_run_m,
          best_engagement_pct = excluded.best_engagement_pct,
          best_clean_run_m = excluded.best_clean_run_m,
          total_assisted_m = excluded.total_assisted_m,
          trips_count = excluded.trips_count
        """,
        (
          trip.model_id, trip.model_name, new_mb_long, new_mb_eng, new_mb_clean,
          prev_mb_total + trip.assisted_m, prev_mb_trips + 1,
        ),
      )

      def _update_all_time(metric: str, candidate: float) -> None:
        prev_v = prior_all_time.get(metric, 0.0)
        if candidate > prev_v:
          conn.execute(
            """
            INSERT INTO all_time_bests (metric, value, prev_value, trip_id)
            VALUES (?, ?, ?, ?)
            ON CONFLICT(metric) DO UPDATE SET
              value = excluded.value,
              prev_value = excluded.prev_value,
              trip_id = excluded.trip_id
            """,
            (metric, candidate, prev_v, trip.trip_id),
          )

      _update_all_time("trip_assisted_m", trip.assisted_m)
      if trip.dm_nags == 0:
        _update_all_time("clean_run_m", trip.assisted_m)
      _update_all_time("longest_run_m", trip.max_smooth_run_m)

      # 5. Aggregate totals and evaluate achievements
      totals, model_totals, seen_buckets = self._query_aggregates(conn)
      new_unlocks, progress_map = evaluate_achievements(
        trip, already_unlocked, totals, streak, model_totals, seen_buckets
      )

      for u in new_unlocks:
        conn.execute(
          "INSERT OR IGNORE INTO achievements (achievement_id, unlocked_date, trip_id) VALUES (?, ?, ?)",
          (u.id, trip.local_date, trip.trip_id),
        )

      # Persist last_trip celebration metadata so UI shows exact PBs & unlocks for this trip
      last_trip_meta = {
        "trip": trip.to_dict(),
        "personal_bests": [pb.to_dict() for pb in new_pbs],
        "new_unlocks": [u.to_dict() for u in new_unlocks],
      }
      conn.execute(
        "INSERT INTO meta (key, value) VALUES ('last_trip_meta', ?) ON CONFLICT(key) DO UPDATE SET value = excluded.value",
        (json.dumps(last_trip_meta),),
      )

      snapshot = self.build_ui_snapshot(conn=conn, progress_override=progress_map, streak_override=streak.to_dict())

    _atomic_write_json(self._snapshot_file, snapshot)
    _atomic_write_json(self._backup_file, self.export_backup_dict())
    return snapshot

  def _query_aggregates(self, conn: sqlite3.Connection) -> tuple[dict[str, Any], dict[str, float], set[str]]:
    row = conn.execute(
      """
      SELECT
        COUNT(*) AS trips,
        COALESCE(SUM(total_m), 0.0) AS total_m,
        COALESCE(SUM(assisted_m), 0.0) AS assisted_m,
        COALESCE(SUM(duration_s), 0.0) AS duration_s,
        COALESCE(SUM(mads_only_m), 0.0) AS mads_only_m,
        COALESCE(SUM(mads_only_s), 0.0) AS mads_only_s,
        COALESCE(SUM(CASE WHEN dm_nags = 0 AND assisted_m >= 1609.344 THEN 1 ELSE 0 END), 0) AS clean_trips,
        COALESCE(SUM(CASE WHEN dm_nags = 0 THEN assisted_m ELSE 0.0 END), 0.0) AS clean_m,
        COALESCE(MAX(max_smooth_run_m), 0.0) AS max_smooth_run_m
      FROM trips
      """
    ).fetchone()
    totals = {
      "trips": int(row["trips"]),
      "total_m": round(float(row["total_m"]), 1),
      "assisted_m": round(float(row["assisted_m"]), 1),
      "duration_s": round(float(row["duration_s"]), 1),
      "mads_only_m": round(float(row["mads_only_m"]), 1),
      "mads_only_s": round(float(row["mads_only_s"]), 1),
      "clean_trips": int(row["clean_trips"]),
      "clean_m": round(float(row["clean_m"]), 1),
      "max_smooth_run_m": round(float(row["max_smooth_run_m"]), 1),
    }
    model_totals = {
      r["model_id"]: float(r["total_assisted_m"])
      for r in conn.execute("SELECT model_id, total_assisted_m FROM model_bests").fetchall()
    }
    seen_buckets = {
      r["time_bucket"]
      for r in conn.execute("SELECT DISTINCT time_bucket FROM trips WHERE assisted_m >= 1609.344").fetchall()
    }
    return totals, model_totals, seen_buckets

  def build_ui_snapshot(
    self,
    conn: sqlite3.Connection | None = None,
    progress_override: dict[str, dict[str, float]] | None = None,
    streak_override: dict[str, Any] | None = None,
  ) -> dict[str, Any]:
    close_after = conn is None
    if conn is None:
      conn = self._connect()
    try:
      totals, model_totals, seen_buckets = self._query_aggregates(conn)

      last_meta_row = conn.execute("SELECT value FROM meta WHERE key = 'last_trip_meta'").fetchone()
      last_trip_meta = json.loads(last_meta_row["value"]) if last_meta_row else None

      if streak_override is None:
        active_dates = {
          r["local_date"]
          for r in conn.execute("SELECT local_date FROM daily_stats WHERE streak_counted = 1").fetchall()
        }
        prev_longest_row = conn.execute("SELECT value FROM meta WHERE key = 'longest_streak'").fetchone()
        prev_longest = int(prev_longest_row["value"]) if prev_longest_row else 0
        ref_date = (
          last_trip_meta["trip"]["local_date"]
          if last_trip_meta
          else time.strftime("%Y-%m-%d")
        )
        streak_dict = compute_streak(active_dates, ref_date, prev_longest=prev_longest).to_dict()
      else:
        streak_dict = streak_override

      unlocked_rows = {
        r["achievement_id"]: r["unlocked_date"]
        for r in conn.execute("SELECT achievement_id, unlocked_date FROM achievements").fetchall()
      }

      catalog = load_catalog()
      achievements_list = []
      for idx, entry in enumerate(catalog):
        aid = entry["id"]
        prog = (progress_override or {}).get(aid)
        if prog is None:
          from openpilot.sunnypilot.gamification.models import StreakSummary
          from openpilot.sunnypilot.gamification.rules import evaluate_rule_progress
          s_obj = StreakSummary(**streak_dict)
          val, thresh, _ = evaluate_rule_progress(entry["rule"], None, totals, s_obj, model_totals, seen_buckets)
          prog = {"progress": round(val, 1), "target": round(thresh, 1)}
        achievements_list.append({
          "id": aid,
          "title": entry["title"],
          "lines": entry["lines"],
          "category": entry["category"],
          "tier": entry["tier"],
          "priority": entry["priority"],
          "color": entry["color"],
          "description": entry["description"],
          "frames": entry["frames"],
          "unlocked": aid in unlocked_rows,
          "unlocked_date": unlocked_rows.get(aid),
          "progress": prog["progress"],
          "target": prog["target"],
          "index": idx + 1,
          "total_catalog": len(catalog),
        })

      model_bests = [
        {
          "model_id": r["model_id"],
          "model_name": r["model_name"],
          "scope": short_model_scope(r["model_name"]),
          "longest_run_m": round(float(r["longest_run_m"]), 1),
          "best_engagement_pct": round(float(r["best_engagement_pct"]), 1),
          "best_clean_run_m": round(float(r["best_clean_run_m"]), 1),
          "total_assisted_m": round(float(r["total_assisted_m"]), 1),
          "trips_count": int(r["trips_count"]),
        }
        for r in conn.execute("SELECT * FROM model_bests ORDER BY longest_run_m DESC LIMIT 8").fetchall()
      ]

      recent_trips = [
        dict(r)
        for r in conn.execute("SELECT * FROM trips ORDER BY trip_seq DESC LIMIT 10").fetchall()
      ]

      all_time_bests = {
        r["metric"]: {
          "value": round(float(r["value"]), 1),
          "prev_value": round(float(r["prev_value"]), 1),
          "trip_id": r["trip_id"],
        }
        for r in conn.execute("SELECT metric, value, prev_value, trip_id FROM all_time_bests").fetchall()
      }

      unsynced_row = conn.execute("SELECT COUNT(*) AS c FROM trips WHERE synced_at IS NULL").fetchone()

      return {
        "schema_version": SCHEMA_VERSION,
        "updated_at_epoch": int(time.time()),
        "last_trip": last_trip_meta,
        "profile": {
          "streak": streak_dict,
          "lifetime": totals,
          "unlocked_count": len(unlocked_rows),
          "total_achievements": len(catalog),
          "unsynced_trips": int(unsynced_row["c"]),
        },
        "all_time_bests": all_time_bests,
        "model_bests": model_bests,
        "achievements": achievements_list,
        "recent_trips": recent_trips,
      }
    finally:
      if close_after:
        conn.close()

  def get_unsynced_trips(self, limit: int = 100) -> list[dict[str, Any]]:
    with self._connect() as conn:
      rows = conn.execute(
        "SELECT * FROM trips WHERE synced_at IS NULL ORDER BY trip_seq ASC LIMIT ?",
        (limit,),
      ).fetchall()
      return [dict(r) for r in rows]

  def mark_trips_synced(self, trip_ids: list[str], synced_epoch: int | None = None) -> int:
    if not trip_ids:
      return 0
    ts = int(synced_epoch or time.time())
    with self._connect() as conn:
      placeholders = ",".join("?" for _ in trip_ids)
      cur = conn.execute(
        f"UPDATE trips SET synced_at = ? WHERE trip_id IN ({placeholders})",
        [ts, *trip_ids],
      )
      return cur.rowcount

  def export_backup_dict(self) -> dict[str, Any]:
    with self._connect() as conn:
      trips = [dict(r) for r in conn.execute("SELECT * FROM trips ORDER BY trip_seq ASC").fetchall()]
      return {
        "schema_version": SCHEMA_VERSION,
        "exported_at_epoch": int(time.time()),
        "trips": trips,
      }

  def import_backup_dict(self, data: dict[str, Any]) -> int:
    """Replay trips from a backup JSON idempotently, rebuilding streaks, PBs, and achievements."""
    imported = 0
    for row in data.get("trips", []):
      trip = TripRecord(
        trip_id=row["trip_id"],
        trip_seq=int(row.get("trip_seq", 0)),
        schema_version=int(row.get("schema_version", SCHEMA_VERSION)),
        local_date=row["local_date"],
        time_bucket=row["time_bucket"],
        duration_s=float(row["duration_s"]),
        moving_s=float(row["moving_s"]),
        total_m=float(row["total_m"]),
        assisted_m=float(row["assisted_m"]),
        mads_only_m=float(row["mads_only_m"]),
        mads_only_s=float(row["mads_only_s"]),
        dm_nags=int(row["dm_nags"]),
        max_smooth_run_m=float(row["max_smooth_run_m"]),
        model_id=row["model_id"],
        model_name=row["model_name"],
        synced_at=row.get("synced_at"),
      )
      with self._connect() as conn:
        exists = conn.execute("SELECT 1 FROM trips WHERE trip_id = ?", (trip.trip_id,)).fetchone()
      if exists is None:
        self.record_trip(trip)
        imported += 1
    return imported

  def reset_all(self) -> None:
    with self._connect() as conn:
      for tbl in ("trips", "daily_stats", "model_bests", "all_time_bests", "achievements", "meta"):
        conn.execute(f"DELETE FROM {tbl}")
    for p in (self._snapshot_file, self._backup_file, self._seen_file):
      try:
        p.unlink(missing_ok=True)
      except OSError:
        pass
