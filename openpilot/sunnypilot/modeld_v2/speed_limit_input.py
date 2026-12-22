"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import numpy as np

HIGHEST_PLAUSIBLE_LIMIT = 45.
LIMIT_SCALE = 30.
MAX_TRACKS, TRACK_FIELDS = 32, 5
TRACK_FARTHEST_METERS, TRACK_LATERAL_METERS = 150., 15.
DISTANCE_SCALE, LATERAL_SCALE, SPEED_SCALE = 100., 10., 30.
ROAD_CONTEXT_WIDTH = 2 + MAX_TRACKS * TRACK_FIELDS


def pack_road_context(limit_F, distance_FN, lateral_FN, speed_FN, accel_FN) -> np.ndarray:
  limit_F = np.asarray(limit_F, np.float32).reshape(-1)
  frames = len(limit_F)
  distance_FN, lateral_FN, speed_FN, accel_FN = (np.asarray(values, np.float32).reshape(frames, -1) for values in (distance_FN, lateral_FN, speed_FN, accel_FN))
  packed_FW = np.zeros((frames, ROAD_CONTEXT_WIDTH), np.float32)
  limit_known_F = np.isfinite(limit_F) & (limit_F > 0.) & (limit_F < HIGHEST_PLAUSIBLE_LIMIT)
  packed_FW[:, 0] = np.where(limit_known_F, limit_F, 0.) / LIMIT_SCALE
  packed_FW[:, 1] = limit_known_F
  with np.errstate(invalid='ignore'):
    finite_FN = np.isfinite(distance_FN) & np.isfinite(lateral_FN) & np.isfinite(speed_FN)
    usable_FN = finite_FN & (distance_FN > 0.) & (distance_FN < TRACK_FARTHEST_METERS) & (np.abs(lateral_FN) < TRACK_LATERAL_METERS)
  order_FK = np.argsort(np.where(usable_FN, distance_FN, np.inf), axis=1, kind='stable')[:, :MAX_TRACKS]
  kept_FK = np.take_along_axis(usable_FN, order_FK, 1)

  def sorted_field(values_FN, scale):
    return np.where(kept_FK, np.nan_to_num(np.take_along_axis(values_FN, order_FK, 1), nan=0., posinf=0., neginf=0.) / scale, 0.)

  tracks_FKC = np.stack([sorted_field(distance_FN, DISTANCE_SCALE), sorted_field(lateral_FN, LATERAL_SCALE), sorted_field(speed_FN, SPEED_SCALE),
                         sorted_field(accel_FN, 1.), kept_FK.astype(np.float32)], axis=-1)
  packed_FW[:, 2:2 + tracks_FKC.shape[1] * TRACK_FIELDS] = tracks_FKC.reshape(frames, -1)
  return packed_FW


def radar_points(radar_data):
  points = radar_data.points
  return ([point.dRel for point in points], [point.yRel for point in points], [point.vRel for point in points], [point.deprecated.aRel for point in points])


class SpeedLimitInput:
  def __init__(self, width: int = ROAD_CONTEXT_WIDTH):
    assert width in (1, ROAD_CONTEXT_WIDTH), f"speed_limit input width {width}: 1 (limit only) or {ROAD_CONTEXT_WIDTH} (road context)"
    self.width = width
    self.value = np.zeros(1 if width == 1 else (1, width), dtype=np.float32)

  def update(self, sm) -> np.ndarray:
    resolver = sm['longitudinalPlanSP'].speedLimit.resolver
    limit = resolver.speedLimit if sm.alive['longitudinalPlanSP'] and sm.valid['longitudinalPlanSP'] and resolver.speedLimitValid else 0.
    if self.width == 1:
      self.value[0] = limit if 0. < limit < HIGHEST_PLAUSIBLE_LIMIT else 0.
      return self.value
    radar_live = 'radarTracks' in sm.data and sm.alive['radarTracks'] and sm.valid['radarTracks']
    distance, lateral, speed, accel = radar_points(sm['radarTracks']) if radar_live else ([], [], [], [])
    self.value[:] = pack_road_context([limit], [distance], [lateral], [speed], [accel])
    return self.value
