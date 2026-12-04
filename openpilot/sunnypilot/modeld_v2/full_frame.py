"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import numpy as np

from openpilot.common.transformations.camera import view_frame_from_device_frame
from openpilot.common.transformations.orientation import rot_from_euler

FULL_FRAME_SIZE = (1024, 512)
full_road_intrinsics = np.array([
  [869.714, 0.0, 512.0],
  [0.0, 769.011, 256.0],
  [0.0, 0.0, 1.0]])
full_wide_intrinsics = np.array([
  [324.0, 0.0, 512.0],
  [0.0, 286.484, 256.0],
  [0.0, 0.0, 1.0]])


def full_frame_intrinsics(wide: bool, output_size: tuple[int, int]) -> np.ndarray:
  scale = np.diag([output_size[0] / FULL_FRAME_SIZE[0], output_size[1] / FULL_FRAME_SIZE[1], 1.0])
  return scale @ (full_wide_intrinsics if wide else full_road_intrinsics)


def get_full_frame_warp_matrix(device_from_calib_euler: np.ndarray, camera_intrinsics: np.ndarray, wide: bool,
                               output_size: tuple[int, int] = FULL_FRAME_SIZE) -> np.ndarray:
  calib_from_full_frame = np.linalg.inv(full_frame_intrinsics(wide, output_size) @ view_frame_from_device_frame)
  camera_from_calib = camera_intrinsics @ view_frame_from_device_frame @ rot_from_euler(device_from_calib_euler)
  return (camera_from_calib @ calib_from_full_frame).astype(np.float32)
