"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import json
import platform
import time

from openpilot.common.params import Params
from openpilot.sunnypilot.mapd.live_map_data.base_map_data import BaseMapData
from openpilot.sunnypilot.mapd.live_map_data.corridor import (
  MAX_POSITION_DISTANCE_M, ROAD_GEOMETRY_BEHIND_M, closest_progress, first_reversal_progress, road_geometry_window,
)
from openpilot.sunnypilot.navd.helpers import Coordinate
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import SPEED_LIMIT_EQUAL_TOLERANCE
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.unlimited import is_unlimited_map_limit

SPEED_LIMIT_AHEAD_CACHE_HOLD_S = 3.0
# Keep the boundary lookup inside the road geometry window behind the car.
SPEED_LIMIT_HANDOFF_MAX_DISTANCE_M = ROAD_GEOMETRY_BEHIND_M
BOUNDARY_POINT_TOLERANCE_M = 0.5


class OsmMapData(BaseMapData):
  def __init__(self):
    super().__init__()
    self.native_geometry = []
    self.mem_params = Params("/dev/shm/params") if platform.system() != "Darwin" else self.params
    self._reset_speed_limit_handoff()

  def update_location(self) -> None:
    location = self.sm['gpsLocationSP']
    self.localizer_valid = self.sm.valid['gpsLocationSP'] and location.hasFix

    if self.localizer_valid:
      self.last_bearing = location.bearingDeg
      self.last_position = Coordinate(location.latitude, location.longitude)

    if self.last_position is None:
      self._reset_speed_limit_handoff()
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

    self._update_speed_limit_handoff()

  def _reset_speed_limit_handoff(self) -> None:
    self._handoff_limit = 0.
    self._handoff_old_current = 0.
    self._handoff_boundary = None
    self._last_ahead_limit = 0.
    self._last_ahead_boundary = None
    self._last_ahead_current = 0.
    self._last_ahead_seen = 0.
    self._consumed_ahead = None

  def _end_speed_limit_handoff(self, consume: bool = False) -> None:
    if consume and self._handoff_limit > 0. and self._handoff_boundary is not None:
      self._consumed_ahead = (self._handoff_limit, *self._handoff_boundary)
    else:
      self._consumed_ahead = None
    self._handoff_limit = 0.
    self._handoff_old_current = 0.
    self._handoff_boundary = None
    self._last_ahead_limit = 0.
    self._last_ahead_boundary = None
    self._last_ahead_current = 0.
    self._last_ahead_seen = 0.

  @staticmethod
  def _next_speed_limit_section(params) -> dict:
    section = params.get("NextMapSpeedLimit")
    return section if isinstance(section, dict) else {}

  @staticmethod
  def _next_speed_limit_boundary(section: dict) -> tuple[float, tuple[float, float] | None]:
    next_limit = float(section.get('speedlimit', 0.0) or 0.0)
    latitude = section.get('latitude')
    longitude = section.get('longitude')
    boundary = None if latitude is None or longitude is None else (float(latitude), float(longitude))
    return next_limit, boundary

  def _boundary_progress(self, boundary: tuple[float, float]) -> tuple[float, float, float]:
    position = [self.last_position.latitude, self.last_position.longitude]
    progress, _ = closest_progress(self.native_geometry, position, heading=self.last_bearing)
    boundary_progress, lateral = closest_progress(self.native_geometry, list(boundary))
    return progress, boundary_progress, lateral

  def _distance_past_boundary(self) -> float | None:
    if self._handoff_boundary is None:
      return None
    progress, boundary_progress, lateral = self._boundary_progress(self._handoff_boundary)
    if (lateral > MAX_POSITION_DISTANCE_M or
        (boundary_progress <= 0. and lateral > BOUNDARY_POINT_TOLERANCE_M)):
      return None
    return max(0., progress - boundary_progress)

  def _get_handoff_candidate(self, raw_current: float, now: float) -> tuple[float, tuple[float, float] | None]:
    if self._last_ahead_limit > 0. and abs(raw_current - self._last_ahead_current) > SPEED_LIMIT_EQUAL_TOLERANCE:
      self._last_ahead_limit = 0.
      self._last_ahead_boundary = None
      self._consumed_ahead = None

    section = self._next_speed_limit_section(self.mem_params)
    next_limit, boundary = self._next_speed_limit_boundary(section)
    if next_limit > 0. and boundary is not None:
      self._last_ahead_limit = next_limit
      self._last_ahead_boundary = boundary
      self._last_ahead_current = raw_current
      self._last_ahead_seen = now
      return next_limit, boundary
    if (self._last_ahead_limit > 0. and self._last_ahead_boundary is not None and
        now - self._last_ahead_seen <= SPEED_LIMIT_AHEAD_CACHE_HOLD_S and
        abs(raw_current - self._last_ahead_current) <= SPEED_LIMIT_EQUAL_TOLERANCE):
      # The upcoming report can disappear in the same update that promotes the
      # current limit. Use the last valid boundary briefly to cover that race.
      return self._last_ahead_limit, self._last_ahead_boundary
    return 0., None

  def _try_start_speed_limit_handoff(self, raw_current: float, now: float) -> None:
    candidate_limit, candidate_boundary = self._get_handoff_candidate(raw_current, now)
    if candidate_limit <= 0. or candidate_boundary is None or raw_current <= 0.:
      return
    if abs(candidate_limit - raw_current) <= SPEED_LIMIT_EQUAL_TOLERANCE:
      return

    candidate = (candidate_limit, *candidate_boundary)
    if self._consumed_ahead is not None:
      if candidate == self._consumed_ahead:
        return
      self._consumed_ahead = None

    progress, boundary_progress, lateral = self._boundary_progress(candidate_boundary)
    within_geometry = boundary_progress > 0. or lateral <= BOUNDARY_POINT_TOLERANCE_M
    if (within_geometry and lateral <= MAX_POSITION_DISTANCE_M and boundary_progress <= progress and
        progress - boundary_progress <= SPEED_LIMIT_HANDOFF_MAX_DISTANCE_M and
        progress < first_reversal_progress(self.native_geometry, boundary_progress)):
      self._handoff_limit = candidate_limit
      self._handoff_old_current = raw_current
      self._handoff_boundary = candidate_boundary

  def _update_speed_limit_handoff(self) -> None:
    """Keep the crossed speed limit while mapd's current way catches up.

    mapd sticks to the previous way for a fixed distance after a boundary,
    while it already reports the new way as NextMapSpeedLimit. Once the
    boundary is behind us, promote that upcoming limit until MapSpeedLimit
    updates so liveMapDataSP does not briefly revert to the old limit. The
    hold ends by distance past the boundary, not wall time, so it also covers
    slow traffic that sits within mapd's catch-up distance for a while.
    """
    now = time.monotonic()
    if not self._native_direction_valid():
      self._reset_speed_limit_handoff()
      return

    raw_current = float(self.mem_params.get("MapSpeedLimit") or 0.0)
    if self._handoff_limit > 0.:
      current_changed = raw_current > 0. and abs(raw_current - self._handoff_old_current) > SPEED_LIMIT_EQUAL_TOLERANCE
      if raw_current <= 0. or current_changed:
        self._end_speed_limit_handoff(consume=False)
      else:
        distance_past = self._distance_past_boundary()
        if distance_past is None or distance_past > SPEED_LIMIT_HANDOFF_MAX_DISTANCE_M:
          self._end_speed_limit_handoff(consume=True)
      return

    self._try_start_speed_limit_handoff(raw_current, now)

  def _handoff_speed_limit(self, raw_current: float) -> float:
    if (self._handoff_limit > 0. and raw_current > 0. and
        abs(raw_current - self._handoff_old_current) <= SPEED_LIMIT_EQUAL_TOLERANCE):
      return self._handoff_limit
    return raw_current

  def _native_direction_valid(self) -> bool:
    if not self.native_geometry or self.last_position is None or self.last_bearing is None:
      return False
    _, lateral = closest_progress(
      self.native_geometry, [self.last_position.latitude, self.last_position.longitude], heading=self.last_bearing,
    )
    return lateral <= MAX_POSITION_DISTANCE_M

  def get_current_speed_limit(self) -> float:
    if not self._native_direction_valid():
      return 0.0
    raw_current = float(self.mem_params.get("MapSpeedLimit") or 0.0)
    return self._handoff_speed_limit(raw_current)

  def get_speed_limit_unlimited(self, ahead: bool = False) -> bool:
    if not self._native_direction_valid():
      return False
    if ahead:
      next_limit, _ = self._next_speed_limit_boundary(self._next_speed_limit_section(self.mem_params))
      return is_unlimited_map_limit(next_limit)
    raw_current = float(self.mem_params.get("MapSpeedLimit") or 0.0)
    return is_unlimited_map_limit(self._handoff_speed_limit(raw_current))

  def get_current_road_name(self) -> str:
    return str(self.mem_params.get("RoadName") or "")

  def get_next_speed_limit_and_distance(self) -> tuple[float, float]:
    if not self._native_direction_valid():
      return 0.0, 0.0
    next_speed_limit_section = self._next_speed_limit_section(self.mem_params)
    next_speed_limit, next_speed_limit_boundary = self._next_speed_limit_boundary(next_speed_limit_section)
    next_speed_limit_distance = 0.0

    if next_speed_limit_boundary is not None:
      position = [self.last_position.latitude, self.last_position.longitude]
      progress, _ = closest_progress(self.native_geometry, position, heading=self.last_bearing)
      boundary, lateral = closest_progress(
        self.native_geometry, list(next_speed_limit_boundary), minimum_progress=progress,
      )
      if (lateral > MAX_POSITION_DISTANCE_M or boundary <= progress or
          boundary >= first_reversal_progress(self.native_geometry, progress)):
        return 0.0, 0.0
      next_speed_limit_distance = boundary - progress

    return next_speed_limit, next_speed_limit_distance
