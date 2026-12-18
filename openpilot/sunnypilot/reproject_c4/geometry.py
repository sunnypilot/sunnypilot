"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

import numpy as np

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
