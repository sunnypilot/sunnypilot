"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

import json
from datetime import date, timedelta
from pathlib import Path
from typing import Any

from openpilot.sunnypilot.gamification.models import (
  METERS_PER_MILE,
  PersonalBest,
  StreakSummary,
  TripRecord,
  UnlockItem,
)

CATALOG_PATH = Path(__file__).with_name("catalog.v1.json")
GRACE_DAYS_PER_WEEK = 2
MIN_PB_RUN_M = 5.0 * METERS_PER_MILE  # 5 mi minimum for Longest Run / Clean Run / Engagement PB
MIN_PB_TRIP_M = 10.0 * METERS_PER_MILE  # 10 mi minimum for Single Trip Miles PB

_CATALOG_CACHE: list[dict[str, Any]] | None = None


def load_catalog() -> list[dict[str, Any]]:
  global _CATALOG_CACHE
  if _CATALOG_CACHE is None:
    raw = json.loads(CATALOG_PATH.read_text(encoding="utf-8"))
    _CATALOG_CACHE = raw["achievements"]
  return _CATALOG_CACHE


def short_model_scope(model_name: str) -> str:
  name = (model_name or "DEFAULT").strip()
  if len(name) <= 10:
    return name.upper()
  parts = name.split()
  if len(parts) >= 2:
    # Keep initials for leading words + last token (e.g. "World Model v3" -> "WM V3")
    abbrev = "".join(p[0] for p in parts[:-1] if p) + " " + parts[-1]
    if len(abbrev) <= 10:
      return abbrev.upper()
  return name[:10].upper()


def compute_streak(
  active_date_strs: set[str],
  ref_date_str: str,
  prev_longest: int = 0,
) -> StreakSummary:
  """Compute safety-first daily assisted streak with 2 rolling grace days per 7-day window."""
  ref_date = date.fromisoformat(ref_date_str)
  active_dates = {date.fromisoformat(d) for d in active_date_strs}

  if not active_dates:
    return StreakSummary(
      current_days=0,
      longest_days=prev_longest,
      grace_days_left=GRACE_DAYS_PER_WEEK,
      grace_used_this_week=0,
      is_new_best=False,
      last_active_date=None,
      blocks=["open"] * 7,
    )

  # Walk backward from ref_date while <= 2 inactive days in any rolling 7-day window
  current_days = 0
  streak_start: date | None = None
  recent_window: list[bool] = []  # True = active, False = inactive
  pending_grace = 0

  d = ref_date
  earliest = min(active_dates)
  while d >= earliest:
    is_active = d in active_dates
    recent_window.append(is_active)
    if len(recent_window) > 7:
      recent_window.pop(0)

    inactive_in_window = recent_window.count(False)
    if is_active:
      current_days += 1
      streak_start = d
      pending_grace = 0
    else:
      pending_grace += 1
      # If today itself is not active yet, allow up to GRACE_DAYS_PER_WEEK gap from last active
      if inactive_in_window > GRACE_DAYS_PER_WEEK or pending_grace > GRACE_DAYS_PER_WEEK:
        break

    d -= timedelta(days=1)

  # Compute Mon..Sun blocks for the week containing ref_date
  week_monday = ref_date - timedelta(days=ref_date.weekday())
  blocks: list[str] = []
  grace_used_this_week = 0
  for offset in range(7):
    day = week_monday + timedelta(days=offset)
    if day == ref_date and day in active_dates:
      blocks.append("today")
    elif day in active_dates:
      blocks.append("done")
    elif day < ref_date and streak_start is not None and day >= streak_start:
      blocks.append("grace")
      grace_used_this_week += 1
    else:
      blocks.append("open")

  grace_left = max(0, GRACE_DAYS_PER_WEEK - grace_used_this_week)
  is_new_best = current_days > prev_longest and current_days >= 2
  longest_days = max(prev_longest, current_days)
  last_active = max(active_dates).isoformat()

  return StreakSummary(
    current_days=current_days,
    longest_days=longest_days,
    grace_days_left=grace_left,
    grace_used_this_week=grace_used_this_week,
    is_new_best=is_new_best,
    last_active_date=last_active,
    blocks=blocks,
  )


def evaluate_personal_bests(
  trip: TripRecord,
  prior_model_best: dict[str, Any] | None,
  prior_all_time: dict[str, float],
) -> list[PersonalBest]:
  """Detect explicit, unambiguous Personal Bests with real +delta over previous record."""
  pbs: list[PersonalBest] = []
  scope_model = short_model_scope(trip.model_name)

  # 1. PB · LONGEST RUN (model-scoped smooth uninterrupted stretch)
  prev_longest_run = float((prior_model_best or {}).get("longest_run_m", 0.0))
  if (
    prev_longest_run > 0.0
    and trip.max_smooth_run_m >= MIN_PB_RUN_M
    and trip.max_smooth_run_m > prev_longest_run + 160.0
  ):
    pbs.append(PersonalBest(
      kind="longest",
      header="PB . LONGEST RUN",
      scope=scope_model,
      unit_type="distance",
      value=round(trip.max_smooth_run_m, 1),
      prev_value=round(prev_longest_run, 1),
      delta=round(trip.max_smooth_run_m - prev_longest_run, 1),
    ))

  # 2. PB · CLEAN RUN (0 NAGS assisted distance)
  prev_clean_run = float(prior_all_time.get("clean_run_m", 0.0))
  if (
    trip.dm_nags == 0
    and prev_clean_run > 0.0
    and trip.assisted_m >= MIN_PB_RUN_M
    and trip.assisted_m > prev_clean_run + 160.0
  ):
    pbs.append(PersonalBest(
      kind="clean",
      header="PB . CLEAN RUN",
      scope="0 NAGS",
      unit_type="distance",
      value=round(trip.assisted_m, 1),
      prev_value=round(prev_clean_run, 1),
      delta=round(trip.assisted_m - prev_clean_run, 1),
    ))

  # 3. PB · ENGAGEMENT % (model-scoped engagement on qualifying drives)
  prev_engage = float((prior_model_best or {}).get("best_engagement_pct", 0.0))
  if (
    prev_engage > 0.0
    and trip.total_m >= MIN_PB_RUN_M
    and trip.engagement_pct > prev_engage
  ):
    pbs.append(PersonalBest(
      kind="engage",
      header="PB . ENGAGEMENT",
      scope=scope_model,
      unit_type="percent",
      value=float(trip.engagement_pct),
      prev_value=round(prev_engage, 1),
      delta=round(float(trip.engagement_pct) - prev_engage, 1),
    ))

  # 4. PB · TRIP MILES (all-time single trip assisted distance)
  prev_trip_m = float(prior_all_time.get("trip_assisted_m", 0.0))
  if (
    prev_trip_m > 0.0
    and trip.assisted_m >= MIN_PB_TRIP_M
    and trip.assisted_m > prev_trip_m + 160.0
  ):
    pbs.append(PersonalBest(
      kind="trip",
      header="PB . TRIP MILES",
      scope="ALL-TIME",
      unit_type="distance",
      value=round(trip.assisted_m, 1),
      prev_value=round(prev_trip_m, 1),
      delta=round(trip.assisted_m - prev_trip_m, 1),
    ))

  return pbs


def evaluate_rule_progress(
  rule: dict[str, Any],
  trip: TripRecord | None,
  totals: dict[str, Any],
  streak: StreakSummary,
  model_totals: dict[str, float],
  seen_buckets: set[str],
) -> tuple[float, float, bool]:
  """Return (progress_value, threshold, is_met) for one declarative achievement rule."""
  rtype = rule["type"]
  threshold = float(rule["threshold"])

  if rtype == "trip_assisted_m":
    val = trip.assisted_m if trip else 0.0
    return val, threshold, val >= threshold

  if rtype == "trip_clean_m":
    val = (trip.assisted_m if (trip and trip.dm_nags == 0) else 0.0)
    return val, threshold, val >= threshold

  if rtype == "trip_mads_m":
    val = trip.mads_only_m if trip else 0.0
    return val, threshold, val >= threshold

  if rtype == "trip_time_bucket_m":
    bucket = rule["bucket"]
    val = (trip.assisted_m if (trip and trip.time_bucket == bucket) else 0.0)
    return val, threshold, val >= threshold

  if rtype == "total_assisted_m":
    val = float(totals.get("assisted_m", 0.0))
    return val, threshold, val >= threshold

  if rtype == "total_clean_trips":
    val = float(totals.get("clean_trips", 0))
    return val, threshold, val >= threshold

  if rtype == "total_clean_m":
    val = float(totals.get("clean_m", 0.0))
    return val, threshold, val >= threshold

  if rtype == "total_mads_s":
    val = float(totals.get("mads_only_s", 0.0))
    return val, threshold, val >= threshold

  if rtype == "streak_days":
    val = float(max(streak.current_days, streak.longest_days))
    return val, threshold, val >= threshold

  if rtype == "distinct_models":
    min_model_m = float(rule.get("min_model_m", 0.0))
    val = float(sum(1 for m in model_totals.values() if m >= min_model_m))
    return val, threshold, val >= threshold

  if rtype == "max_smooth_run_m":
    val = float(totals.get("max_smooth_run_m", 0.0))
    return val, threshold, val >= threshold

  if rtype == "all_time_buckets":
    val = float(len(seen_buckets & {"dawn", "day", "evening", "night"}))
    return val, threshold, val >= threshold

  return 0.0, threshold, False


def evaluate_achievements(
  trip: TripRecord,
  already_unlocked: set[str],
  totals: dict[str, Any],
  streak: StreakSummary,
  model_totals: dict[str, float],
  seen_buckets: set[str],
) -> tuple[list[UnlockItem], dict[str, dict[str, float]]]:
  """Evaluate catalog rules, returning (newly_unlocked_sorted_by_priority, progress_map)."""
  catalog = load_catalog()
  total_catalog = len(catalog)
  new_unlocks: list[UnlockItem] = []
  progress_map: dict[str, dict[str, float]] = {}

  unlocked_count = len(already_unlocked)
  for entry in catalog:
    aid = entry["id"]
    val, thresh, met = evaluate_rule_progress(
      entry["rule"], trip, totals, streak, model_totals, seen_buckets
    )
    progress_map[aid] = {"progress": round(val, 1), "target": round(thresh, 1)}

    if aid not in already_unlocked and met:
      unlocked_count += 1
      new_unlocks.append(UnlockItem(
        id=aid,
        title=entry["title"],
        lines=list(entry["lines"]),
        category=entry["category"],
        tier=int(entry["tier"]),
        priority=int(entry["priority"]),
        color=entry["color"],
        frames=entry["frames"],
        description=entry["description"],
        unlocked_index=unlocked_count,
        total_catalog=total_catalog,
      ))

  # Sort newly unlocked by priority descending (so Tier 0 Drive #1 highlights best badge + "+N MORE")
  new_unlocks.sort(key=lambda u: (-u.priority, u.tier, u.id))
  # Re-assign sequential display index matching final unlocked count
  base_idx = len(already_unlocked)
  for i, item in enumerate(new_unlocks):
    item.unlocked_index = base_idx + i + 1

  return new_unlocks, progress_map
