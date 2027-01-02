"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

import numpy as np

from openpilot.common.transformations.camera import _os_fisheye
from openpilot.common.transformations.transformations import axis_angle_to_rot

# Rays are in camera axes: x right, y down, z forward. The dict keys are shared with sunnypilot/tinygrad's build scripts.
# pinhole: r = f * x * (1 + k1 * x^2), x = tan(theta)
# fisheye: r = f * theta * (1 + k1 * theta^2 + k2 * theta^4 + k3 * theta^6), a straight line past tc, the widest measured angle
AR_OX_NARROW = {"f": 2600.85, "cx": 964.0, "cy": 604.0, "k1": -0.36400}

# camera.py's comma 4 narrow is from an early test unit; these are measured on production comma 4s. The wide is the 3X's
# wide lens scaled to the comma 4's pixel size.
OS_WIDE = {"f": 447.502, "cx": 672.0, "cy": 380.0, "k": (-0.014942, -0.0023814, -0.00064424), "tc": 1.548}
OS_NARROW = {"f": 1156.5, "cx": 672.0, "cy": 380.0, "k1": -0.030}

# fleet median 3X wide: per-unit rotations are measured against this lens, so only use them together
AR_OX_WIDE_POP = {"f": 597.732, "cx": 963.936, "cy": 603.959, "k": (-0.011968, 0.024043, -0.0091132), "tc": 1.51354}

# a real comma 4 wide fades out at ~91-95 deg off axis: rays further off the 3X wide's axis are left empty
WIDE_MIN_Z = np.cos(np.radians(92.0))

C4_CAM = (_os_fisheye.width, _os_fisheye.height)
FEATHER_PX = 50  # in comma 4 narrow px
UV_FILL = 128  # neutral chroma: pixels no 3X lens sees come out black

def calib_from_rotvec(rotvec):
  return {"wide": AR_OX_WIDE_POP, "narrow": AR_OX_NARROW, "rotvec": tuple(float(v) for v in rotvec)}

def _fisheye_radius(theta, lens):
  k1, k2, k3 = lens["k"]
  tc = lens["tc"]

  def polynomial(t):
    return t * (1 + k1 * t**2 + k2 * t**4 + k3 * t**6)

  past_measured = polynomial(tc) + _fisheye_slope(tc, lens) * (theta - tc)
  return np.where(theta <= tc, polynomial(theta), past_measured)

def _fisheye_slope(theta, lens):
  k1, k2, k3 = lens["k"]
  theta = np.minimum(theta, lens["tc"])
  return 1 + 3 * k1 * theta**2 + 5 * k2 * theta**4 + 7 * k3 * theta**6

def fisheye_rays_from_pixels(px, lens):
  px = np.asarray(px, dtype=np.float64)
  dx, dy = px[..., 0] - lens["cx"], px[..., 1] - lens["cy"]
  r = np.hypot(dx, dy)
  target = r / lens["f"]
  theta = target
  for _ in range(4):
    theta = theta - (_fisheye_radius(theta, lens) - target) / _fisheye_slope(theta, lens)
  sin_theta = np.sin(theta)
  r_safe = np.where(r > 0, r, 1)
  return np.stack([sin_theta * dx / r_safe, sin_theta * dy / r_safe, np.cos(theta)], -1)

def pinhole_rays_from_pixels(px, lens):
  # valid inside the frame: far past it, beyond where the barrel distortion folds back, Newton lands on a wrong ray
  px = np.asarray(px, dtype=np.float64)
  k1 = lens["k1"]
  x_distorted, y_distorted = (px[..., 0] - lens["cx"]) / lens["f"], (px[..., 1] - lens["cy"]) / lens["f"]
  r_distorted = np.hypot(x_distorted, y_distorted)
  r = r_distorted
  for _ in range(4):
    r = r - (r * (1 + k1 * r * r) - r_distorted) / (1 + 3 * k1 * r * r)
  scale = r / np.where(r_distorted > 0, r_distorted, 1)
  rays = np.stack([x_distorted * scale, y_distorted * scale, np.ones(px.shape[:-1])], -1)
  return rays / np.linalg.norm(rays, axis=-1, keepdims=True)

def fisheye_pixels_from_rays(rays, lens):
  rays = np.asarray(rays, dtype=np.float64)
  off_axis = np.hypot(rays[..., 0], rays[..., 1])
  theta = np.arctan2(off_axis, rays[..., 2])
  r = lens["f"] * _fisheye_radius(theta, lens)
  off_axis_safe = np.where(off_axis > 0, off_axis, 1)
  return np.stack([lens["cx"] + r * rays[..., 0] / off_axis_safe, lens["cy"] + r * rays[..., 1] / off_axis_safe], -1)

def pinhole_pixels_from_rays(rays, lens):
  # the caller keeps rays with z > 0 inside the fold (~44 deg off axis on the 3X narrow): others land on other rays' pixels
  rays = np.asarray(rays, dtype=np.float64)
  x, y = rays[..., 0] / rays[..., 2], rays[..., 1] / rays[..., 2]
  distortion = 1 + lens["k1"] * (x * x + y * y)
  return np.stack([lens["cx"] + lens["f"] * x * distortion, lens["cy"] + lens["f"] * y * distortion], -1)

def rot_from_rotvec(rotvec):
  angle = np.linalg.norm(rotvec)
  return axis_angle_to_rot(np.asarray(rotvec) / (angle or 1), angle)  # same as Rodrigues' formula within 1e-16

# compile_reproject_tables.py builds the stage's tables with this same math in tinygrad: change both together
def sample_points(out_cam, px, scale, calib):
  # 3X px times scale (0.5 for the chroma planes), (-1, -1) where the 3X lens can't see; off-frame px are left for nv12_index
  if out_cam == "wide":
    rays = fisheye_rays_from_pixels(px, OS_WIDE)
  elif out_cam == "narrow":
    rays = pinhole_rays_from_pixels(px, OS_NARROW)
  else:
    raise ValueError(f"out_cam must be 'wide' or 'narrow', not {out_cam!r}")
  # both comma 4 outputs are in the 3X narrow's axes: the unit's rotation turns their rays into the 3X wide's
  rays_in_wide = rays @ rot_from_rotvec(calib["rotvec"]).T
  wide_xy = fisheye_pixels_from_rays(rays_in_wide, calib["wide"]) * scale
  wide_xy[rays_in_wide[..., 2] < WIDE_MIN_Z] = -1
  # past the 3X narrow's fold (~44 deg) rays land on other rays' pixels
  narrow_xy = pinhole_pixels_from_rays(rays, calib["narrow"]) * scale
  z = rays[..., 2]
  narrow_xy[(z <= 0) | (z**2 + 3 * calib["narrow"]["k1"] * (rays[..., 0]**2 + rays[..., 1]**2) <= 0)] = -1
  return wide_xy, narrow_xy

def sample_grid(out_cam, w, h, scale, calib):
  xs, ys = np.meshgrid((np.arange(w) + 0.5) / scale, (np.arange(h) + 0.5) / scale)
  return sample_points(out_cam, np.stack([xs, ys], -1), scale, calib)

def nv12_index(xy, src_w, src_h, stride, uv_offset, chroma):
  # offsets of the nearest pixels (the U byte for chroma) and whether each is in frame: invalid ones are clamped in, so callers gather then mask
  xy = np.clip(np.nan_to_num(xy, nan=-1.0), -1e6, 1e6)  # rays near 90 deg off a pinhole's axis land enormously far out
  x = np.round(xy[..., 0] - 0.5).astype(np.int64)  # pixel i's center is at i + 0.5
  y = np.round(xy[..., 1] - 0.5).astype(np.int64)
  w, h = (src_w // 2, src_h // 2) if chroma else (src_w, src_h)
  valid = (x >= 0) & (x < w) & (y >= 0) & (y < h)
  x = np.clip(x, 0, w - 1)
  y = np.clip(y, 0, h - 1)
  idx = (uv_offset + y * stride + 2 * x) if chroma else (y * stride + x)
  return idx, valid
