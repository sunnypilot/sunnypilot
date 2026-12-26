"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.common.constants import CV
from openpilot.sunnypilot.mapd.live_map_data.osm_map_data import OsmMapData
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.unlimited import is_unlimited_car_limit, is_unlimited_map_limit

KPH = CV.KPH_TO_MS


def test_car_unlimited_marker():
  assert is_unlimited_car_limit(253 * KPH)
  assert not is_unlimited_car_limit(145 * KPH)
  assert not is_unlimited_car_limit(130 * KPH)


def test_map_unlimited_markers():
  # mapd reports maxspeed=none as 145 km/h; the car marker is accepted too.
  assert is_unlimited_map_limit(145 * KPH)
  assert is_unlimited_map_limit(40.2778)  # as stored in MapSpeedLimit
  assert is_unlimited_map_limit(253 * KPH)
  for kph in (0, 120, 130, 140, 150):
    assert not is_unlimited_map_limit(kph * KPH)


class FakeMemParams(dict):
  def get(self, key, default=None):
    return super().get(key, default)


def _osm(current_kph, ahead_kph):
  osm = OsmMapData.__new__(OsmMapData)
  osm.mem_params = FakeMemParams(MapSpeedLimit=current_kph * KPH,
                                 NextMapSpeedLimit={"speedlimit": ahead_kph * KPH, "latitude": 0, "longitude": 0})
  osm._reset_speed_limit_handoff()
  osm._native_direction_valid = lambda: True
  return osm


def test_osm_reports_mapd_none_as_unlimited():
  osm = _osm(145, 120)
  assert osm.get_speed_limit_unlimited()
  assert not osm.get_speed_limit_unlimited(ahead=True)

  osm = _osm(120, 145)
  assert not osm.get_speed_limit_unlimited()
  assert osm.get_speed_limit_unlimited(ahead=True)


def test_osm_unlimited_requires_matching_direction():
  osm = _osm(145, 145)
  osm._native_direction_valid = lambda: False
  assert not osm.get_speed_limit_unlimited()
  assert not osm.get_speed_limit_unlimited(ahead=True)
