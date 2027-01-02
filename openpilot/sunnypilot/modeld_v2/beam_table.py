"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import json
import os

BEAM_TABLE_PATH = os.path.join(os.path.dirname(__file__), "beam_table.json")
BEAM_AMOUNT = 2


def load_beam_table():
  from tinygrad.codegen.opt import Opt, OptOps
  from tinygrad.uop.ops import AxisType

  def decode_argument(argument):
    if isinstance(argument, list):
      return tuple(AxisType[item] if isinstance(item, str) else item for item in argument)
    return argument

  with open(BEAM_TABLE_PATH) as table_file:
    entries = json.load(table_file)
  return {(bytes.fromhex(entry["ast"]), entry["device"], entry["suffix"]):
          tuple(Opt(OptOps[name], axis, decode_argument(argument)) for name, axis, argument in entry["opts"]) for entry in entries}


def install_beam_table():
  import tinygrad.codegen.opt.search as search
  from tinygrad.codegen.opt.heuristic import hand_coded_optimizations
  from tinygrad.helpers import BEAM
  from tinygrad.uop.ops import Ops

  beam_table = load_beam_table()

  def table_only_beam_search(scheduler, amount, allow_test_size=True):
    opts = beam_table.get((scheduler.ast.key, scheduler.ren.target.device, scheduler.ren.suffix))
    if opts is not None:
      tuned = scheduler.copy()
      for opt in opts[len(scheduler.applied_opts):]:
        tuned.apply_opt(opt)
      return tuned
    if any(uop.op is Ops.STAGE for uop in scheduler.ast.backward_slice):
      return scheduler
    return hand_coded_optimizations(scheduler)

  search.beam_search = table_only_beam_search  # ty: ignore[invalid-assignment]
  BEAM.value = BEAM_AMOUNT
