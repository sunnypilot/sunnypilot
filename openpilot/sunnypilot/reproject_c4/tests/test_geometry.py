"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import numpy as np

from openpilot.common.test import OpenpilotTestCase
from openpilot.common.transformations.orientation import rot_from_euler
from openpilot.sunnypilot.reproject_c4.geometry import (AR_OX_NARROW, AR_OX_WIDE_POP, OS_NARROW, OS_WIDE, fisheye_pixels_from_rays,
                                                         fisheye_rays_from_pixels, pinhole_pixels_from_rays, pinhole_rays_from_pixels,
                                                         rot_from_rotvec)

FISHEYES = {"OS_WIDE": (OS_WIDE, (1344, 760)), "AR_OX_WIDE_POP": (AR_OX_WIDE_POP, (1928, 1208))}
PINHOLES = {"OS_NARROW": (OS_NARROW, (1344, 760)), "AR_OX_NARROW": (AR_OX_NARROW, (1928, 1208))}
LENS_TYPES = ((fisheye_rays_from_pixels, fisheye_pixels_from_rays, FISHEYES), (pinhole_rays_from_pixels, pinhole_pixels_from_rays, PINHOLES))


def frame_pixels(w, h, n=101):
  xs, ys = np.meshgrid(np.linspace(0, w, n), np.linspace(0, h, n))
  return np.stack([xs, ys], -1)


def off_axis(th):
  return np.stack([np.sin(th), np.zeros_like(th), np.cos(th)], -1)


class TestGeometry(OpenpilotTestCase):
  def test_lens_round_trip(self):
    # every lens out to its frame corners: each pixel's ray is a unit vector that lands back on the same pixel, so Newton has converged
    for rays_from_pixels, pixels_from_rays, lenses in LENS_TYPES:
      for name, (lens, wh) in lenses.items():
        with self.subTest(name):
          px = frame_pixels(*wh)
          rays = rays_from_pixels(px, lens)
          np.testing.assert_allclose(np.linalg.norm(rays, axis=-1), 1, atol=1e-12, rtol=0)
          np.testing.assert_allclose(pixels_from_rays(rays, lens), px, atol=1e-9, rtol=0)
          np.testing.assert_allclose(rays_from_pixels(np.array([lens["cx"], lens["cy"]]), lens), [0, 0, 1], atol=1e-15, rtol=0)

  def test_lens_shapes(self):
    # with no distortion the lenses are the textbook ones: r = f * theta for a fisheye, r = f * tan(theta) for a pinhole
    th = np.radians(np.linspace(0, 80, 9))
    plain = {"f": 500.0, "cx": 10.0, "cy": 20.0}
    np.testing.assert_allclose(fisheye_pixels_from_rays(off_axis(th), plain | {"k": (0, 0, 0), "tc": 3.0})[:, 0], 10 + 500 * th)
    np.testing.assert_allclose(pinhole_pixels_from_rays(off_axis(th), plain | {"k1": 0.0})[:, 0], 10 + 500 * np.tan(th))

    # with distortion they follow the formulas at the top of geometry.py
    k = (-0.02, 0.01, -0.003)
    fisheye_r = 500 * th * (1 + k[0] * th**2 + k[1] * th**4 + k[2] * th**6)
    np.testing.assert_allclose(fisheye_pixels_from_rays(off_axis(th), plain | {"k": k, "tc": 3.0}), np.stack([10 + fisheye_r, 20 + 0 * th], -1))
    th = th[th <= np.radians(60)]  # inside where this barrel distortion folds back (73 deg)
    x = np.tan(th)
    np.testing.assert_allclose(pinhole_pixels_from_rays(off_axis(th), plain | {"k1": -0.03}), np.stack([10 + 500 * x * (1 - 0.03 * x**2), 20 + 0 * th], -1))

    # past tc the fisheye carries on in a straight line from where its polynomial ends, at the polynomial's slope there
    for name, (lens, _) in FISHEYES.items():
      with self.subTest(name):
        h = 1e-6
        r = fisheye_pixels_from_rays(off_axis(lens["tc"] + np.array([-h, 0, h, 0.1])), lens)[:, 0] - lens["cx"]
        slope = (r[1] - r[0]) / h
        self.assertAlmostEqual((r[2] - r[1]) / h / slope, 1, places=4)
        self.assertAlmostEqual((r[3] - r[1]) / 0.1 / slope, 1, places=4)

    # a ray lands in the same direction from the image center as it points away from the axis, whichever way that is
    rng = np.random.default_rng(0)
    azimuth = rng.uniform(-np.pi, np.pi, 1000)
    for pixels_from_rays, max_angle, lenses in ((fisheye_pixels_from_rays, 100, FISHEYES), (pinhole_pixels_from_rays, 30, PINHOLES)):
      theta = np.radians(rng.uniform(1, max_angle, 1000))
      rays = np.stack([np.sin(theta) * np.cos(azimuth), np.sin(theta) * np.sin(azimuth), np.cos(theta)], -1)
      for name, (lens, _) in lenses.items():
        with self.subTest(name):
          offset = pixels_from_rays(rays, lens) - [lens["cx"], lens["cy"]]
          direction = offset / np.linalg.norm(offset, axis=-1, keepdims=True)
          np.testing.assert_allclose(direction, np.stack([np.cos(azimuth), np.sin(azimuth)], -1), atol=1e-12, rtol=0)

  def test_fisheye_keeps_spreading_out(self):
    # further off axis always lands further out, past the wides' frame corners (~109 deg comma 4, ~117 deg 3X), so no two
    # directions share a pixel
    th = np.radians(np.linspace(0, 120, 2401))
    for name, (lens, _) in FISHEYES.items():
      with self.subTest(name):
        r = fisheye_pixels_from_rays(off_axis(th), lens)[:, 0] - lens["cx"]
        self.assertTrue((np.diff(r) > 0).all())

  def test_rot_from_rotvec(self):
    # a rotation vector turns by its length in radians about its own direction, right-handed: a quarter turn about z takes x to y
    np.testing.assert_allclose(rot_from_rotvec([0, 0, np.pi / 2]) @ [1, 0, 0], [0, 1, 0], atol=1e-14, rtol=0)
    np.testing.assert_array_equal(rot_from_rotvec(np.zeros(3)), np.eye(3))

    # a turn about one axis is the same rotation openpilot's rot_from_euler gives (roll, pitch, yaw are turns about x, y, z)
    for axis in range(3):
      rotvec = np.zeros(3)
      rotvec[axis] = 0.3
      np.testing.assert_allclose(rot_from_rotvec(rotvec), rot_from_euler(rotvec), atol=1e-14, rtol=0)

    # any rotation vector gives a proper rotation that keeps its axis and turns a direction across it by its length, right-handed
    rng = np.random.default_rng(0)
    for v in rng.uniform(-1, 1, (50, 3)):
      R, angle = rot_from_rotvec(v), np.linalg.norm(v)
      np.testing.assert_allclose(R @ R.T, np.eye(3), atol=1e-14, rtol=0)
      self.assertAlmostEqual(np.linalg.det(R), 1, places=12)
      np.testing.assert_allclose(R @ v, v, atol=1e-14, rtol=0)
      u = np.cross(v, rng.normal(size=3))
      u /= np.linalg.norm(u)
      self.assertAlmostEqual(u @ R @ u, np.cos(angle), places=12)
      self.assertAlmostEqual(np.cross(u, R @ u) @ v / angle, np.sin(angle), places=12)
