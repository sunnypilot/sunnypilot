"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import json
import platform

from openpilot.common.params import Params
from openpilot.sunnypilot.mapd.live_map_data.base_map_data import BaseMapData
from openpilot.sunnypilot.mapd.live_map_data.corridor import (
  MAX_POSITION_DISTANCE_M, closest_progress, first_reversal_progress, road_geometry_window,
)
from openpilot.sunnypilot.navd.helpers import Coordinate
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.unlimited import is_unlimited_map_limit


class OsmMapData(BaseMapData):
  def __init__(self):
    super().__init__()
    self.native_geometry = []
    self.mem_params = Params("/dev/shm/params") if platform.system() != "Darwin" else self.params

  def update_location(self) -> None:
    location = self.sm['gpsLocationSP']
    self.localizer_valid = self.sm.valid['gpsLocationSP'] and location.hasFix

    if self.localizer_valid:
      self.last_bearing = location.bearingDeg
      self.last_position = Coordinate(location.latitude, location.longitude)

    if self.last_position is None:
      return

    params = {
      "latitude": self.last_position.latitude,
      "longitude": self.last_position.longitude,
    }

    if self.last_bearing is not None:
      params['bearing'] = self.last_bearing

    # mapd reads its position from the memory params as JSON, so write it for the mapd binary.
    # LastGPSPosition is registered as BYTES (ubloxd owns the persistent copy for pigeond),
    # so the JSON payload has to be encoded here.
    self.mem_params.put("LastGPSPosition", json.dumps(params).encode(), block=True)

    # Use ordered native road geometry to reject the opposite carriageway.
    self.native_geometry = []
    try:
      try:
        with open("/dev/shm/params/d/MapRoadGeometry") as f:
          road_points = json.load(f)
      except FileNotFoundError:
        with open("/dev/shm/params/d/MapCurvatures") as f:
          road_points = json.load(f)
      if road_points:
        geometry = [[pt["latitude"], pt["longitude"]] for pt in road_points]
        self.native_geometry = road_geometry_window(
          geometry, [self.last_position.latitude, self.last_position.longitude], self.last_bearing,
        )
    except (OSError, ValueError, KeyError, TypeError):
      pass

  def _native_direction_valid(self) -> bool:
    if not self.native_geometry or self.last_position is None or self.last_bearing is None:
      return False
    _, lateral = closest_progress(
      self.native_geometry, [self.last_position.latitude, self.last_position.longitude], heading=self.last_bearing,
    )
    return lateral <= MAX_POSITION_DISTANCE_M

  def get_current_speed_limit(self) -> float:
    return float(self.mem_params.get("MapSpeedLimit") or 0.0) if self._native_direction_valid() else 0.0

  def get_speed_limit_unlimited(self, ahead: bool = False) -> bool:
    if not self._native_direction_valid():
      return False
    if ahead:
      next_limit = self.mem_params.get("NextMapSpeedLimit") or {}
      return is_unlimited_map_limit(next_limit.get('speedlimit', 0.0))
    return is_unlimited_map_limit(float(self.mem_params.get("MapSpeedLimit") or 0.0))

  def get_current_road_name(self) -> str:
    return str(self.mem_params.get("RoadName") or "")

  def get_next_speed_limit_and_distance(self) -> tuple[float, float]:
    if not self._native_direction_valid():
      return 0.0, 0.0
    next_speed_limit_section_str = self.mem_params.get("NextMapSpeedLimit")
    next_speed_limit_section = next_speed_limit_section_str if next_speed_limit_section_str else {}
    next_speed_limit = next_speed_limit_section.get('speedlimit', 0.0)
    next_speed_limit_latitude = next_speed_limit_section.get('latitude')
    next_speed_limit_longitude = next_speed_limit_section.get('longitude')
    next_speed_limit_distance = 0.0

    if next_speed_limit_latitude is not None and next_speed_limit_longitude is not None:
      position = [self.last_position.latitude, self.last_position.longitude]
      progress, _ = closest_progress(self.native_geometry, position, heading=self.last_bearing)
      boundary, lateral = closest_progress(
        self.native_geometry, [next_speed_limit_latitude, next_speed_limit_longitude], minimum_progress=progress,
      )
      if (lateral > MAX_POSITION_DISTANCE_M or boundary <= progress or
          boundary >= first_reversal_progress(self.native_geometry, progress)):
        return 0.0, 0.0
      next_speed_limit_distance = boundary - progress

    return next_speed_limit, next_speed_limit_distance
