#!/usr/bin/env python3
"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

import argparse
import json
import uuid
from datetime import date, timedelta

from openpilot.sunnypilot.gamification.db import GamificationDB
from openpilot.sunnypilot.gamification.models import METERS_PER_MILE, TripRecord
from openpilot.sunnypilot.gamification.paths import seen_trip_path


def seed_demo(db: GamificationDB) -> dict:
  """Seed a realistic multi-day demo history so Pit Board Reel & Trophy Wall trigger immediately."""
  db.reset_all()
  today = date.today()

  # Seed 4 prior days (with 1 grace gap) to establish streak + PB baselines
  prior_trips = [
    TripRecord(
      trip_id=str(uuid.uuid4()),
      local_date=(today - timedelta(days=4)).isoformat(),
      time_bucket="day",
      duration_s=1500.0,
      moving_s=1380.0,
      total_m=18.0 * METERS_PER_MILE,
      assisted_m=15.0 * METERS_PER_MILE,
      mads_only_m=3.0 * METERS_PER_MILE,
      mads_only_s=320.0,
      dm_nags=0,
      max_smooth_run_m=12.0 * METERS_PER_MILE,
      model_id="world-model-v3",
      model_name="World Model v3",
    ),
    TripRecord(
      trip_id=str(uuid.uuid4()),
      local_date=(today - timedelta(days=2)).isoformat(),
      time_bucket="evening",
      duration_s=2100.0,
      moving_s=1950.0,
      total_m=24.0 * METERS_PER_MILE,
      assisted_m=21.6 * METERS_PER_MILE,
      mads_only_m=4.0 * METERS_PER_MILE,
      mads_only_s=410.0,
      dm_nags=0,
      max_smooth_run_m=16.5 * METERS_PER_MILE,
      model_id="world-model-v3",
      model_name="World Model v3",
    ),
    TripRecord(
      trip_id=str(uuid.uuid4()),
      local_date=(today - timedelta(days=1)).isoformat(),
      time_bucket="day",
      duration_s=1620.0,
      moving_s=1500.0,
      total_m=16.0 * METERS_PER_MILE,
      assisted_m=14.0 * METERS_PER_MILE,
      mads_only_m=2.5 * METERS_PER_MILE,
      mads_only_s=260.0,
      dm_nags=1,
      max_smooth_run_m=11.0 * METERS_PER_MILE,
      model_id="world-model-v2",
      model_name="World Model v2",
    ),
  ]
  for t in prior_trips:
    db.record_trip(t)

  # Final drive TODAY: triggers 92% Trip Gauge, Streak + grace day, PB · LONGEST RUN, & NIGHT OWL unlock!
  latest = TripRecord(
    trip_id=str(uuid.uuid4()),
    local_date=today.isoformat(),
    time_bucket="night",
    duration_s=1980.0,
    moving_s=1850.0,
    total_m=28.0 * METERS_PER_MILE,
    assisted_m=25.8 * METERS_PER_MILE,
    mads_only_m=3.5 * METERS_PER_MILE,
    mads_only_s=340.0,
    dm_nags=0,
    max_smooth_run_m=22.4 * METERS_PER_MILE,
    model_id="world-model-v3",
    model_name="World Model v3",
  )
  snap = db.record_trip(latest)
  # Ensure seen_trip marker is clear so the UI immediately displays the Pit Board recap
  try:
    seen_trip_path().unlink(missing_ok=True)
  except OSError:
    pass
  return snap


def main() -> None:
  parser = argparse.ArgumentParser(description="sunnypilot Pit Board Gamification CLI")
  parser.add_argument("command", choices=["demo", "status", "reset", "backup"])
  args = parser.parse_args()

  db = GamificationDB()
  if args.command == "demo":
    snap = seed_demo(db)
    lt = snap["last_trip"]
    print(f"Seeded demo trip {lt['trip']['trip_id']}")
    print(f"  Streak: {snap['profile']['streak']['current_days']}d")
    print(f"  PBs: {[pb['header'] for pb in lt['personal_bests']]}")
    print(f"  New unlocks: {[u['title'] for u in lt['new_unlocks']]}")
  elif args.command == "status":
    snap = db.build_ui_snapshot()
    print(json.dumps(snap["profile"], indent=2))
  elif args.command == "reset":
    db.reset_all()
    print("Gamification database, snapshot, and backup cleared.")
  elif args.command == "backup":
    print(json.dumps(db.export_backup_dict(), indent=2))


if __name__ == "__main__":
  main()
