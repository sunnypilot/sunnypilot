"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

import pickle

import numpy as np
from tinygrad import Tensor
from tinygrad.codegen.compile import lower_and_compile

from openpilot.common.basedir import BASEDIR
from openpilot.system.camerad.cameras.nv12_info import get_nv12_info
from .geometry import C4_CAM, rot_from_rotvec
from .meter import IDENTITY

TABLES = ('pw_wide', 'pw_narrow', 'pn')


def _page_aligned(a: np.ndarray) -> np.ndarray:
  # the stage reads the match as vectors, which get the wrong bytes from numpy's 16-byte alignment: page-align it like tinygrad's own buffers
  buf = np.empty(a.nbytes + 4096, np.uint8)
  start = -buf.ctypes.data % 4096
  out = buf[start:start + a.nbytes].view(a.dtype).reshape(a.shape)
  out[:] = a
  return out


def _load(name: str, src_wh: tuple[int, int]):
  with open(f'{BASEDIR}/openpilot/sunnypilot/modeld_v2/models/reproject_c4_{name}_{src_wh[0]}x{src_wh[1]}_tinygrad.pkl', 'rb') as f:
    run = pickle.load(f)['run']
  run.captured._linear = lower_and_compile(run.captured._linear)
  return run


class Reprojector:
  def __init__(self, src_wh: tuple[int, int], device: str):
    stride, y_height, uv_height, _ = get_nv12_info(*C4_CAM)
    self.body = stride * (y_height + uv_height)
    self.device = device
    self._tables, self._stage = _load('tables', src_wh), _load('stage', src_wh)
    # uploaded rather than filled on the GPU: a fill is a kernel compiled at runtime (~0.5 s each on the 3X)
    self.tables = {k: Tensor(np.zeros(self.body, np.int32), device=device).realize() for k in TABLES}
    self.rotation = Tensor(np.eye(3, dtype=np.float32), device=device).realize()
    # on QCOM the stage reads the seam match straight from host memory: a per-call upload costs a scheduled copy
    self.match_np = _page_aligned(IDENTITY)
    self.host_match = device.startswith('QCOM')
    if self.host_match:
      from tinygrad.runtime.ops_qcom import dcache_flush
      self.match_tensor = Tensor.from_blob(self.match_np.ctypes.data, self.match_np.shape, dtype='float32', device=device)
      self.flush = dcache_flush()
    else:
      self.match_tensor = Tensor(self.match_np, device=device).realize()
    self.out = {k: Tensor(np.zeros(self.body, np.uint8), device=device).realize() for k in ('wide', 'narrow')}

  def set_rotation(self, rotvec) -> None:
    # queued on the GPU ahead of the next stage call, so a stage never sees half-built tables
    self.rotation.assign(Tensor(rot_from_rotvec(rotvec).astype(np.float32), device=self.device)).realize()
    self._tables(output_buffers=self.tables, R=self.rotation)

  def bind(self, host_wide: np.ndarray, host_narrow: np.ndarray) -> None:
    # bind once, to arrays that outlive this: on QCOM an array freed and reallocated at the same address reads back stale bytes
    assert all(a.nbytes == self.body and a.dtype == np.uint8 and a.flags.c_contiguous for a in (host_wide, host_narrow))
    self.bound = (host_wide, host_narrow)
    self.out = {k: Tensor.from_blob(a.ctypes.data, (self.body,), dtype='uint8', device=self.device)
                for k, a in (('wide', host_wide), ('narrow', host_narrow))}

  def __call__(self, wide: Tensor, narrow: Tensor, match=None) -> tuple[Tensor, Tensor]:
    # on QCOM the GPU reads the match when the stage runs, not when it's queued: synchronize the device before the next call
    self.match_np[:] = IDENTITY if match is None else match
    if self.host_match:
      # tinygrad flushed this memory from the CPU cache only when it mapped it: without a flush per write the GPU reads stale matches
      start = self.match_np.ctypes.data & ~63
      self.flush(start, (self.match_np.ctypes.data + self.match_np.nbytes - start + 63) // 64)
    else:
      self.match_tensor.assign(Tensor(self.match_np, device=self.device)).realize()
    self._stage(output_buffers=self.out, wide=wide, narrow=narrow, gains=self.match_tensor, **self.tables)
    return self.out['wide'], self.out['narrow']
