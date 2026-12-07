"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

import os
import tempfile
import unittest
from datetime import datetime
from pathlib import Path

from openpilot.sunnypilot.gamification.classifier import TripClassifier
from openpilot.sunnypilot.gamification.cli import seed_demo
from openpilot.sunnypilot.gamification.db import GamificationDB
from openpilot.sunnypilot.gamification.models import METERS_PER_MILE, TripRecord, TripSample
from openpilot.sunnypilot.gamification.rules import compute_streak, load_catalog
from openpilot.sunnypilot.gamification.snapshot_store import SnapshotStore


class TestCatalogIntegrity(unittest.TestCase):
  def test_catalog_pure_7bit_ascii_and_bounds(self):
    catalog = load_catalog()
    self.assertGreaterEqual(len(catalog), 24)
    seen_ids = set()
    for item in catalog:
      aid = item["id"]
      self.assertNotIn(aid, seen_ids, f"Duplicate achievement id: {aid}")
      seen_ids.add(aid)
      self.assertEqual(len(item["lines"]), 2, f"{aid}: lines must be 2 entries")
      frames = item["frames"]
      self.assertEqual(len(frames), 2, f"{aid}: expected 2 ASCII animation frames")
      for fi, frame in enumerate(frames):
        self.assertEqual(len(frame), 4, f"{aid} frame {fi}: expected 4 lines")
        for li, line in enumerate(frame):
          self.assertLessEqual(len(line), 10, f"{aid} frame {fi} line {li} too wide: {line!r}")
          for ch in line:
            self.assertTrue(
              32 <= ord(ch) <= 126,
              f"{aid} frame {fi} line {li} has non-7-bit-ASCII char {ch!r} (ord={ord(ch)})",
            )


class TestTripClassifier(unittest.TestCase):
  def test_distance_engagement_mads_and_dm_nags(self):
    c = TripClassifier()
    # 100s at 20 m/s = 2000m full engaged, 0 nags
    for _ in range(500):
      c.update(TripSample(dt=0.2, v_ego=20.0, ss_enabled=True, mads_active=True, model_id="wm3", model_name="World Model v3"))
    # 50s at 10 m/s = 500m MADS-only, with 1 sustained DM alert (should count as 1 nag, not 10)
    for i in range(250):
      dm_lvl = 1 if 10 <= i < 25 else 0
      c.update(TripSample(dt=0.2, v_ego=10.0, ss_enabled=False, mads_active=True, dm_alert_level=dm_lvl, model_id="wm3", model_name="World Model v3"))
    # 25s at 20 m/s = 500m manual (with blinker on at first drop -> smooth run should NOT reset!)
    for i in range(125):
      c.update(TripSample(dt=0.2, v_ego=20.0, ss_enabled=False, mads_active=False, left_blinker=(i < 5), model_id="wm3", model_name="World Model v3"))

    trip = c.finalize(local_dt=datetime(2026, 12, 7, 22, 15))
    self.assertIsNotNone(trip)
    assert trip is not None
    self.assertAlmostEqual(trip.total_m, 3000.0, delta=5.0)
    self.assertAlmostEqual(trip.assisted_m, 2500.0, delta=5.0)
    self.assertAlmostEqual(trip.mads_only_m, 500.0, delta=5.0)
    self.assertAlmostEqual(trip.mads_only_s, 50.0, delta=0.5)
    self.assertEqual(trip.dm_nags, 1)
    self.assertEqual(trip.time_bucket, "night")
    self.assertEqual(trip.local_date, "2026-12-07")
    self.assertEqual(trip.engagement_pct, 83)
    # Zero PII check: no lat/lon/gps/vin keys
    d = trip.to_dict()
    for forbidden in ("lat", "lon", "latitude", "longitude", "gps", "vin", "route"):
      self.assertNotIn(forbidden, d)

  def test_smooth_run_resets_only_on_high_speed_non_blinker_drop(self):
    c = TripClassifier()
    # 2000m assisted
    for _ in range(500):
      c.update(TripSample(dt=0.2, v_ego=20.0, ss_enabled=True, mads_active=True))
    # High-speed disengage without blinker -> resets smooth run
    for _ in range(10):
      c.update(TripSample(dt=0.2, v_ego=20.0, ss_enabled=False, mads_active=False))
    # 1000m assisted after reset
    for _ in range(250):
      c.update(TripSample(dt=0.2, v_ego=20.0, ss_enabled=True, mads_active=True))

    trip = c.finalize(local_dt=datetime(2026, 12, 7, 14, 0))
    assert trip is not None
    self.assertAlmostEqual(trip.assisted_m, 3000.0, delta=5.0)
    self.assertAlmostEqual(trip.max_smooth_run_m, 2000.0, delta=5.0)

  def test_short_driveway_shuffle_ignored(self):
    c = TripClassifier()
    for _ in range(50):
      c.update(TripSample(dt=0.2, v_ego=2.0, ss_enabled=False, mads_active=False))
    self.assertIsNone(c.finalize(min_trip_m=800.0, min_moving_s=120.0))


class TestStreakGraceMath(unittest.TestCase):
  def test_grace_days_preserve_streak_up_to_two_per_week(self):
    # Mon, Tue active; Wed skipped (grace 1); Thu active; Fri skipped (grace 2); Sat active
    active = {"2026-12-07", "2026-12-08", "2026-12-10", "2026-12-12"}
    s = compute_streak(active, "2026-12-12", prev_longest=3)
    self.assertEqual(s.current_days, 4)
    self.assertEqual(s.grace_used_this_week, 2)
    self.assertEqual(s.grace_days_left, 0)
    self.assertTrue(s.is_new_best)
    self.assertEqual(s.blocks, ["done", "done", "grace", "done", "grace", "today", "open"])

  def test_three_missed_days_breaks_streak(self):
    # Mon active, Tue/Wed/Thu missed (3 inactive), Fri active -> streak resets to 1
    active = {"2026-12-07", "2026-12-11"}
    s = compute_streak(active, "2026-12-11", prev_longest=5)
    self.assertEqual(s.current_days, 1)
    self.assertEqual(s.longest_days, 5)
    self.assertFalse(s.is_new_best)


class TestDBPacingPBAndOutbox(unittest.TestCase):
  def setUp(self):
    self._tmp = tempfile.TemporaryDirectory()
    self.root = Path(self._tmp.name)
    self.db = GamificationDB(root=self.root)

  def tearDown(self):
    self._tmp.cleanup()

  def test_drive_one_shower_pacing_and_drive_two_explicit_pb(self):
    # Drive #1: 12 mi assisted, MADS used, 0 nags -> should shower Tier 0 unlocks & NO fake PB spam
    t1 = TripRecord(
      trip_id="trip-1",
      local_date="2026-12-06",
      time_bucket="day",
      duration_s=1200.0,
      moving_s=1150.0,
      total_m=14.0 * METERS_PER_MILE,
      assisted_m=12.0 * METERS_PER_MILE,
      mads_only_m=2.0 * METERS_PER_MILE,
      mads_only_s=200.0,
      dm_nags=0,
      max_smooth_run_m=10.0 * METERS_PER_MILE,
      model_id="wm3",
      model_name="World Model v3",
    )
    snap1 = self.db.record_trip(t1)
    unlock_ids_1 = [u["id"] for u in snap1["last_trip"]["new_unlocks"]]
    self.assertIn("first_ride", unlock_ids_1)
    self.assertIn("clean_start", unlock_ids_1)
    self.assertIn("mads_hello", unlock_ids_1)
    self.assertIn("ten_miles", unlock_ids_1)
    self.assertEqual(unlock_ids_1[0], "first_ride")  # highest priority first
    self.assertEqual(snap1["last_trip"]["personal_bests"], [])

    # Drive #2 next night: 22 mi assisted, 18 mi smooth run, 0 nags -> explicit PB + NIGHT OWL!
    t2 = TripRecord(
      trip_id="trip-2",
      local_date="2026-12-07",
      time_bucket="night",
      duration_s=1800.0,
      moving_s=1720.0,
      total_m=23.0 * METERS_PER_MILE,
      assisted_m=22.0 * METERS_PER_MILE,
      mads_only_m=1.0 * METERS_PER_MILE,
      mads_only_s=100.0,
      dm_nags=0,
      max_smooth_run_m=18.0 * METERS_PER_MILE,
      model_id="wm3",
      model_name="World Model v3",
    )
    snap2 = self.db.record_trip(t2)
    pb_kinds = [pb["kind"] for pb in snap2["last_trip"]["personal_bests"]]
    self.assertIn("longest", pb_kinds)
    self.assertIn("clean", pb_kinds)
    self.assertIn("engage", pb_kinds)
    self.assertIn("trip", pb_kinds)

    longest_pb = next(pb for pb in snap2["last_trip"]["personal_bests"] if pb["kind"] == "longest")
    self.assertEqual(longest_pb["header"], "PB . LONGEST RUN")
    self.assertEqual(longest_pb["scope"], "WM V3")
    self.assertAlmostEqual(longest_pb["delta"], 8.0 * METERS_PER_MILE, delta=5.0)

    unlock_ids_2 = [u["id"] for u in snap2["last_trip"]["new_unlocks"]]
    self.assertIn("night_owl", unlock_ids_2)
    self.assertIn("trip_20", unlock_ids_2)
    self.assertEqual(snap2["profile"]["streak"]["current_days"], 2)

    # Idempotency + Outbox sync test
    self.db.record_trip(t2)  # duplicate trip_id must be no-op
    unsynced = self.db.get_unsynced_trips()
    self.assertEqual(len(unsynced), 2)
    marked = self.db.mark_trips_synced(["trip-1"])
    self.assertEqual(marked, 1)
    self.assertEqual(len(self.db.get_unsynced_trips()), 1)

    # SnapshotStore unseen detection & all_time_bests exposure
    self.assertIn("all_time_bests", snap2)
    self.assertAlmostEqual(snap2["all_time_bests"]["longest_run_m"]["value"], 18.0 * METERS_PER_MILE, delta=5.0)
    self.assertAlmostEqual(snap2["all_time_bests"]["clean_run_m"]["value"], 22.0 * METERS_PER_MILE, delta=5.0)
    self.assertAlmostEqual(snap2["all_time_bests"]["trip_assisted_m"]["value"], 22.0 * METERS_PER_MILE, delta=5.0)

    store = SnapshotStore(snapshot_file=self.root / "ui_snapshot.json", seen_file=self.root / "seen_trip.txt")
    self.assertTrue(store.has_unseen_trip())
    store.mark_trip_seen()
    self.assertFalse(store.has_unseen_trip())

    # Backup export -> reset -> import round-trip
    backup = self.db.export_backup_dict()
    self.assertEqual(len(backup["trips"]), 2)
    self.db.reset_all()
    self.assertEqual(self.db.build_ui_snapshot()["profile"]["lifetime"]["trips"], 0)
    reimported = self.db.import_backup_dict(backup)
    self.assertEqual(reimported, 2)
    restored = self.db.build_ui_snapshot()
    self.assertEqual(restored["profile"]["lifetime"]["trips"], 2)
    self.assertGreaterEqual(restored["profile"]["unlocked_count"], 6)

  def test_cli_demo_and_reset(self):
    old_env = os.environ.get("GAMIFICATION_ROOT")
    os.environ["GAMIFICATION_ROOT"] = str(self.root)
    try:
      snap = seed_demo(self.db)
      self.assertGreaterEqual(snap["profile"]["streak"]["current_days"], 4)
      self.assertTrue(len(snap["last_trip"]["personal_bests"]) >= 1)
      self.assertTrue(len(snap["last_trip"]["new_unlocks"]) >= 1)
      self.db.reset_all()
      self.assertFalse((self.root / "ui_snapshot.json").exists())
    finally:
      if old_env is None:
        os.environ.pop("GAMIFICATION_ROOT", None)
      else:
        os.environ["GAMIFICATION_ROOT"] = old_env

  def test_empty_snapshot_fallback_before_first_drive(self):
    store = SnapshotStore(
      snapshot_file=self.root / "does_not_exist.json",
      seen_file=self.root / "missing_seen.txt",
    )
    self.assertIsNone(store.get_snapshot(force=True))
    empty = store.get_or_empty_snapshot(force=True)
    self.assertEqual(empty["profile"]["streak"]["current_days"], 0)
    self.assertEqual(empty["profile"]["lifetime"]["trips"], 0)
    self.assertEqual(empty["profile"]["unlocked_count"], 0)
    self.assertEqual(len(empty["achievements"]), len(load_catalog()))
    self.assertTrue(all(not a["unlocked"] for a in empty["achievements"]))
    self.assertEqual(empty["all_time_bests"], {})


if __name__ == "__main__":
  unittest.main()
