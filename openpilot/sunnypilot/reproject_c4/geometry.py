"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.

Lens models for the comma 3X and comma 4 cameras, and turning a rotation vector into a rotation matrix.
"""

import numpy as np


# A lens maps a ray (a direction from the camera) to a pixel. A ray at angle theta off the lens's axis lands r px from
# the image center (cx, cy), where f is the focal length in px and the k's are the lens's distortion:
#   pinhole (narrows): r = f * x * (1 + k1 * x^2), x = tan(theta)
#   fisheye (wides):   r = f * theta * (1 + k1 * theta^2 + k2 * theta^4 + k3 * theta^6), carried on in a straight line past
#                      tc, the widest angle (rad) the lens was measured to
# Rays are in the camera's own axes: x->right, y->down, z->forward. As in camera.py, AR_OX is the 3X's cameras (AR0231 /
# OX03C10 sensors) and OS the comma 4's (OS04C10).
AR_OX_NARROW = {"f": 2600.85, "cx": 964.0, "cy": 604.0, "k1": -0.36400}  # board-calibrated

# the lenses a real comma 4 has (camera.py's narrow is from an early test unit). The wide is the 3X's wide lens: one 3X's
# board calibration scaled to the comma 4's pixel size. The narrow is measured on comma 4s.
OS_WIDE = {"f": 447.502, "cx": 672.0, "cy": 380.0, "k": (-0.014942, -0.0023814, -0.00064424), "tc": 1.548}
OS_NARROW = {"f": 1156.5, "cx": 672.0, "cy": 380.0, "k1": -0.030}

# the fleet median (POP, population) 3X wide, not a board calibration like OS_WIDE's: each unit's rotation is measured
# against this lens, and moving a lens's center slightly looks like turning the camera slightly, so the two only line up
# when used together
AR_OX_WIDE_POP = {"f": 597.732, "cx": 963.936, "cy": 603.959, "k": (-0.011968, 0.024043, -0.0091132), "tc": 1.51354}

def _fisheye_radius(theta, lens):
  """r / f for rays theta rad off the fisheye's axis."""
  k1, k2, k3 = lens["k"]
  tc = lens["tc"]

  def polynomial(t):
    return t * (1 + k1 * t**2 + k2 * t**4 + k3 * t**6)

  past_measured = polynomial(tc) + _fisheye_slope(tc, lens) * (theta - tc)
  return np.where(theta <= tc, polynomial(theta), past_measured)

def _fisheye_slope(theta, lens):
  """How fast _fisheye_radius grows with theta (its derivative); constant past tc, where it is a straight line."""
  k1, k2, k3 = lens["k"]
  theta = np.minimum(theta, lens["tc"])
  return 1 + 3 * k1 * theta**2 + 5 * k2 * theta**4 + 7 * k3 * theta**6

def fisheye_rays_from_pixels(px, lens):
  """Unit rays (..., 3) for pixel coordinates px (..., 2) in a fisheye image (valid inside its frame and a margin around it)."""
  px = np.asarray(px, dtype=np.float64)
  dx, dy = px[..., 0] - lens["cx"], px[..., 1] - lens["cy"]
  r = np.hypot(dx, dy)
  target = r / lens["f"]
  # the radius formula can't be solved for theta directly: Newton's method from theta = target is converged by the third step
  theta = target
  for _ in range(4):
    theta = theta - (_fisheye_radius(theta, lens) - target) / _fisheye_slope(theta, lens)
  sin_theta = np.sin(theta)
  r_safe = np.where(r > 0, r, 1)  # the center pixel's ray is straight ahead (sin_theta = 0) whatever the direction
  return np.stack([sin_theta * dx / r_safe, sin_theta * dy / r_safe, np.cos(theta)], -1)

def pinhole_rays_from_pixels(px, lens):
  """Unit rays (..., 3) for pixel coordinates px (..., 2) in a pinhole image (valid inside its frame and a margin around it)."""
  px = np.asarray(px, dtype=np.float64)
  k1 = lens["k1"]
  x_distorted, y_distorted = (px[..., 0] - lens["cx"]) / lens["f"], (px[..., 1] - lens["cy"]) / lens["f"]
  r_distorted = np.hypot(x_distorted, y_distorted)
  # undo the distortion, solving r * (1 + k1 * r^2) = r_distorted for r: Newton's method is converged by the third step
  r = r_distorted
  for _ in range(4):
    r = r - (r * (1 + k1 * r * r) - r_distorted) / (1 + 3 * k1 * r * r)
  scale = r / np.where(r_distorted > 0, r_distorted, 1)  # the center pixel has r = 0 and x = y = 0, so its ray is straight ahead
  rays = np.stack([x_distorted * scale, y_distorted * scale, np.ones(px.shape[:-1])], -1)
  return rays / np.linalg.norm(rays, axis=-1, keepdims=True)

def fisheye_pixels_from_rays(rays, lens):
  """Pixel coordinates (..., 2) where rays (..., 3) land in a fisheye image; always a pixel: the caller checks it is in frame."""
  rays = np.asarray(rays, dtype=np.float64)
  off_axis = np.hypot(rays[..., 0], rays[..., 1])
  theta = np.arctan2(off_axis, rays[..., 2])
  r = lens["f"] * _fisheye_radius(theta, lens)
  off_axis_safe = np.where(off_axis > 0, off_axis, 1)
  return np.stack([lens["cx"] + r * rays[..., 0] / off_axis_safe, lens["cy"] + r * rays[..., 1] / off_axis_safe], -1)

def pinhole_pixels_from_rays(rays, lens):
  """Pixel coordinates (..., 2) where rays (..., 3) land in a pinhole image. Only meaningful for rays the lens can see: behind
  the camera, or past where barrel distortion turns back (~44 deg off axis on the 3X narrow), they land on other rays' pixels."""
  rays = np.asarray(rays, dtype=np.float64)
  x, y = rays[..., 0] / rays[..., 2], rays[..., 1] / rays[..., 2]
  distortion = 1 + lens["k1"] * (x * x + y * y)
  return np.stack([lens["cx"] + lens["f"] * x * distortion, lens["cy"] + lens["f"] * y * distortion], -1)

def rot_from_rotvec(rotvec):
  """The 3x3 rotation matrix for one rotation vector (3,): a turn of |rotvec| rad about its direction (Rodrigues' formula)."""
  rotvec = np.asarray(rotvec, dtype=np.float64)
  angle = np.linalg.norm(rotvec)
  if angle == 0:
    return np.eye(3)
  x, y, z = rotvec / angle
  cross = np.array([[0, -z, y], [z, 0, -x], [-y, x, 0]])  # cross @ v is the cross product of the axis with v
  return np.eye(3) + np.sin(angle) * cross + (1 - np.cos(angle)) * (cross @ cross)
