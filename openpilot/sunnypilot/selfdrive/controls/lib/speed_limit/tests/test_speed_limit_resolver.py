"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import random
import time

from openpilot.common.parameterized import parameterized

from openpilot.cereal import custom
from openpilot.common.constants import CV
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import LIMIT_MAX_MAP_DATA_AGE

from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_resolver import (
  SpeedLimitResolver, ALL_SOURCES, SPEED_LIMIT_LOWER_APPROACH_HANDOFF_HOLD_S,
)
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import OffsetType, Policy
from openpilot.common.test import OpenpilotTestCase

SpeedLimitSource = custom.LongitudinalPlanSP.SpeedLimit.Source


def create_mock(properties, mocker):
  mock = mocker.MagicMock()
  for _property, value in properties.items():
    setattr(mock, _property, value)
  return mock


def setup_sm_mock(mocker):
  cruise_speed_limit = random.uniform(0, 120)
  live_map_data_limit = random.uniform(0, 120)

  car_state = create_mock({
    'gasPressed': False,
    'brakePressed': False,
    'standstill': False,
  }, mocker)
  car_state_sp = create_mock({
    'speedLimit': cruise_speed_limit,
  }, mocker)
  live_map_data = create_mock({
    'speedLimit': live_map_data_limit,
    'speedLimitValid': True,
    'speedLimitUnlimited': False,
    'speedLimitAhead': 0.,
    'speedLimitAheadValid': 0.,
    'speedLimitAheadDistance': 0.,
    'speedLimitAheadUnlimited': False,
  }, mocker)
  gps_data = create_mock({
    'unixTimestampMillis': 1_700_000_000_000,  # wall-clock time, unrelated to the monotonic clock
  }, mocker)
  sm_mock = mocker.MagicMock()
  sm_mock.recv_time = dict.fromkeys(('gpsLocation', 'liveMapDataSP'), time.monotonic())
  sm_mock.__getitem__.side_effect = lambda key: {
    'carState': car_state,
    'liveMapDataSP': live_map_data,
    'carStateSP': car_state_sp,
    'gpsLocation': gps_data,
  }[key]
  return sm_mock


parametrized_policies = parameterized.expand(
  [
    (Policy.car_state_only, 'carStateSP', SpeedLimitSource.car),
    (Policy.car_state_priority, 'carStateSP', SpeedLimitSource.car),
    (Policy.map_data_only, 'liveMapDataSP', SpeedLimitSource.map),
    (Policy.map_data_priority, 'liveMapDataSP', SpeedLimitSource.map),
  ],
  names=["policy", "sm_key", "function_key"]
)


def resolver_class():
  return SpeedLimitResolver


class TestSpeedLimitResolverValidation(OpenpilotTestCase):

  def test_small_target_jitter_is_held_briefly_while_assist_is_slowing(self):
    resolver = SpeedLimitResolver()
    resolver.speed_limit = 50 * CV.KPH_TO_MS
    resolver.speed_limit_offset = 0.
    resolver.v_ego = 40 * CV.KPH_TO_MS
    resolver.update_speed_limit_states()
    assert resolver.speed_limit_final_last == 50 * CV.KPH_TO_MS

    resolver.speed_limit = 50.5 * CV.KPH_TO_MS
    resolver.v_ego = 55 * CV.KPH_TO_MS
    resolver.update_speed_limit_states(hold_lower_limit=True)
    assert resolver.speed_limit_final_last == 50 * CV.KPH_TO_MS

    resolver.speed_limit_target_hold_started_at = time.monotonic() - 2
    resolver.update_speed_limit_states(hold_lower_limit=True)
    assert resolver.speed_limit_final_last == 50.5 * CV.KPH_TO_MS

  def test_distinct_higher_speed_limit_is_not_held_while_active(self):
    resolver = SpeedLimitResolver()
    resolver.speed_limit = 50 * CV.KPH_TO_MS
    resolver.v_ego = 55 * CV.KPH_TO_MS
    resolver.update_speed_limit_states()

    resolver.speed_limit = 130 * CV.KPH_TO_MS
    resolver.v_ego = 55 * CV.KPH_TO_MS
    resolver.update_speed_limit_states(hold_lower_limit=True)
    assert resolver.speed_limit_final_last == 130 * CV.KPH_TO_MS

  def test_higher_target_is_not_held_during_gas_override(self):
    resolver = SpeedLimitResolver()
    resolver.speed_limit = 50 * CV.KPH_TO_MS
    resolver.v_ego = 55 * CV.KPH_TO_MS
    resolver.update_speed_limit_states()

    resolver.speed_limit = 50.5 * CV.KPH_TO_MS
    resolver.update_speed_limit_states(hold_lower_limit=False)
    assert resolver.speed_limit_final_last == 50.5 * CV.KPH_TO_MS

  @parameterized.expand(list(Policy), names=["policy"])
  def test_initial_state(self, resolver_class, policy):
    resolver = resolver_class()
    resolver.policy = policy
    for source in ALL_SOURCES:
      if source in resolver.limit_solutions:
        assert resolver.limit_solutions[source] == 0.
        assert resolver.distance_solutions[source] == 0.

  @parametrized_policies
  def test_resolver(self, resolver_class, policy, sm_key, function_key, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = setup_sm_mock(mocker)
    source_speed_limit = sm_mock[sm_key].speedLimit

    # Assert the resolver
    resolver.update(source_speed_limit, sm_mock)
    assert resolver.speed_limit == source_speed_limit
    assert resolver.source == ALL_SOURCES[function_key]

  def test_resolver_combined(self, resolver_class, mocker):
    resolver = resolver_class()
    resolver.policy = Policy.combined
    sm_mock = setup_sm_mock(mocker)
    socket_to_source = {'carStateSP': SpeedLimitSource.car, 'liveMapDataSP': SpeedLimitSource.map}
    minimum_key, minimum_speed_limit = min(
      ((key, sm_mock[key].speedLimit) for key in
       socket_to_source.keys()), key=lambda x: x[1])

    # Assert the resolver
    resolver.update(minimum_speed_limit, sm_mock)
    assert resolver.speed_limit == minimum_speed_limit
    assert resolver.source == socket_to_source[minimum_key]

  @parametrized_policies
  def test_parser(self, resolver_class, policy, sm_key, function_key, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = setup_sm_mock(mocker)
    source_speed_limit = sm_mock[sm_key].speedLimit

    # Assert the parsing
    resolver.update(source_speed_limit, sm_mock)
    assert resolver.limit_solutions[ALL_SOURCES[function_key]] == source_speed_limit
    assert resolver.distance_solutions[ALL_SOURCES[function_key]] == 0.

  @parameterized.expand(list(Policy), names=["policy"])
  def test_resolve_interaction_in_update(self, resolver_class, policy, mocker):
    v_ego = 50
    resolver = resolver_class()
    resolver.policy = policy

    sm_mock = setup_sm_mock(mocker)
    resolver.update(v_ego, sm_mock)

    # After resolution
    assert resolver.speed_limit is not None
    assert resolver.distance is not None
    assert resolver.source is not None

  @parameterized.expand(list(Policy), names=["policy"])
  def test_old_map_data_ignored(self, resolver_class, policy, mocker):
    for stale_service in ('gpsLocation', 'liveMapDataSP'):
      resolver = resolver_class()
      resolver.policy = policy
      sm_mock = setup_sm_mock(mocker)
      sm_mock.recv_time[stale_service] -= 2 * LIMIT_MAX_MAP_DATA_AGE
      resolver._get_from_map_data(sm_mock)
      assert resolver.limit_solutions[SpeedLimitSource.map] == 0.
      assert resolver.distance_solutions[SpeedLimitSource.map] == 0.

  def test_lower_limit_ahead_is_used_before_the_sign_while_moving(self, mocker):
    for distance, expected_kph in ((450., 100), (350., 70)):
      resolver = SpeedLimitResolver()
      resolver.policy = Policy.map_data_only
      resolver.lookahead_speed_factor_down = 4.

      sm_mock = setup_sm_mock(mocker)
      map_data = sm_mock['liveMapDataSP']
      map_data.speedLimit = 100 * CV.KPH_TO_MS
      map_data.speedLimitAhead = 70 * CV.KPH_TO_MS
      map_data.speedLimitAheadValid = True
      map_data.speedLimitAheadDistance = distance

      resolver.update(100 * CV.KPH_TO_MS, sm_mock)
      assert round(resolver.speed_limit * CV.MS_TO_KPH) == expected_kph

  def test_zero_higher_limit_lookahead_waits_for_boundary(self, mocker):
    resolver = SpeedLimitResolver()
    resolver.policy = Policy.map_data_only
    resolver.lookahead_speed_factor_up = 0.

    sm_mock = setup_sm_mock(mocker)
    map_data = sm_mock['liveMapDataSP']
    map_data.speedLimit = 50 * CV.KPH_TO_MS
    map_data.speedLimitAhead = 80 * CV.KPH_TO_MS
    map_data.speedLimitAheadValid = True
    map_data.speedLimitAheadDistance = 1.

    resolver.update(45 * CV.KPH_TO_MS, sm_mock)

    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 50

  def test_higher_limit_lookahead_uses_current_limit_multiplier(self, mocker):
    for distance, expected_kph in ((60., 50), (40., 80)):
      resolver = SpeedLimitResolver()
      resolver.policy = Policy.map_data_only
      resolver.lookahead_speed_factor_up = 1.

      sm_mock = setup_sm_mock(mocker)
      map_data = sm_mock['liveMapDataSP']
      map_data.speedLimit = 50 * CV.KPH_TO_MS
      map_data.speedLimitAhead = 80 * CV.KPH_TO_MS
      map_data.speedLimitAheadValid = True
      map_data.speedLimitAheadDistance = distance

      resolver.update(45 * CV.KPH_TO_MS, sm_mock)

      assert round(resolver.speed_limit * CV.MS_TO_KPH) == expected_kph

  def test_higher_limit_lookahead_distance_uses_current_70kph_times_multiplier(self, mocker):
    # 70 km/h current, 100 km/h upcoming, factor 2.5 -> 175 m (70 * 2.5), not 250 m.
    for distance, expected_kph in ((176., 70), (174., 100)):
      resolver = SpeedLimitResolver()
      resolver.policy = Policy.map_data_only
      resolver.lookahead_speed_factor_up = 2.5

      sm_mock = setup_sm_mock(mocker)
      map_data = sm_mock['liveMapDataSP']
      map_data.speedLimit = 70 * CV.KPH_TO_MS
      map_data.speedLimitAhead = 100 * CV.KPH_TO_MS
      map_data.speedLimitAheadValid = True
      map_data.speedLimitAheadDistance = distance

      resolver.update(70 * CV.KPH_TO_MS, sm_mock)

      assert round(resolver.speed_limit * CV.MS_TO_KPH) == expected_kph

  def test_higher_unlimited_limit_lookahead_carries_unlimited_state(self, mocker):
    resolver = SpeedLimitResolver()
    resolver.policy = Policy.map_data_only
    resolver.lookahead_speed_factor_up = 1.5

    sm_mock = setup_sm_mock(mocker)
    map_data = sm_mock['liveMapDataSP']
    map_data.speedLimit = 80 * CV.KPH_TO_MS
    map_data.speedLimitUnlimited = False
    map_data.speedLimitAhead = 145 * CV.KPH_TO_MS
    map_data.speedLimitAheadValid = True
    map_data.speedLimitAheadUnlimited = True
    map_data.speedLimitAheadDistance = 100.

    resolver.update(70 * CV.KPH_TO_MS, sm_mock)

    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 130
    assert resolver.speed_limit_unlimited

  def test_unlimited_map_limit_applies_offset(self, mocker):
    resolver = SpeedLimitResolver()
    resolver.policy = Policy.map_data_priority
    resolver.offset_type = OffsetType.percentage
    resolver.offset_value = 2

    sm_mock = setup_sm_mock(mocker)
    sm_mock['carStateSP'].speedLimit = 253 * CV.KPH_TO_MS
    map_data = sm_mock['liveMapDataSP']
    map_data.speedLimit = 145 * CV.KPH_TO_MS  # mapd's value for maxspeed=none
    map_data.speedLimitUnlimited = True

    resolver.update(120 * CV.KPH_TO_MS, sm_mock)

    assert resolver.source == SpeedLimitSource.map
    assert resolver.speed_limit_unlimited
    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 130
    assert round(resolver.speed_limit_offset * CV.MS_TO_KPH, 1) == 2.6
    assert round(resolver.speed_limit_final_last * CV.MS_TO_KPH) == 133

  def test_unlimited_car_limit_applies_offset(self, mocker):
    resolver = SpeedLimitResolver()
    resolver.policy = Policy.car_state_only
    resolver.offset_type = OffsetType.fixed
    resolver.is_metric = True
    resolver.offset_value = 5

    sm_mock = setup_sm_mock(mocker)
    sm_mock['carStateSP'].speedLimit = 253 * CV.KPH_TO_MS

    resolver.update(120 * CV.KPH_TO_MS, sm_mock)

    assert resolver.source == SpeedLimitSource.car
    assert resolver.speed_limit_unlimited
    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 130
    assert round(resolver.speed_limit_offset * CV.MS_TO_KPH) == 5
    assert round(resolver.speed_limit_final_last * CV.MS_TO_KPH) == 135

  def test_latched_lower_limit_survives_braking_distance_shrinking(self, mocker):
    resolver = SpeedLimitResolver()
    resolver.policy = Policy.map_data_only
    resolver.lookahead_speed_factor_down = 0.

    sm_mock = setup_sm_mock(mocker)
    map_data = sm_mock['liveMapDataSP']
    map_data.speedLimit = 100 * CV.KPH_TO_MS
    map_data.speedLimitValid = True
    map_data.speedLimitAhead = 70 * CV.KPH_TO_MS
    map_data.speedLimitAheadValid = True
    map_data.speedLimitAheadDistance = 190.

    resolver.update(100 * CV.KPH_TO_MS, sm_mock)
    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 70

    # Ego slowed faster than the ideal profile, shrinking adapt_distance while
    # still approaching the boundary. The selected lower limit must stay active.
    map_data.speedLimitAheadDistance = 80.
    resolver.update(70 * CV.KPH_TO_MS, sm_mock)
    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 70
    assert resolver.distance > 0.

    map_data.speedLimitAheadDistance = 30.
    resolver.update(65 * CV.KPH_TO_MS, sm_mock)
    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 70

    # When mapd promotes the limit to current, the latch ends on the same target.
    map_data.speedLimit = 70 * CV.KPH_TO_MS
    map_data.speedLimitAheadValid = False
    resolver.update(65 * CV.KPH_TO_MS, sm_mock)
    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 70
    assert resolver._latched_lower_limit == 0.

  def test_latched_lower_limit_holds_brief_map_handoff_gap(self, mocker):
    resolver = SpeedLimitResolver()
    resolver.policy = Policy.map_data_only
    resolver.lookahead_speed_factor_down = 0.

    sm_mock = setup_sm_mock(mocker)
    map_data = sm_mock['liveMapDataSP']
    map_data.speedLimit = 100 * CV.KPH_TO_MS
    map_data.speedLimitValid = True
    map_data.speedLimitAhead = 70 * CV.KPH_TO_MS
    map_data.speedLimitAheadValid = True
    map_data.speedLimitAheadDistance = 190.
    resolver.update(100 * CV.KPH_TO_MS, sm_mock)
    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 70

    # Upcoming report drops while current is still the old limit: hold briefly.
    map_data.speedLimitAheadValid = False
    map_data.speedLimitAheadDistance = 0.
    resolver.update(65 * CV.KPH_TO_MS, sm_mock)
    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 70

    # A prolonged gap expires the hold instead of keeping a stale upcoming limit.
    resolver._latched_lower_seen_at = time.monotonic() - SPEED_LIMIT_LOWER_APPROACH_HANDOFF_HOLD_S - 1.
    resolver.update(65 * CV.KPH_TO_MS, sm_mock)
    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 100
    assert resolver._latched_lower_limit == 0.

  def test_engagement_clears_latched_lower_limit(self, mocker):
    resolver = SpeedLimitResolver()
    resolver.policy = Policy.map_data_only
    resolver.lookahead_speed_factor_down = 0.

    sm_mock = setup_sm_mock(mocker)
    map_data = sm_mock['liveMapDataSP']
    map_data.speedLimit = 100 * CV.KPH_TO_MS
    map_data.speedLimitValid = True
    map_data.speedLimitAhead = 70 * CV.KPH_TO_MS
    map_data.speedLimitAheadValid = True
    map_data.speedLimitAheadDistance = 190.
    resolver.update(100 * CV.KPH_TO_MS, sm_mock)
    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 70

    resolver.update(100 * CV.KPH_TO_MS, sm_mock, current_only=True)
    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 100
    assert resolver._latched_lower_limit == 0.

  def test_latched_lower_limit_clears_when_boundary_moves_farther(self, mocker):
    resolver = SpeedLimitResolver()
    resolver.policy = Policy.map_data_only
    resolver.lookahead_speed_factor_down = 0.

    sm_mock = setup_sm_mock(mocker)
    map_data = sm_mock['liveMapDataSP']
    map_data.speedLimit = 100 * CV.KPH_TO_MS
    map_data.speedLimitValid = True
    map_data.speedLimitAhead = 70 * CV.KPH_TO_MS
    map_data.speedLimitAheadValid = True
    map_data.speedLimitAheadDistance = 190.
    resolver.update(100 * CV.KPH_TO_MS, sm_mock)
    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 70

    # Small refreshes of the same boundary keep the latch.
    map_data.speedLimitAheadDistance = 195.
    resolver.update(70 * CV.KPH_TO_MS, sm_mock)
    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 70

    # The same upcoming limit now belongs to a different, much farther boundary.
    map_data.speedLimitAheadDistance = 400.
    resolver.update(70 * CV.KPH_TO_MS, sm_mock)
    assert round(resolver.speed_limit * CV.MS_TO_KPH) == 100
    assert resolver._latched_lower_limit == 0.

  def test_upcoming_lower_limit_used_without_current_map_limit(self, mocker):
    resolver = SpeedLimitResolver()
    resolver.policy = Policy.map_data_only
    resolver.lookahead_speed_factor_down = 4.

    sm_mock = setup_sm_mock(mocker)
    map_data = sm_mock['liveMapDataSP']
    map_data.speedLimit = 0.
    map_data.speedLimitValid = False
    map_data.speedLimitUnlimited = False
    map_data.speedLimitAhead = 25 * CV.MPH_TO_MS
    map_data.speedLimitAheadValid = True
    map_data.speedLimitAheadUnlimited = False
    map_data.speedLimitAheadDistance = 100.

    resolver.update(15., sm_mock)

    assert resolver.speed_limit == map_data.speedLimitAhead
    assert resolver.source == SpeedLimitSource.map
    assert resolver.distance > 0.
