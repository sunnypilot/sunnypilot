"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import json
import platform

import openpilot.cereal.messaging as messaging
from openpilot.common.constants import CV
from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.mapd.live_map_data.osm_map_data import OsmMapData
from openpilot.sunnypilot.navd.helpers import Coordinate


class TestOsmMapData(OpenpilotTestCase):
  """The mapd binary reads its position from the memory params as JSON, so mapd_manager has to feed it."""

  LATITUDE = 32.875134
  LONGITUDE = -117.209777
  BEARING = 90.0

  def setup_method(self):
    self.mem_params = Params("/dev/shm/params") if platform.system() != "Darwin" else Params()
    self.mem_params.remove("LastGPSPosition")
    self.map_data = OsmMapData()
    self.pm = messaging.PubMaster(['gpsLocationSP'])

  def location_message(self, has_fix: bool):
    msg = messaging.new_message('gpsLocationSP', valid=has_fix)
    location = msg.gpsLocationSP
    location.hasFix = has_fix
    location.latitude, location.longitude, location.bearingDeg = self.LATITUDE, self.LONGITUDE, self.BEARING
    return msg

  def send_location(self, has_fix: bool) -> None:
    # the first exchange synchronizes the PUB/SUB connection, the second one is actually received
    self.pm.send('gpsLocationSP', self.location_message(has_fix))
    self.map_data.sm.update(1000)
    self.pm.send('gpsLocationSP', self.location_message(has_fix))
    self.map_data.sm.update(1000)

  def read_position(self) -> dict:
    value = self.mem_params.get("LastGPSPosition")
    self.assertIsNotNone(value, "LastGPSPosition was not written for mapd")
    return json.loads(value)

  def test_writes_position_for_mapd(self):
    self.send_location(True)
    self.map_data.tick()

    position = self.read_position()
    self.assertAlmostEqual(position['latitude'], self.LATITUDE, delta=1e-6)
    self.assertAlmostEqual(position['longitude'], self.LONGITUDE, delta=1e-6)
    self.assertAlmostEqual(position['bearing'], self.BEARING, delta=1e-6)

  def test_invalid_localizer_keeps_last_known_position(self):
    self.send_location(True)
    self.map_data.tick()

    self.send_location(False)
    self.map_data.tick()

    position = self.read_position()
    self.assertAlmostEqual(position['latitude'], self.LATITUDE, delta=1e-6)
    self.assertAlmostEqual(position['longitude'], self.LONGITUDE, delta=1e-6)

  def test_tick_without_any_known_position(self):
    self.map_data.last_position = None
    self.map_data.tick()
    self.assertEqual(self.map_data.get_current_speed_limit(), 0.0)


class FakeMemParams(dict):
  def get(self, key, default=None):
    return super().get(key, default)


class TestOsmSpeedLimitHandoff(OpenpilotTestCase):
  KPH = CV.KPH_TO_MS
  BOUNDARY_LAT = 0.0008

  def _map(self, raw_current_kph, next_limit_kph, next_lat=BOUNDARY_LAT, position_lat=0.001):
    osm = OsmMapData.__new__(OsmMapData)
    osm.mem_params = FakeMemParams(
      MapSpeedLimit=raw_current_kph * self.KPH,
      NextMapSpeedLimit={"speedlimit": next_limit_kph * self.KPH, "latitude": next_lat, "longitude": 0.0},
    )
    osm.last_position = Coordinate(position_lat, 0.0)
    osm.last_bearing = 0.0
    osm.native_geometry = [[0.0, 0.0], [0.002, 0.0]]
    osm._reset_speed_limit_handoff()
    return osm

  def test_crossed_boundary_promotes_limit_until_current_updates(self):
    osm = self._map(100, 70)
    osm._update_speed_limit_handoff()
    assert round(osm.get_current_speed_limit() * CV.MS_TO_KPH) == 70
    assert osm.get_next_speed_limit_and_distance() == (0.0, 0.0)

    # mapd catches up and promotes the new way to current.
    osm.mem_params["MapSpeedLimit"] = 70 * self.KPH
    osm.mem_params["NextMapSpeedLimit"] = {}
    osm._update_speed_limit_handoff()
    assert round(osm.get_current_speed_limit() * CV.MS_TO_KPH) == 70
    assert osm._handoff_limit == 0.

  def test_boundary_ahead_is_not_promoted(self):
    osm = self._map(100, 70, position_lat=0.0005)
    osm._update_speed_limit_handoff()
    assert round(osm.get_current_speed_limit() * CV.MS_TO_KPH) == 100

  def test_missing_upcoming_report_uses_cached_boundary_during_race(self):
    # Ahead boundary observed while still ahead.
    osm = self._map(100, 70, position_lat=0.0005)
    osm._update_speed_limit_handoff()
    assert round(osm.get_current_speed_limit() * CV.MS_TO_KPH) == 100

    # mapd clears NextMapSpeedLimit in the same cycle that current is still old.
    osm.last_position = Coordinate(0.001, 0.0)
    osm.mem_params["NextMapSpeedLimit"] = {}
    osm._update_speed_limit_handoff()
    assert round(osm.get_current_speed_limit() * CV.MS_TO_KPH) == 70

  def test_handoff_hold_persists_beyond_time_limit_at_low_speed(self, mocker):
    clock = mocker.patch('openpilot.sunnypilot.mapd.live_map_data.osm_map_data.time.monotonic', return_value=1000.)
    osm = self._map(100, 70)
    osm._update_speed_limit_handoff()
    assert round(osm.get_current_speed_limit() * CV.MS_TO_KPH) == 70

    # Stopped or crawling just past the boundary: mapd can stay on the old way
    # for longer than the old 3 s timeout, but the limit must not revert.
    clock.return_value = 1010.
    osm._update_speed_limit_handoff()
    assert round(osm.get_current_speed_limit() * CV.MS_TO_KPH) == 70

  def test_handoff_hold_expires_after_distance_without_current_update(self):
    osm = self._map(100, 70)
    osm._update_speed_limit_handoff()
    assert round(osm.get_current_speed_limit() * CV.MS_TO_KPH) == 70

    # Travel well past mapd's catch-up range. The stale hold ends.
    osm.last_position = Coordinate(0.0013, 0.0)
    osm._update_speed_limit_handoff()
    assert round(osm.get_current_speed_limit() * CV.MS_TO_KPH) == 100
    assert osm._handoff_limit == 0.

    # The consumed boundary is not promoted again by jitter back near it.
    osm.last_position = Coordinate(0.001, 0.0)
    osm._update_speed_limit_handoff()
    assert round(osm.get_current_speed_limit() * CV.MS_TO_KPH) == 100
    assert osm._handoff_limit == 0.

  def test_unlimited_promoted_boundary_carries_unlimited_state(self):
    osm = self._map(100, 145)
    osm._update_speed_limit_handoff()
    assert round(osm.get_current_speed_limit() * CV.MS_TO_KPH) == 145
    assert osm.get_speed_limit_unlimited()
