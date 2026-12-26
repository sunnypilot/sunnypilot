"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import time

import openpilot.cereal.messaging as messaging
from openpilot.cereal import custom
from openpilot.common.constants import CV
from openpilot.common.gps import get_gps_location_service
from openpilot.common.params import Params, UnknownKeyName
from openpilot.common.realtime import DT_MDL
from openpilot.sunnypilot import PARAMS_UPDATE_PERIOD, get_sanitize_int_param
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import (
  LIMIT_MAX_MAP_DATA_AGE, LIMIT_ADAPT_ACC, LOOKAHEAD_FACTOR_SCALE, LOOKAHEAD_FACTOR_MAX, SPEED_LIMIT_EQUAL_TOLERANCE,
)
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Policy, OffsetType
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.unlimited import is_unlimited_car_limit, UNLIMITED_TARGET_MS

SpeedLimitSource = custom.LongitudinalPlanSP.SpeedLimit.Source

ALL_SOURCES = tuple(SpeedLimitSource.schema.enumerants.values())
SPEED_LIMIT_TARGET_JITTER_HOLD_PERIOD = 1.0
SPEED_LIMIT_LOWER_APPROACH_HANDOFF_HOLD_S = 3.0
SPEED_LIMIT_LOWER_APPROACH_DISTANCE_JUMP_M = 30.


class SpeedLimitResolver:
  limit_solutions: dict[custom.LongitudinalPlanSP.SpeedLimit.Source, float]
  distance_solutions: dict[custom.LongitudinalPlanSP.SpeedLimit.Source, float]
  v_ego: float
  speed_limit: float
  speed_limit_last: float
  speed_limit_final: float
  speed_limit_final_last: float
  distance: float
  source: custom.LongitudinalPlanSP.SpeedLimit.Source
  speed_limit_offset: float

  def __init__(self):
    self.params = Params()
    self.frame = -1

    self._gps_location_service = get_gps_location_service(self.params)
    self.limit_solutions = {}  # Store for speed limit solutions from different sources
    self.distance_solutions = {}  # Store for distance to current speed limit start for different sources

    self.policy = self.params.get("SpeedLimitPolicy", return_default=True)
    self.policy = get_sanitize_int_param(
      "SpeedLimitPolicy",
      Policy.min().value,
      Policy.max().value,
      self.params
    )
    self._policy_to_sources_map = {
      Policy.car_state_only: [SpeedLimitSource.car],
      Policy.map_data_only: [SpeedLimitSource.map],
      Policy.car_state_priority: [SpeedLimitSource.car, SpeedLimitSource.map],
      Policy.map_data_priority: [SpeedLimitSource.map, SpeedLimitSource.car],
      Policy.combined: [SpeedLimitSource.car, SpeedLimitSource.map],
    }
    self.source = SpeedLimitSource.none
    for source in ALL_SOURCES:
      self._reset_limit_sources(source)

    self.is_metric = self.params.get_bool("IsMetric")
    self.offset_type = get_sanitize_int_param(
      "SpeedLimitOffsetType",
      OffsetType.min().value,
      OffsetType.max().value,
      self.params
    )
    self.offset_value = self.params.get("SpeedLimitValueOffset", return_default=True)

    self.speed_limit = 0.
    self.speed_limit_last = 0.
    self.speed_limit_final = 0.
    self.speed_limit_final_last = 0.
    self.speed_limit_offset = 0.
    self.speed_limit_target_hold_started_at = None
    self.speed_limit_unlimited = False
    self.speed_limit_last_unlimited = False
    self.car_limit_unlimited = False
    self.map_limit_unlimited = False
    self.map_ahead_unlimited = False
    self._map_current_unlimited = False
    self._map_current_speed_limit = 0.
    self.lookahead_speed_factor_down = self._get_lookahead_factor("SpeedLimitLookaheadFactorDown")
    self.lookahead_speed_factor_up = self._get_lookahead_factor("SpeedLimitLookaheadFactorUp")
    self._latched_lower_limit = 0.
    self._latched_lower_current_limit = 0.
    self._latched_lower_unlimited = False
    self._latched_lower_seen_at = 0.
    self._latched_lower_distance = 0.

  def _clear_latched_lower_limit(self) -> None:
    self._latched_lower_limit = 0.
    self._latched_lower_current_limit = 0.
    self._latched_lower_unlimited = False
    self._latched_lower_seen_at = 0.
    self._latched_lower_distance = 0.

  def update_speed_limit_states(self, hold_lower_limit: bool = False) -> None:
    self.speed_limit_final = self.speed_limit + self.speed_limit_offset
    if not hold_lower_limit or self.speed_limit <= 0.:
      self.speed_limit_target_hold_started_at = None

    if self.speed_limit > 0.:
      speed_conv = CV.MS_TO_KPH if self.is_metric else CV.MS_TO_MPH
      is_small_rise = abs(self.speed_limit_final - self.speed_limit_final_last) * speed_conv < 1.0
      should_hold_target = (hold_lower_limit and self.speed_limit_final_last > 0. and
                            self.speed_limit_final > self.speed_limit_final_last and
                            self.v_ego > self.speed_limit_final_last and is_small_rise)
      if should_hold_target:
        now = time.monotonic()
        if self.speed_limit_target_hold_started_at is None:
          self.speed_limit_target_hold_started_at = now
        if now - self.speed_limit_target_hold_started_at < SPEED_LIMIT_TARGET_JITTER_HOLD_PERIOD:
          return

      self.speed_limit_target_hold_started_at = None

      self.speed_limit_last = self.speed_limit
      self.speed_limit_final_last = self.speed_limit_final
      self.speed_limit_last_unlimited = self.speed_limit_unlimited

  @property
  def speed_limit_valid(self) -> bool:
    return self.speed_limit > 0.

  @property
  def speed_limit_last_valid(self) -> bool:
    return self.speed_limit_last > 0.

  def update_params(self):
    if self.frame % int(PARAMS_UPDATE_PERIOD / DT_MDL) == 0:
      self.policy = self.params.get("SpeedLimitPolicy", return_default=True)
      self.is_metric = self.params.get_bool("IsMetric")
      self.offset_type = self.params.get("SpeedLimitOffsetType", return_default=True)
      self.offset_value = self.params.get("SpeedLimitValueOffset", return_default=True)
      self.lookahead_speed_factor_down = self._get_lookahead_factor("SpeedLimitLookaheadFactorDown")
      self.lookahead_speed_factor_up = self._get_lookahead_factor("SpeedLimitLookaheadFactorUp")

  def _get_lookahead_factor(self, key: str) -> float:
    try:
      value = get_sanitize_int_param(key, 0, LOOKAHEAD_FACTOR_MAX, self.params)
    except UnknownKeyName:
      # Source-only updates can precede rebuilding libparams_c with new keys.
      return 0.
    return value / LOOKAHEAD_FACTOR_SCALE

  def _get_speed_limit_offset(self, speed_limit: float | None = None) -> float:
    speed_limit = self.speed_limit if speed_limit is None else speed_limit
    if self.offset_type == OffsetType.off:
      return 0
    elif self.offset_type == OffsetType.fixed:
      return float(self.offset_value * (CV.KPH_TO_MS if self.is_metric else CV.MPH_TO_MS))
    elif self.offset_type == OffsetType.percentage:
      return float(self.offset_value * 0.01 * speed_limit)
    else:
      raise NotImplementedError("Offset not supported")

  def _reset_limit_sources(self, source: custom.LongitudinalPlanSP.SpeedLimit.Source) -> None:
    self.limit_solutions[source] = 0.
    self.distance_solutions[source] = 0.

  def _get_from_car_state(self, sm: messaging.SubMaster) -> None:
    self._reset_limit_sources(SpeedLimitSource.car)
    car_limit = sm['carStateSP'].speedLimit
    self.car_limit_unlimited = is_unlimited_car_limit(car_limit)
    self.limit_solutions[SpeedLimitSource.car] = UNLIMITED_TARGET_MS if self.car_limit_unlimited else car_limit
    self.distance_solutions[SpeedLimitSource.car] = 0.

  def _get_from_map_data(self, sm: messaging.SubMaster) -> None:
    self._reset_limit_sources(SpeedLimitSource.map)
    self._map_current_speed_limit = 0.
    self.map_limit_unlimited = self.map_ahead_unlimited = False
    self._map_current_unlimited = False
    self._process_map_data(sm)

  def _process_map_data(self, sm: messaging.SubMaster) -> None:
    map_data = sm['liveMapDataSP']

    # GPS timestamps are wall-clock time, so use receive times, which share the monotonic clock.
    oldest_data_time = min(sm.recv_time[self._gps_location_service], sm.recv_time['liveMapDataSP'])
    if time.monotonic() - oldest_data_time > LIMIT_MAX_MAP_DATA_AGE:
      self._clear_latched_lower_limit()
      return

    speed_limit = map_data.speedLimit if map_data.speedLimitValid else 0.
    next_speed_limit = map_data.speedLimitAhead if map_data.speedLimitAheadValid else 0.
    self.map_limit_unlimited = speed_limit > 0. and map_data.speedLimitUnlimited
    self.map_ahead_unlimited = next_speed_limit > 0. and map_data.speedLimitAheadUnlimited
    self._map_current_unlimited = self.map_limit_unlimited
    speed_limit = UNLIMITED_TARGET_MS if self.map_limit_unlimited else speed_limit
    next_speed_limit = UNLIMITED_TARGET_MS if self.map_ahead_unlimited else next_speed_limit
    self._map_current_speed_limit = speed_limit

    self._calculate_map_data_limits(sm, speed_limit, next_speed_limit)

  def _calculate_map_data_limits(self, sm: messaging.SubMaster, speed_limit: float, next_speed_limit: float) -> None:
    map_data = sm['liveMapDataSP']

    now = time.monotonic()
    distance_since_map_data = self.v_ego * (now - sm.recv_time['liveMapDataSP'])
    distance_to_speed_limit_ahead = max(0., map_data.speedLimitAheadDistance - distance_since_map_data)

    self.limit_solutions[SpeedLimitSource.map] = speed_limit
    self.distance_solutions[SpeedLimitSource.map] = 0.

    # A missing current map limit must not discard a valid, nearer upcoming
    # restriction. Without a current map limit, use ego speed as the reference
    # so we only promote a genuinely lower upcoming target.
    reference_limit = speed_limit if speed_limit > 0. else self.v_ego
    lower_limit_ahead = 0. < next_speed_limit < reference_limit
    higher_limit_ahead = speed_limit > 0. and next_speed_limit > speed_limit

    same_current_limit = abs(speed_limit - self._latched_lower_current_limit) <= SPEED_LIMIT_EQUAL_TOLERANCE
    same_distance = (distance_to_speed_limit_ahead <=
                     self._latched_lower_distance + SPEED_LIMIT_LOWER_APPROACH_DISTANCE_JUMP_M)
    matched_latch = (self._latched_lower_limit > 0. and next_speed_limit > 0. and same_current_limit and
                     same_distance and abs(next_speed_limit - self._latched_lower_limit) <= SPEED_LIMIT_EQUAL_TOLERANCE)
    # mapd can briefly stop reporting the upcoming limit while it promotes that
    # limit to current. Keep the already-qualified lower target over that gap.
    hold_latched_handoff = (self._latched_lower_limit > 0. and not lower_limit_ahead and next_speed_limit <= 0. and
                            same_current_limit and self._latched_lower_limit < speed_limit - SPEED_LIMIT_EQUAL_TOLERANCE and
                            now - self._latched_lower_seen_at <= SPEED_LIMIT_LOWER_APPROACH_HANDOFF_HOLD_S)

    if matched_latch:
      # Once selected, keep the lower target latched while it approaches: the
      # braking-distance trigger shrinks as ego slows and would otherwise revert
      # to the old higher limit before the boundary.
      self.limit_solutions[SpeedLimitSource.map] = self._latched_lower_limit
      self.distance_solutions[SpeedLimitSource.map] = distance_to_speed_limit_ahead
      self.map_limit_unlimited = self._latched_lower_unlimited
      self._latched_lower_seen_at = now
      self._latched_lower_distance = distance_to_speed_limit_ahead
    elif lower_limit_ahead:
      adapt_distance = 0.
      if next_speed_limit < self.v_ego:
        adapt_time = (next_speed_limit - self.v_ego) / LIMIT_ADAPT_ACC
        adapt_distance = self.v_ego * adapt_time + 0.5 * LIMIT_ADAPT_ACC * adapt_time ** 2
      lookahead_base_speed = speed_limit if speed_limit > 0. else next_speed_limit
      lookahead_distance = lookahead_base_speed * CV.MS_TO_KPH * self.lookahead_speed_factor_down

      # Use the configured speed-times-multiplier range to make the upcoming
      # lower limit active early enough for gradual adaptation. The ordinary
      # braking-distance trigger remains in place when lookahead is disabled.
      if distance_to_speed_limit_ahead <= max(adapt_distance, lookahead_distance):
        self.limit_solutions[SpeedLimitSource.map] = next_speed_limit
        self.distance_solutions[SpeedLimitSource.map] = distance_to_speed_limit_ahead
        self.map_limit_unlimited = self.map_ahead_unlimited
        self._latched_lower_limit = next_speed_limit
        self._latched_lower_current_limit = speed_limit
        self._latched_lower_unlimited = self.map_ahead_unlimited
        self._latched_lower_seen_at = now
        self._latched_lower_distance = distance_to_speed_limit_ahead
      else:
        self._clear_latched_lower_limit()
    elif hold_latched_handoff:
      self.limit_solutions[SpeedLimitSource.map] = self._latched_lower_limit
      self.distance_solutions[SpeedLimitSource.map] = distance_to_speed_limit_ahead
      self.map_limit_unlimited = self._latched_lower_unlimited
    else:
      self._clear_latched_lower_limit()
      if higher_limit_ahead:
        # Start adapting toward a higher map limit before reaching its boundary.
        # There is no braking-distance trigger for a speed increase.
        lookahead_distance = speed_limit * CV.MS_TO_KPH * self.lookahead_speed_factor_up
        if distance_to_speed_limit_ahead <= lookahead_distance:
          self.limit_solutions[SpeedLimitSource.map] = next_speed_limit
          self.distance_solutions[SpeedLimitSource.map] = distance_to_speed_limit_ahead
          self.map_limit_unlimited = self.map_ahead_unlimited

  def _get_source_solution_according_to_policy(self) -> custom.LongitudinalPlanSP.SpeedLimit.Source:
    sources_for_policy = self._policy_to_sources_map[Policy(self.policy)]

    if Policy(self.policy) != Policy.combined:
      # They are ordered in the order of preference, so we pick the first that's non-zero
      for source in sources_for_policy:
        if self.limit_solutions[source] > 0.:
          return source
      return SpeedLimitSource.none

    sources_with_limits = [(s, limit) for s, limit in [(s, self.limit_solutions[s]) for s in sources_for_policy] if limit > 0.]
    if sources_with_limits:
      return min(sources_with_limits, key=lambda x: x[1])[0]

    return SpeedLimitSource.none

  def _resolve_limit_sources(self, sm: messaging.SubMaster, current_only: bool = False) -> tuple[float, float, custom.LongitudinalPlanSP.SpeedLimit.Source]:
    """Get limit solutions from each data source"""
    self._get_from_car_state(sm)
    self._get_from_map_data(sm)

    if current_only:
      # Engagement accepts the present zone, never an upcoming map target.
      self._clear_latched_lower_limit()
      self.limit_solutions[SpeedLimitSource.map] = self._map_current_speed_limit
      self.distance_solutions[SpeedLimitSource.map] = 0.
      self.map_limit_unlimited = self._map_current_unlimited

    source = self._get_source_solution_according_to_policy()
    self.speed_limit_unlimited = (self.car_limit_unlimited if source == SpeedLimitSource.car else
                                  self.map_limit_unlimited if source == SpeedLimitSource.map else False)
    speed_limit = self.limit_solutions[source] if source else 0.
    distance = self.distance_solutions[source] if source else 0.

    return speed_limit, distance, source

  def update(self, v_ego: float, sm: messaging.SubMaster, current_only: bool = False, hold_lower_limit: bool = False) -> None:
    self.v_ego = v_ego
    self.update_params()

    self.speed_limit, self.distance, self.source = self._resolve_limit_sources(sm, current_only)
    # Unlimited sections use UNLIMITED_TARGET_MS as their speed_limit, so the
    # configured offset applies to that advisory target just like any limit.
    self.speed_limit_offset = self._get_speed_limit_offset()

    self.update_speed_limit_states(hold_lower_limit)

    self.frame += 1
