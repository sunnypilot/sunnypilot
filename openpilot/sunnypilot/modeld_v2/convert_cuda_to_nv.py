#!/usr/bin/env python3
"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import argparse

from openpilot.sunnypilot.modeld_v2.helpers import read_parts, write_bundle


def retarget(value):
  if isinstance(value, dict):
    return {key: retarget(item) for key, item in value.items()}
  if isinstance(value, (list, tuple)):
    return type(value)(retarget(item) for item in value)
  return "NV" if value == "CUDA" else value


def convert_part(header: dict, blob: memoryview, compiler) -> tuple[dict, memoryview]:
  data, header = bytearray(blob), retarget(header)
  for call in header["calls"]:
    if call["kind"] != "program":
      continue
    cubin = compiler.compile(bytes(blob[slice(*call["lib"])]).decode())
    call["lib"], call["target"] = [len(data), len(data) + len(cubin)], call["target"] | {"arch": compiler.arch}
    data += cubin
  return header, memoryview(bytes(data))


def main():
  parser = argparse.ArgumentParser(description="Turn a CUDA plain artifact's PTX into cubins for tinygrad's NV backend, which has no driver to JIT PTX")
  parser.add_argument("input")
  parser.add_argument("output")
  parser.add_argument("--arch", default="sm_120")
  args = parser.parse_args()

  from tinygrad.runtime.support.compiler_cuda import NVPTXCompiler
  compiler, (parts, extras) = NVPTXCompiler(args.arch), read_parts(args.input)
  write_bundle(args.output, {key: convert_part(header, blob, compiler) for key, (header, blob) in parts.items()}, retarget(extras))
  print(f"Saved {args.output} for {args.arch}")


if __name__ == "__main__":
  main()
