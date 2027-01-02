"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import sys
import unittest

import numpy as np
from tinygrad import Tensor

from openpilot.common.hardware import PC
from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.reproject_c4.geometry import AR_OX_NARROW, C4_CAM, FEATHER_PX, OS_NARROW, UV_FILL, calib_from_rotvec, nv12_index, sample_grid
from openpilot.sunnypilot.reproject_c4.kernel import Reprojector
from openpilot.sunnypilot.reproject_c4.meter import IDENTITY, KNOTS
from openpilot.sunnypilot.reproject_c4.tables import ALPHA_SHIFT, IDX_MASK, INVALID_BIT
from openpilot.system.camerad.cameras.nv12_info import get_nv12_info

SRC = (1928, 1208)
SRC_STRIDE, SRC_Y_HEIGHT, _, SRC_SIZE = get_nv12_info(*SRC)
SRC_UV = SRC_STRIDE * SRC_Y_HEIGHT
STRIDE, Y_HEIGHT, UV_HEIGHT, _ = get_nv12_info(*C4_CAM)
BODY = STRIDE * (Y_HEIGHT + UV_HEIGHT)


def geometry_tables(out_cam, rotvec):
  calib = calib_from_rotvec(rotvec)
  wide_idx, narrow_idx, alpha = (np.zeros(BODY, np.int64) for _ in range(3))
  wide_valid = np.zeros(BODY, bool)
  w, h = C4_CAM
  for chroma, scale, start in ((False, 1.0, 0), (True, 0.5, STRIDE * Y_HEIGHT)):
    pw, ph = int(w * scale), int(h * scale)
    wide_xy, narrow_xy = sample_grid(out_cam, pw, ph, scale, calib)
    wi, wv = nv12_index(wide_xy, *SRC, SRC_STRIDE, SRC_UV, chroma)
    ni, nv = nv12_index(narrow_xy, *SRC, SRC_STRIDE, SRC_UV, chroma)
    x, y = narrow_xy[..., 0], narrow_xy[..., 1]
    edge = np.minimum.reduce([x, SRC[0] * scale - x, y, SRC[1] * scale - y]) / (scale * AR_OX_NARROW["f"] / OS_NARROW["f"])
    a = np.round(np.clip(edge / FEATHER_PX, 0, 1) * nv * 255)
    for plane in (0, 1) if chroma else (0,):
      at = (start + np.arange(ph)[:, None] * STRIDE + np.arange(pw)[None, :] * (1 + chroma) + plane).ravel()
      wide_idx[at], wide_valid[at], narrow_idx[at], alpha[at] = (wi + plane).ravel(), wv.ravel(), (ni + plane).ravel(), a.ravel()
  return wide_idx, wide_valid, narrow_idx, alpha


def stage_outputs(wide, narrow, tables, match):
  k, m = len(KNOTS), match.astype(np.float64)
  i = np.arange(BODY)
  chroma = i >= STRIDE * Y_HEIGHT
  fill = chroma * UV_FILL

  def curve(v, start):
    return m[start] + sum((m[start + n] - m[start + n - 1]) * np.clip((v - KNOTS[n - 1]) / (KNOTS[n] - KNOTS[n - 1]), 0, 1) for n in range(1, k))

  pw = tables["pw_narrow"]
  idx = pw & IDX_MASK
  w = wide[idx].astype(np.float64)
  x = np.clip(i % STRIDE * (2 / C4_CAM[0]) - 1, m[2 * k + 16], m[2 * k + 17])
  y = np.clip(np.where(chroma, (i // STRIDE - Y_HEIGHT) * 2, i // STRIDE) * (2 / C4_CAM[1]) - 1, m[2 * k + 18], m[2 * k + 19])
  terms = (x, y, x * y, x * x, y * y)
  luma = curve(w, 0) + w * sum(m[k + n] * t for n, t in enumerate(terms)) + sum(m[k + 5 + n] * t for n, t in enumerate(terms))
  rel = np.where(idx >= SRC_UV, idx - SRC_UV, 0)
  luma_under = wide[rel // SRC_STRIDE * 2 * SRC_STRIDE + (rel % SRC_STRIDE & ~1)].astype(np.float64)
  v = i & 1
  uv = (w - UV_FILL) * curve(luma_under, k + 10) + UV_FILL + m[2 * k + 10 + v] + m[2 * k + 12 + v] * x + m[2 * k + 14 + v] * y
  surround = np.where(pw < INVALID_BIT, np.clip(np.where(chroma, uv, luma), 0, 255), fill)
  alpha = (pw >> ALPHA_SHIFT & 0xff) / 255
  out_wide = np.where(tables["pw_wide"] < INVALID_BIT, wide[tables["pw_wide"] & IDX_MASK], fill)
  return out_wide, np.round(alpha * narrow[tables["pn"]] + (1 - alpha) * surround)


def pixel(idx):
  chroma = idx >= SRC_UV
  i = np.where(chroma, idx - SRC_UV, idx)
  return np.stack([np.where(chroma, i % SRC_STRIDE // 2, i % SRC_STRIDE), i // SRC_STRIDE], -1)


@unittest.skipIf(not PC or sys.platform == 'darwin', "the build's programs are for the GPU here, not the CPU")
class TestKernel(OpenpilotTestCase):
  def assert_nearly_equal(self, got, expected, where, max_off):
    off = (got != expected) & where
    self.assertLessEqual(off.sum(), max_off)
    self.assertLessEqual(np.abs(pixel(got[off]) - pixel(expected[off])).max(initial=0), 1)

  def test_tables_match_geometry(self):
    r = Reprojector(SRC, 'CPU')
    for rotvec in ((0, 0, 0), (0.0155, -0.0226, -0.0007)):
      r.set_rotation(rotvec)
      tables = {k: r.tables[k].numpy().astype(np.int64) for k in r.tables}
      for out_cam in ("wide", "narrow"):
        with self.subTest(rotvec=rotvec, out_cam=out_cam):
          pw = tables[f"pw_{out_cam}"]
          wide_idx, wide_valid, narrow_idx, alpha = geometry_tables(out_cam, rotvec)
          self.assertLessEqual(((pw & INVALID_BIT == 0) != wide_valid).sum(), 10)
          self.assert_nearly_equal(pw & IDX_MASK, wide_idx, wide_valid, 300)
          if out_cam == "narrow":
            self.assertLessEqual(np.abs((pw >> ALPHA_SHIFT & 0xff) - alpha).max(), 1)
            self.assert_nearly_equal(tables["pn"], narrow_idx, alpha > 0, 100)

  def test_stage(self):
    rng = np.random.default_rng(0)
    wide, narrow = (rng.integers(0, 256, SRC_SIZE, dtype=np.uint8) for _ in range(2))
    frames = [Tensor(f, device='CPU').realize() for f in (wide, narrow)]
    r = Reprojector(SRC, 'CPU')
    r.set_rotation((0.0155, -0.0226, -0.0007))
    tables = {k: r.tables[k].numpy().astype(np.int64) for k in r.tables}
    match = (IDENTITY + rng.normal(0, 0.05, IDENTITY.shape)).astype(np.float32)
    match[:len(KNOTS)] *= 1.25
    match[len(KNOTS) + 5:len(KNOTS) + 10] += rng.normal(0, 5, 5)
    match[2 * len(KNOTS) + 10:2 * len(KNOTS) + 16] += rng.normal(0, 3, 6)
    match[-4:] = (-0.6, 0.7, -0.5, 0.4)
    bound = np.zeros((2, BODY), np.uint8)
    for name, m in (("identity", None), ("match", match)):
      with self.subTest(name):
        if m is None:
          out = [t.numpy() for t in r(*frames)]
        else:
          r.bind(*bound)
          Tensor.realize(*r(*frames, m))
          out = bound
        expected_wide, expected_narrow = stage_outputs(wide, narrow, tables, IDENTITY if m is None else m)
        np.testing.assert_array_equal(out[0], expected_wide)
        off = np.abs(out[1].astype(np.int64) - expected_narrow)
        self.assertLessEqual(off.max(), 1)
        self.assertLessEqual((off > 0).sum(), 100)
