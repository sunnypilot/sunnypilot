#!/usr/bin/env python3
"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import argparse
import numpy as np

from openpilot.sunnypilot.modeld_v2.helpers import PlainJit, write_bundle
from openpilot.sunnypilot.modeld_v2.plain_artifact_compiler import capture_frame, record_kernel_linear, serialize_jit


def main():
  parser = argparse.ArgumentParser(description="Compile the two-frame yuv420 camera warp into a plain tinygrad artifact")
  parser.add_argument("--frame", required=True, help="width,height,stride,y_height,uv_height,buffer_size")
  parser.add_argument("--warp-to", required=True, help="model input WxH")
  parser.add_argument("--output", required=True)
  parser.add_argument("--light", action="store_true")
  parser.add_argument("--foveated", action="store_true", help="sample each camera's foveation table instead of the model pixel grid")
  parser.add_argument("--split-frames", action="store_true", help="one input per camera (frame, big_frame), bound to the camera buffers by pointer")
  args = parser.parse_args()

  from examples.openpilot.compile_warp import make_frame_prepare, parse_frame, parse_size
  from tinygrad import Device, Tensor, TinyJit
  frame = parse_frame(args.frame)
  n = 1 if args.light else 2
  if args.foveated:
    from openpilot.sunnypilot.modeld_v2.foveation import CAMERAS, HEIGHT, WIDTH, make_table_frame_prepare, virtual_grid
    warps = [make_table_frame_prepare(frame, WIDTH, HEIGHT, virtual_grid(camera, frame.width)) for camera in CAMERAS[:n]]
  else:
    warps = [make_frame_prepare(frame, *parse_size(args.warp_to))] * n
  cams = list(range(n))
  rng = np.random.default_rng(42)
  frames = rng.integers(0, 256, (2, frame.size), dtype=np.uint8)
  m_inv = Tensor((rng.standard_normal((n, 3, 3)) * 8).astype(np.float32), device=Device.DEFAULT).realize()
  if args.split_frames:
    names = [("frame", "big_frame")[c] for c in cams]
    run = TinyJit(lambda M_inv, **f: Tensor.stack(*(warps[i](f[nm], M_inv[i]) for i, nm in enumerate(names))), prune=True)
    inputs = {nm: Tensor(frames[c], device=Device.DEFAULT).realize() for nm, c in zip(names, cams, strict=True)} | {"M_inv": m_inv}
    specs = {nm: ((frame.size,), "|u1", Device.DEFAULT) for nm in names} | {"M_inv": ((n, 3, 3), "<f4", Device.DEFAULT)}  # noqa: C420
  else:
    run = TinyJit(lambda input_frame, M_inv: Tensor.stack(*(warps[i](input_frame[c], M_inv[i]) for i, c in enumerate(cams))), prune=True)
    inputs = {"input_frame": Tensor(frames, device=Device.DEFAULT).realize(), "M_inv": m_inv}
    specs = {"input_frame": ((2, frame.size), "|u1", Device.DEFAULT), "M_inv": ((n, 3, 3), "<f4", Device.DEFAULT)}
  with record_kernel_linear() as recorded:
    run(**inputs)
    run(**inputs)
    check, _ = capture_frame(run, inputs)
  assert len(recorded) == 1, f"expected one captured kernel list, got {len(recorded)}"
  part = serialize_jit(run, recorded[0], check)
  PlainJit(*part)
  write_bundle(args.output, {"run": part}, {"input_specs": specs, "metadata": {}})
  print(f"Saved warp to {args.output} ({len(part[0]['calls'])} kernels)")


if __name__ == "__main__":
  main()
