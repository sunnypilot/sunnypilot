"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

import os
import uuid
from datetime import datetime

from openpilot.sunnypilot.gamification.models import TripRecord, TripSample

MIN_DISENGAGE_SPEED_MS = 6.7  # ~15 mph: low-speed parking/stops never reset smooth run
MOVING_SPEED_MS = 0.5
DEFAULT_MIN_TRIP_M = 800.0  # ~0.5 mi
DEFAULT_MIN_MOVING_S = 120.0


def time_bucket_for_hour(hour: int) -> str:
  if 5 <= hour < 7:
    return "dawn"
  if 7 <= hour < 18:
    return "day"
  if 18 <= hour < 21:
    return "evening"
  return "night"


class TripClassifier:
  """Pure, car-agnostic stateful trip accumulator. Never reads GPS or car-specific signals."""

  def __init__(self) -> None:
    self.duration_s: float = 0.0
    self.moving_s: float = 0.0
    self.total_m: float = 0.0
    self.assisted_m: float = 0.0
    self.mads_only_m: float = 0.0
    self.mads_only_s: float = 0.0
    self.dm_nags: int = 0
    self.max_smooth_run_m: float = 0.0

    self._current_smooth_run_m: float = 0.0
    self._prev_assisted: bool = False
    self._prev_dm_alert_level: int = 0
    self._model_id: str = "default"
    self._model_name: str = "Default"
    self._model_assisted_m: dict[str, tuple[float, str]] = {}

  def update(self, sample: TripSample) -> None:
    dt = max(0.0, min(sample.dt, 1.0))
    if dt <= 0.0:
      return

    v_ego = max(0.0, sample.v_ego)
    dx = v_ego * dt

    self.duration_s += dt
    if v_ego >= MOVING_SPEED_MS:
      self.moving_s += dt
    self.total_m += dx

    assisted = bool(sample.ss_enabled or sample.mads_active)
    mads_only = bool(sample.mads_active and not sample.ss_enabled)

    if sample.model_id:
      self._model_id = sample.model_id
      self._model_name = sample.model_name or sample.model_id

    if assisted:
      self.assisted_m += dx
      self._current_smooth_run_m += dx
      if self._current_smooth_run_m > self.max_smooth_run_m:
        self.max_smooth_run_m = self._current_smooth_run_m

      prev_m, _ = self._model_assisted_m.get(self._model_id, (0.0, self._model_name))
      self._model_assisted_m[self._model_id] = (prev_m + dx, self._model_name)

      if mads_only:
        self.mads_only_m += dx
        self.mads_only_s += dt

      # Count DM nags on rising edge (0 -> >=1) while assisted
      if sample.dm_alert_level > 0 and self._prev_dm_alert_level == 0:
        self.dm_nags += 1
    else:
      # Reset smooth run only on a non-routine drop from assisted -> unassisted
      # (high enough speed and no active turn signal)
      if self._prev_assisted:
        blinker = bool(sample.left_blinker or sample.right_blinker)
        if v_ego >= MIN_DISENGAGE_SPEED_MS and not blinker:
          self._current_smooth_run_m = 0.0

    self._prev_assisted = assisted
    self._prev_dm_alert_level = int(sample.dm_alert_level)

  def _dominant_model(self) -> tuple[str, str]:
    if not self._model_assisted_m:
      return self._model_id, self._model_name
    model_id, (_, model_name) = max(self._model_assisted_m.items(), key=lambda kv: kv[1][0])
    return model_id, model_name

  def finalize(
    self,
    local_dt: datetime | None = None,
    min_trip_m: float | None = None,
    min_moving_s: float = DEFAULT_MIN_MOVING_S,
  ) -> TripRecord | None:
    if min_trip_m is None:
      env_min = os.environ.get("GAMIFICATION_MIN_TRIP_M")
      min_trip_m = float(env_min) if env_min is not None else DEFAULT_MIN_TRIP_M

    if self.total_m < min_trip_m and self.moving_s < min_moving_s:
      return None

    now = local_dt or datetime.now().astimezone()
    model_id, model_name = self._dominant_model()
    return TripRecord(
      trip_id=str(uuid.uuid4()),
      local_date=now.strftime("%Y-%m-%d"),
      time_bucket=time_bucket_for_hour(now.hour),
      duration_s=round(self.duration_s, 1),
      moving_s=round(self.moving_s, 1),
      total_m=round(self.total_m, 1),
      assisted_m=round(self.assisted_m, 1),
      mads_only_m=round(self.mads_only_m, 1),
      mads_only_s=round(self.mads_only_s, 1),
      dm_nags=int(self.dm_nags),
      max_smooth_run_m=round(self.max_smooth_run_m, 1),
      model_id=model_id,
      model_name=model_name,
    )
