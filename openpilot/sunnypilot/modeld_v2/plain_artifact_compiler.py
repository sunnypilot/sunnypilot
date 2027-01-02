"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import dataclasses
import mmap
import tempfile
from contextlib import contextmanager
from unittest import mock

import numpy as np

from openpilot.sunnypilot.modeld_v2.helpers import Blob, flatten

# Compile time only/ see discountchubbs 4 assistance: turns a captured TinyJit into plain data that helpers.load_model rebuilds. It reads internals of the
# tinygrad that compiles the model, so a tinygrad bump that breaks it blocks new builds, never loading already built models.
@contextmanager
def record_kernel_linear():
  import tinygrad.engine.jit as jit
  import tinygrad.codegen.compile as codegen
  recorded, hcq_compile, jit_lower = [], codegen.hcq_compile, jit.jit_lower

  def recording_jit_lower(*args, **kwargs):
    with mock.patch.object(codegen, "hcq_compile", lambda linear, *a, **k: (linear.src and recorded.append(linear), hcq_compile(linear, *a, **k))[1]):
      return jit_lower(*args, **kwargs)

  with mock.patch.object(jit, "jit_lower", recording_jit_lower):
    yield recorded


def capture_frame(jit, kwargs: dict, output_container: str | None = None, run: bool = True):
  inputs = [([name] if key is None else [name, key], tensor.numpy().copy(), tensor.device)
            for name, value in kwargs.items() for key, tensor in (value.items() if isinstance(value, dict) else [(None, value)])]
  result = jit(**kwargs) if run else None  # run=False: the last call already left these inputs' outputs in output_container
  outputs = kwargs[output_container].values() if output_container else flatten(result)
  return {"inputs": inputs, "outputs": [tensor.numpy().copy() for tensor in outputs], "output_container": output_container}, result


def kernel_signature(ast, elf) -> list:
  from tinygrad.dtype import AddrSpace
  if hasattr(ast, "kernel_params"):
    if any(p.arg.addrspace is AddrSpace.ALU for p in ast.kernel_params):
      raise ValueError(f"{elf.name} takes a variable, which plain artifacts don't support")
    compact = {slot: i for i, slot in enumerate(ast.arg.globals)}
    return [[p.arg.name, compact[p.arg.slot], repr(p.dtype), [int(x) for x in p._shape]] for p in ast.kernel_params]
  if not all(isinstance(slot, int) for _, slot, _, _ in elf.signature):
    raise ValueError("TinyELF.signature lost its slots and this tinygrad has no UOp.kernel_params: update kernel_signature")
  return [[name, slot, repr(dtype), [int(x) for x in shape]] for name, slot, dtype, shape in elf.signature]


def serialize_jit(jit, kernel_linear, check: dict | None = None) -> tuple[dict, memoryview]:
  from tinygrad.device import TinyELF
  from tinygrad.uop.ops import Ops
  sink = tempfile.TemporaryFile(dir=".")
  blob, bases, input_specs = Blob(sink), {}, {}
  externs = dict(enumerate(jit.captured._externs, len(jit.captured.expected_input_info)))

  def store(array) -> dict:
    array = np.ascontiguousarray(array)
    return {"data": blob.add(array.tobytes()), "dtype": array.dtype.str, "shape": list(array.shape)}

  def describe(uop) -> dict:
    uop = externs.get(uop.arg.slot, uop) if uop.op is Ops.EXTERN else uop
    if uop.op is Ops.PARAM:
      input_specs.setdefault(uop.arg.slot, {"dtype": repr(uop.dtype), "numel": int(uop.max_numel()), "device": uop.device})
      return {"input": uop.arg.slot}
    root, offset = uop, 0
    while root.op in (Ops.AFTER, Ops.BITCAST, Ops.SHRINK):
      offset, root = offset + (root.src[1].arg * root.src[0].dtype.itemsize if root.op is Ops.SHRINK else 0), root.src[0]
    if root.op is Ops.ALLOC:
      base = bases.setdefault(id(root), (len(bases), root, root.dtype))
      return {"buffer": base[0], "offset": offset, "nbytes": int(uop.max_numel()) * uop.dtype.itemsize, "dtype": repr(uop.dtype)}
    buffer = uop.buffer
    root = buffer._base if buffer._base is not None else buffer
    base = bases.setdefault(id(root), (len(bases), root, uop.base.dtype if buffer._base is None else uop.dtype))
    return {"buffer": base[0], "offset": buffer.offset if buffer._base is not None else 0, "nbytes": buffer.nbytes, "dtype": repr(uop.dtype)}

  calls, written, needs_init = [], set(), set()
  for call in kernel_linear.src:
    ast, arguments = call.src[0], [describe(argument) for argument in call.src[1:]]
    if ast.op is Ops.PROGRAM:
      elf, info = TinyELF.from_program(ast), ast.arg
      global_size, local_size = info.launch_dims(call)
      device_target = dataclasses.asdict(dataclasses.replace(elf.target, interface=elf.target.interface.removeprefix("MOCK")))
      calls.append({"kind": "program", "name": elf.name, "lib": blob.add(bytes(elf.lib)), "target": device_target,
                    "signature": kernel_signature(ast, elf),
                    "global_size": [int(x) for x in global_size], "local_size": [int(x) for x in local_size],
                    "globals": list(info.globals), "outs": list(info.outs), "ins": list(info.ins), "args": arguments})
      outs, ins = info.outs, info.ins
    elif ast.op is Ops.STORE:  # a copy: STORE(PARAM dst, PARAM src)
      calls.append({"kind": "copy", "args": arguments})
      outs, ins = (0,), (1,)
    else:
      raise ValueError(f"unsupported call {ast.op} {ast.arg}")
    needs_init |= {arguments[i]["buffer"] for i in ins if "buffer" in arguments[i] and arguments[i]["buffer"] not in written}
    written |= {arguments[i]["buffer"] for i in outs if "buffer" in arguments[i]}

  ret = jit.captured.ret
  returns = {"kind": type(ret).__name__, "tensors": [describe(t.uop.base) | {"shape": [int(x) for x in t.shape]} for t in flatten(ret)]}
  from tinygrad.device import Buffer
  assert not [base for index, base, _ in bases.values() if index in needs_init and not isinstance(base, Buffer)], "a kernel reads a scratch before writing it"
  buffers = [{"nbytes": base.nbytes if isinstance(base, Buffer) else int(base.max_numel()) * dtype.itemsize, "device": base.device, "dtype": repr(dtype)}
             | ({"init": blob.add(base.as_memoryview())} if index in needs_init else {}) for index, base, dtype in bases.values()]
  names = list(jit.captured.expected_names)
  if check is not None:
    check = {"inputs": [[path, store(array), device] for path, array, device in check["inputs"]], "outputs": [store(array) for array in check["outputs"]],
             "output_container": check["output_container"]}
  header = {"input_names": names, "buffers": buffers, "calls": calls, "returns": returns, "check": check,
            "inputs": [{"slot": slot, "name": names[slot] if slot < len(names) else None} | input_specs[slot] for slot in sorted(input_specs)]}
  with sink:
    sink.flush()
    return header, memoryview(mmap.mmap(sink.fileno(), 0, access=mmap.ACCESS_READ) if blob.size else b"")
