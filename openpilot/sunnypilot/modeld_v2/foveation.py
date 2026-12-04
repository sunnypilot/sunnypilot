"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math

import numpy as np

WIDTH, HEIGHT = 512, 256
HORIZON_ROW = {"road": 90, "wide": 150}
STOCK = {"road": (910.0, 256.0, 47.6), "wide": (455.0, 256.0, 0.5 * (256 + 47.6))}
EDGE_DEGREES = {"road": (18.0, 11.0, 12.8), "wide": (50.0, 39.0, 13.0)}
CAMERAS = ("road", "wide")


def _stretch(offsets: np.ndarray, focal: float, edge_offset: float, edge_degrees: float) -> np.ndarray:
  growth = math.tan(math.radians(edge_degrees)) * focal / edge_offset - 1.0
  assert growth >= 0.0, "the edge angle must reach at least the stock crop's"
  return offsets * (1.0 + growth * (offsets / edge_offset) ** 2)


def virtual_axes(camera: str) -> tuple[np.ndarray, np.ndarray]:
  focal, center_x, center_y = STOCK[camera]
  horizontal, up, down = EDGE_DEGREES[camera]
  column = np.arange(WIDTH, dtype=np.float64) - WIDTH / 2
  horizon_row = HORIZON_ROW[camera]
  row = np.arange(HEIGHT, dtype=np.float64) - horizon_row
  virtual_x = center_x + _stretch(column, focal, WIDTH / 2, horizontal)
  virtual_y = center_y + np.where(row < 0, _stretch(row, focal, horizon_row, up), _stretch(row, focal, HEIGHT - 1 - horizon_row, down))
  return virtual_x, virtual_y


def virtual_grid(camera: str) -> np.ndarray:
  virtual_x, virtual_y = virtual_axes(camera)
  xs, ys = np.meshgrid(virtual_x, virtual_y)
  return np.stack((xs, ys, np.ones_like(xs)), -1).reshape(-1, 3)


def make_table_frame_prepare(nv12, model_w: int, model_h: int, grid: np.ndarray):
  from tinygrad import Context, Device, Tensor
  from examples.openpilot.compile_warp import frames_to_tensor

  cam_w, cam_h, stride, y_height, uv_height, _ = nv12
  uv_offset = stride * y_height
  grid_x, grid_y = (grid[:, axis].reshape(model_h, model_w).astype(np.float32) for axis in (0, 1))
  luma_x, luma_y = (Tensor(axis.reshape(-1), device=Device.DEFAULT).realize() for axis in (grid_x, grid_y))
  chroma_x, chroma_y = (Tensor(np.ascontiguousarray(axis[0::2, 0::2]).reshape(-1), device=Device.DEFAULT).realize() for axis in (grid_x, grid_y))

  def sample(source_flat, M_inv, x, y, source_shape, stride_pad, half_resolution):
    source_height, source_width = source_shape
    source_w = M_inv[2, 0] * x + M_inv[2, 1] * y + M_inv[2, 2]
    source_x = (M_inv[0, 0] * x + M_inv[0, 1] * y + M_inv[0, 2]) / source_w
    source_y = (M_inv[1, 0] * x + M_inv[1, 1] * y + M_inv[1, 2]) / source_w
    if half_resolution:
      source_x, source_y = source_x / 2, source_y / 2
    column = Tensor.round(source_x).clip(0, source_width - 1).cast('int')
    row = Tensor.round(source_y).clip(0, source_height - 1).cast('int')
    return source_flat[row * (source_width + stride_pad) + column]

  def frame_prepare(input_frame, M_inv):
    M_inv = M_inv.to(Device.DEFAULT).realize()
    uv = input_frame[uv_offset:uv_offset + uv_height * stride].reshape(uv_height, stride)
    with Context(SPLIT_REDUCEOP=0):
      y = sample(input_frame[:cam_h * stride], M_inv, luma_x, luma_y, (cam_h, cam_w), stride - cam_w, False).realize()
      u = sample(uv[:cam_h // 2, :cam_w:2].flatten(), M_inv, chroma_x, chroma_y, (cam_h // 2, cam_w // 2), 0, True).realize()
      v = sample(uv[:cam_h // 2, 1:cam_w:2].flatten(), M_inv, chroma_x, chroma_y, (cam_h // 2, cam_w // 2), 0, True).realize()
    return frames_to_tensor(y.cat(u).cat(v).reshape((model_h * 3 // 2, model_w)))
  return frame_prepare
