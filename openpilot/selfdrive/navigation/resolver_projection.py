"""Project route-wide posted limits with the speed-limit resolver's lookahead settings."""
from __future__ import annotations

import numpy as np

from openpilot.common.constants import CV
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import LIMIT_ADAPT_ACC
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.unlimited import UNLIMITED_MAP_KPH, UNLIMITED_TARGET_MS


def project_resolver_values(distances: np.ndarray, map_values_ms: np.ndarray | None, policy: str,
                            assumed_v_ego_ms: float, lookahead_factor_down: float, offset_ms: float,
                            lookahead_factor_up: float = 0.0, offset_percent: float = 0.0) -> np.ndarray | None:
  """Return the route-wide resolver projection, preserving unknown and unrestricted gaps as uncapped."""
  if policy not in ("map_data_only", "car_state_priority", "map_data_priority", "combined"):
    return None
  if map_values_ms is None or not np.any(np.isfinite(map_values_ms)):
    return None

  raw = np.asarray(map_values_ms, dtype=np.float64).copy()
  # mapd encodes OSM maxspeed=none as 145 km/h. The live resolver turns that marker into
  # the 130 km/h recommended target; do the same before projecting route limits.
  unlimited = np.isfinite(raw) & np.isclose(raw * CV.MS_TO_KPH, UNLIMITED_MAP_KPH, atol=0.1)
  raw[unlimited] = UNLIMITED_TARGET_MS
  valid = np.isfinite(raw)
  # Unknown and explicitly unrestricted segments break the previous limit's hold.
  valid &= ~np.isposinf(raw)
  held = np.where(valid, raw, np.nan)
  offset = held * (offset_percent / 100.0) + offset_ms
  out = held + offset
  if len(raw) < 2:
    return out

  # A gap followed by a known limit is a new downward boundary too: project that upcoming cap backward into the
  # lookahead distance so it does not appear as an instantaneous drop when the tagged stretch begins.
  changes = np.flatnonzero(valid[1:] & (~valid[:-1] | (raw[1:] != raw[:-1]))) + 1
  last_gap = np.maximum.accumulate(np.where(valid, -1, np.arange(len(raw))))
  # Work once per speed-limit boundary instead of once per 2 m route sample.
  for i in changes:
    starts_after_gap = not valid[i - 1]
    if not starts_after_gap and raw[i] > raw[i - 1]:
      horizon = raw[i - 1] * CV.MS_TO_KPH * lookahead_factor_up
      target = raw[i] + offset[i]
    else:
      previous_limit = raw[i - 1] + offset[i - 1] if valid[i - 1] else assumed_v_ego_ms
      # This is a route projection, so use the preceding mapped limit as the approach speed
      # once the route has entered that section. Using the initial route speed at every later
      # boundary makes a low limit hundreds of metres early after already passing a lower cap.
      approach_speed = min(assumed_v_ego_ms, previous_limit) if valid[i - 1] else assumed_v_ego_ms
      adapt_distance = 0.0
      if raw[i] + offset[i] < approach_speed:
        adapt_time = (raw[i] + offset[i] - approach_speed) / LIMIT_ADAPT_ACC
        adapt_distance = approach_speed * adapt_time + 0.5 * LIMIT_ADAPT_ACC * adapt_time ** 2
      lookahead = (previous_limit if valid[i - 1] else assumed_v_ego_ms) * CV.MS_TO_KPH * lookahead_factor_down
      horizon = max(adapt_distance, lookahead)
      target = raw[i] + offset[i]

    if horizon <= 0.0:
      continue
    start = int(np.searchsorted(distances, distances[i] - horizon, side="left"))
    if valid[i - 1]:
      start = max(start, int(last_gap[i - 1] + 1))
    if not starts_after_gap and raw[i] > raw[i - 1]:
      out[start:i] = np.maximum(out[start:i], target)
    else:
      out[start:i] = np.where(np.isfinite(out[start:i]), np.minimum(out[start:i], target), target)
  return out
