"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

from dataclasses import asdict, dataclass, field
from typing import Any

SCHEMA_VERSION = 1
METERS_PER_MILE = 1609.344
METERS_PER_KM = 1000.0


@dataclass(slots=True)
class TripSample:
  """Car-agnostic 5Hz telemetry sample. Zero GPS/location fields."""
  dt: float
  v_ego: float
  ss_enabled: bool
  mads_active: bool
  left_blinker: bool = False
  right_blinker: bool = False
  dm_alert_level: int = 0
  model_id: str = "default"
  model_name: str = "Default"


@dataclass(slots=True)
class TripRecord:
  """Immutable zero-PII scalar trip ledger row (preserved for future backend sync)."""
  trip_id: str
  local_date: str
  time_bucket: str
  duration_s: float
  moving_s: float
  total_m: float
  assisted_m: float
  mads_only_m: float
  mads_only_s: float
  dm_nags: int
  max_smooth_run_m: float
  model_id: str
  model_name: str
  schema_version: int = SCHEMA_VERSION
  trip_seq: int = 0
  synced_at: int | None = None

  @property
  def engagement_pct(self) -> int:
    if self.total_m <= 1e-3:
      return 0
    return max(0, min(100, int(round(100.0 * self.assisted_m / self.total_m))))

  def to_dict(self) -> dict[str, Any]:
    d = asdict(self)
    d["engagement_pct"] = self.engagement_pct
    return d


@dataclass(slots=True)
class PersonalBest:
  kind: str  # longest | clean | engage | trip
  header: str  # e.g. "PB . LONGEST RUN"
  scope: str  # e.g. "WM v3", "0 NAGS", "ALL-TIME"
  unit_type: str  # "distance" | "percent"
  value: float  # meters for distance, 0..100 for percent
  prev_value: float
  delta: float

  def to_dict(self) -> dict[str, Any]:
    return asdict(self)


@dataclass(slots=True)
class UnlockItem:
  id: str
  title: str
  lines: list[str]
  category: str
  tier: int
  priority: int
  color: str
  frames: list[list[str]]
  description: str
  unlocked_index: int = 0
  total_catalog: int = 0

  def to_dict(self) -> dict[str, Any]:
    return asdict(self)


@dataclass(slots=True)
class StreakSummary:
  current_days: int
  longest_days: int
  grace_days_left: int
  grace_used_this_week: int
  is_new_best: bool
  last_active_date: str | None
  blocks: list[str] = field(default_factory=list)  # 7 entries: done | today | grace | open

  def to_dict(self) -> dict[str, Any]:
    return asdict(self)
