"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import argparse
import collections
import hashlib
import io
import json
import os
import pickle
import re
import struct
import subprocess
import sys
import tempfile
import urllib.request
import numpy as np

HF_MODELS = "https://huggingface.co/commaai/openpilot_driving_models"
LFS_BUCKETS = ("commaai/openpilot-lfs", "sunnypilot/sunnypilot-lfs")
UPSTREAM_PKL_PATHS = ("openpilot/selfdrive/modeld/models/big_driving_tinygrad.pkl", "selfdrive/modeld/models/big_driving_tinygrad.pkl")
CHECKPOINT = re.compile(rb"[0-9a-f]{8}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{12}(?:/[0-9]+)?")
CHESTNUT_COMPILE_FLAGS = {"CHESTNUT": "1", "DEV": "MOCKUSB+AMD:LLVM", "FRAME_DEV": "CPU", "FLOAT16": "1", "TC_OPT": "2", "TC_MIN_GLOBALS": "32"}


class _Placeholder:
  def __init__(self, *args, **kwargs):
    pass

  def __setstate__(self, state):
    pass


class _ViewUnpickler(pickle.Unpickler):
  def __init__(self, file):
    super().__init__(file)
    self.views: list[tuple[int, int]] = []

  def find_class(self, module, name):
    return _Placeholder

  def persistent_load(self, persistent_id):
    self.views.append((persistent_id[0], persistent_id[-1]))  # (nbytes, offset), or (nbytes, dtype, offset) in older pkls
    return _Placeholder()


def _read(url: str, first: int | None = None, last: int | None = None) -> bytes:
  headers = {} if first is None else {"Range": f"bytes={first}-{last}"}
  if url.startswith("https://api.github.com/") and (token := os.environ.get("GH_TOKEN")):
    headers["Authorization"] = f"Bearer {token}"
  with urllib.request.urlopen(urllib.request.Request(url, headers=headers), timeout=60) as response:
    return response.read()


def _header_views(pickle_bytes: bytes) -> list[tuple[int, int]]:
  unpickler = _ViewUnpickler(io.BytesIO(pickle_bytes))
  unpickler.load()
  return unpickler.views


def file_views(path: str) -> tuple[list[tuple[int, int]], bytes, np.memmap]:
  with open(path, "rb") as file:
    header = file.read(struct.unpack("<q", file.read(8))[0])
  return _header_views(header), header, np.memmap(path, np.uint8, "r", offset=8 + len(header))


def _view_digests(views: list[tuple[int, int]], blob: np.memmap) -> list[str]:
  return [hashlib.sha1(blob[offset:offset + nbytes].tobytes()).hexdigest() for nbytes, offset in views]


def _download(url: str, path: str) -> str:
  if not os.path.exists(path):
    subprocess.run(["curl", "-fsSL", "--retry", "5", "-o", path + ".part", url], check=True)
    os.rename(path + ".part", path)
  return path


def _lfs_url(sha: str, oid: str, size: int) -> str | None:
  for bucket in LFS_BUCKETS:
    url = f"https://huggingface.co/buckets/{bucket}/resolve/sha256/{oid}"
    try:
      _read(url, 0, 0)
      return url
    except Exception:
      pass
  try:
    lfs_config = _read(f"https://raw.githubusercontent.com/commaai/openpilot/{sha}/.lfsconfig").decode()
    lfs_endpoint = re.search(r"url\s*=\s*(\S+)", lfs_config).group(1)
    body = json.dumps({"operation": "download", "transfer": ["basic"], "objects": [{"oid": oid, "size": size}]}).encode()
    lfs_json = "application/vnd.git-lfs+json"
    request = urllib.request.Request(lfs_endpoint + "/objects/batch", data=body, headers={"Accept": lfs_json, "Content-Type": lfs_json})
    with urllib.request.urlopen(request, timeout=60) as response:
      return json.load(response)["objects"][0]["actions"]["download"]["href"]
  except Exception:
    return None


def _upstream_pkl_url(sha: str) -> str | None:
  for path in UPSTREAM_PKL_PATHS:
    try:
      pointer = _read(f"https://raw.githubusercontent.com/commaai/openpilot/{sha}/{path}").decode()
    except Exception:
      continue
    if "sha256:" in pointer:
      return _lfs_url(sha, pointer.split("sha256:")[1].split()[0], int(re.search(r"size (\d+)", pointer).group(1)))
  return None


def _hf_onnx_paths() -> list[str]:
  tree = json.loads(_read("https://huggingface.co/api/models/commaai/openpilot_driving_models/tree/main?recursive=true"))
  return [entry["path"] for entry in tree if entry["path"].endswith("big_driving_supercombo.onnx")]


def _named_onnx(header: bytes, hf_paths: list[str]) -> list[str]:
  checkpoints = {checkpoint.decode() for checkpoint in CHECKPOINT.findall(header)}
  return [path for path in hf_paths if any(path.startswith(checkpoint + "/") for checkpoint in checkpoints)]


def _initializer_digests(onnx_path: str) -> set[str]:
  import onnx
  from onnx import numpy_helper
  return {hashlib.sha1(numpy_helper.to_array(initializer).tobytes()).hexdigest() for initializer in onnx.load(onnx_path).graph.initializer}


def closest_onnx(digests: list[str], header: bytes, hf_paths: list[str], workdir: str) -> tuple[str, int] | None:
  best = None
  for hf_path in _named_onnx(header, hf_paths):
    onnx_path = _download(f"{HF_MODELS}/resolve/main/{hf_path}", os.path.join(workdir, hf_path.replace("/", "_")))
    initializer_digests = _initializer_digests(onnx_path)
    unmatched = sum(digest not in initializer_digests for digest in digests)
    print(f"{hf_path}: {len(digests) - unmatched} of the pkl's {len(digests)} buffers match its initializers")
    if best is None or unmatched < best[1]:
      best = (onnx_path, unmatched)
  return best


def base_pair(views: list[tuple[int, int]], hf_paths: list[str], workdir: str) -> tuple[str, str] | None:
  for upstream_path in UPSTREAM_PKL_PATHS:
    commits = json.loads(_read(f"https://api.github.com/repos/commaai/openpilot/commits?path={upstream_path}&per_page=100"))
    for commit in commits:
      if (url := _upstream_pkl_url(commit["sha"])) is None:
        continue
      try:
        header = _read(url, 8, 8 + struct.unpack("<q", _read(url, 0, 7))[0] - 1)
        if _header_views(header) != views:
          continue
      except Exception:
        continue
      base_pkl = _download(url, os.path.join(workdir, f"base_{commit['sha']}.pkl"))
      base_views, _, base_blob = file_views(base_pkl)
      closest = closest_onnx(_view_digests(base_views, base_blob), header, hf_paths, workdir)
      if closest is not None and closest[1] <= 1:
        print(f"base: comma's pkl at {commit['sha']} with {os.path.basename(closest[0])}")
        return closest[0], base_pkl
  return None


def decode(base_onnx: str, base_pkl: str, target_pkl: str, out_path: str) -> int:
  import onnx
  from onnx import numpy_helper
  base_views, _, base_blob = file_views(base_pkl)
  target_views, _, target_blob = file_views(target_pkl)
  if target_views != base_views:
    raise ValueError(f"{target_pkl} lays its weights out differently from {base_pkl}")
  base_digests = _view_digests(base_views, base_blob)
  views_by_digest = collections.defaultdict(list)
  for index, digest in enumerate(base_digests):
    views_by_digest[digest].append(index)

  def view_bytes(blob: np.memmap, index: int) -> bytes:
    nbytes, offset = base_views[index]
    return blob[offset:offset + nbytes].tobytes()

  model = onnx.load(base_onnx)
  used, changed = set(), 0
  for initializer in model.graph.initializer:
    array = numpy_helper.to_array(initializer)
    candidates = views_by_digest.get(hashlib.sha1(array.tobytes()).hexdigest())
    if not candidates:
      continue
    if len({view_bytes(target_blob, index) for index in candidates}) > 1:
      raise ValueError(f"{initializer.name}: identical in the base, different in the target")
    used.update(candidates)
    replacement = np.frombuffer(view_bytes(target_blob, candidates[0]), array.dtype).reshape(array.shape)
    initializer_changed = not np.array_equal(array, replacement)
    if initializer_changed and (array.dtype.kind != "f" or array.ndim == 0):
      raise ValueError(f"{initializer.name}: {array.dtype} {array.shape} would change, only float weight tensors may")
    changed += initializer_changed
    initializer.CopyFrom(numpy_helper.from_array(replacement, initializer.name))
  unplaced = [index for index in range(len(base_views)) if index not in used and view_bytes(target_blob, index) != view_bytes(base_blob, index)]
  if unplaced:
    raise ValueError(f"{len(unplaced)} of {len(base_views)} pkl buffers differ from the base and match no initializer of {base_onnx}")
  onnx.save(model, out_path)
  return changed


def without_residual_tanh(onnx_path: str) -> None:
  import onnx
  model = onnx.load(onnx_path)
  producers = {output: node for node in model.graph.node for output in node.output}
  squashes = [node for node in model.graph.node if node.op_type == "Tanh" and node.input[0] in producers
              and any("final_layer.residual_action" in name for name in producers[node.input[0]].input)]
  if len(squashes) != 1:
    raise ValueError(f"{onnx_path} has {len(squashes)} tanh nodes on the residual action, expected one")
  for node in model.graph.node:
    node.input[:] = [squashes[0].input[0] if name == squashes[0].output[0] else name for name in node.input]
  model.graph.node.remove(squashes[0])
  onnx.save(model, onnx_path)


def replay(compiled: str, reference: str) -> list[int]:
  from tinygrad import Tensor
  from openpilot.sunnypilot.modeld_v2.helpers import PlainJit, _device, read_parts
  from openpilot.sunnypilot.modeld_v2.mock_parity import _array
  (header, blob), = read_parts(compiled)[0].values()
  (reference_header, reference_blob), = read_parts(reference)[0].values()
  check = reference_header["check"]
  inputs: dict = {}
  for path, stored, device in check["inputs"]:
    tensor = Tensor(_array(reference_blob, stored), device=_device(device, None)).realize()
    inputs[path[0]] = tensor if len(path) == 1 else {**inputs.get(path[0], {}), path[1]: tensor}
  result = PlainJit(header, blob, None, verify=False, shared={})(**inputs)
  outputs = inputs[check["output_container"]].values() if check["output_container"] else (result if isinstance(result, (list, tuple)) else [result])
  differing = []
  for got, stored in zip([tensor.numpy() for tensor in outputs], check["outputs"], strict=True):
    want = _array(reference_blob, stored)
    differing.append(int(np.count_nonzero(got != want)) if got.shape == want.shape else -1)
  return differing


def replays_bit_exact(onnx_path: str, reference: str) -> bool:
  compile_script = os.path.join(os.path.dirname(os.path.abspath(__file__)), "compile_modeld_v2.py")
  with tempfile.TemporaryDirectory() as directory:
    compiled = os.path.join(directory, "big_driving_tinygrad.pkl")
    subprocess.run([sys.executable, compile_script, onnx_path, compiled, "--device-input", "*", "--benchmark-runs", "0", "--single-pass"],
                   env=os.environ | CHESTNUT_COMPILE_FLAGS, check=True)
    result = subprocess.run([sys.executable, "-m", "openpilot.sunnypilot.modeld_v2.decode_upstream_pkl", "replay", compiled, reference],
                            env=os.environ | {"DEV": "MOCKUSB+AMD"})
  return result.returncode == 0


def decode_command(args) -> None:
  views, header, blob = file_views(args.pkl)
  hf_paths = _hf_onnx_paths()
  closest = closest_onnx(_view_digests(views, blob), header, hf_paths, args.workdir)
  if closest is not None and closest[1] <= 1:  # comma's compile can add one constant buffer the ONNX does not hold
    base = (closest[0], args.pkl)
    if args.own_graph_marker:
      open(args.own_graph_marker, "w").close()
  elif (base := base_pair(views, hf_paths, args.workdir)) is None:
    raise SystemExit(f"{args.pkl}: no ONNX on {HF_MODELS} holds its weights, and no pkl of comma's shares its layout")
  print(f"wrote {args.output}, {decode(*base, args.pkl, args.output)} initializers differ from {os.path.basename(base[0])}")


def gate_command(args) -> None:
  if replays_bit_exact(args.onnx, args.reference):
    return
  without_residual_tanh(args.onnx)
  if replays_bit_exact(args.onnx, args.reference):
    print("the target adds its residual action without tanh: dropped the base graph's tanh")
    return
  raise SystemExit(f"{args.onnx} does not replay {args.reference} bit for bit, with or without the residual tanh")


def replay_command(args) -> None:
  differing = replay(args.compiled, args.reference)
  print("bit-exact" if not any(differing) else f"differs from the reference check frame: {differing} values per output")
  sys.exit(1 if any(differing) else 0)


def main():
  parser = argparse.ArgumentParser(description="Decode commaai's precompiled big driving model back to an ONNX, checked bit for bit against its conversion")
  commands = parser.add_subparsers(required=True)
  decoder = commands.add_parser("decode", help="write the ONNX holding the pkl's weights")
  decoder.add_argument("pkl", help="commaai's big_driving_tinygrad.pkl")
  decoder.add_argument("output")
  decoder.add_argument("--workdir", default=tempfile.gettempdir())
  decoder.add_argument("--own-graph-marker", help="created when the ONNX is the pkl's own checkpoint, whose graph needs no gate before compiling")
  decoder.set_defaults(command=decode_command)
  gate = commands.add_parser("gate", help="require the ONNX to replay the pkl's conversion bit for bit, dropping its residual tanh in place if needed")
  gate.add_argument("onnx")
  gate.add_argument("reference", help="the pkl's plain tinygrad conversion (convert_upstream_pkl.py)")
  gate.set_defaults(command=gate_command)
  replayer = commands.add_parser("replay")
  replayer.add_argument("compiled")
  replayer.add_argument("reference")
  replayer.set_defaults(command=replay_command)
  args = parser.parse_args()
  args.command(args)


if __name__ == "__main__":
  main()
