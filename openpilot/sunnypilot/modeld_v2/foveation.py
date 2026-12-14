"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import functools
import math

import numpy as np

# taller than the stock 512x256 slot: the comma 4 sensors need the rows; 24.6 ms encoder on the comma 3x bench against 16.1 stock
WIDTH, HEIGHT = 512, 352
STOCK = {"road": (910.0, 256.0, 47.6), "wide": (455.0, 256.0, 0.5 * (256 + 47.6))}
# (side, up, down) at the middle of each edge: the comma 4's OS04C10, 93% of its road frame and 85% of its wide sampled, squish under 2.35
EDGE_DEGREES = {
  "road": {1344: (29.0, 16.0, 16.0), 1928: (18.0, 12.0, 12.0)},
  "wide": {1344: (54.0, 36.0, 34.0), 1928: (54.0, 36.0, 34.0)},
}
# how much each axis grows with the other's offset: 1 radial (shapes kept), 0 separable (edges filled, side objects squished)
COUPLING = {
  "road": {1344: 0.75, 1928: 0.0},
  "wide": {1344: 0.75, 1928: 0.5},
}
CAMERAS = ("road", "wide")


def _growth(edge_degrees: float, focal: float, offset: float) -> float:
  return (math.tan(math.radians(edge_degrees)) * focal / offset - 1.0) * (WIDTH / 2 / offset) ** 2


@functools.cache
def layout(camera: str, sensor_width: int) -> tuple[float, float, float]:
  focal = STOCK[camera][0]
  side, up, down = EDGE_DEGREES[camera][sensor_width]
  low, high = 1.0, HEIGHT - 2.0
  for _ in range(60):
    horizon_row = (low + high) / 2
    if _growth(up, focal, horizon_row) > _growth(down, focal, HEIGHT - 1 - horizon_row):
      low = horizon_row
    else:
      high = horizon_row
  horizontal_growth, vertical_growth = _growth(side, focal, WIDTH / 2), _growth(up, focal, horizon_row)
  assert min(horizontal_growth, vertical_growth) >= 0.0, "every edge must reach at least the stock crop's angle"
  return horizon_row, horizontal_growth, vertical_growth


def virtual_grid(camera: str, sensor_width: int) -> np.ndarray:
  _, center_x, center_y = STOCK[camera]
  horizon_row, horizontal_growth, vertical_growth = layout(camera, sensor_width)
  rows, columns = np.meshgrid(np.arange(HEIGHT, dtype=np.float64) - horizon_row, np.arange(WIDTH, dtype=np.float64) - WIDTH / 2, indexing="ij")
  column_share, row_share, coupling = (columns / (WIDTH / 2)) ** 2, (rows / (WIDTH / 2)) ** 2, COUPLING[camera][sensor_width]
  virtual_x = center_x + columns * (1.0 + horizontal_growth * (column_share + coupling * row_share))
  virtual_y = center_y + rows * (1.0 + vertical_growth * (row_share + coupling * column_share))
  return np.stack((virtual_x, virtual_y, np.ones_like(columns)), -1).reshape(-1, 3)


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
