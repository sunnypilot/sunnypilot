"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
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

HF_MODELS = "commaai/openpilot_driving_models"
LFS_BUCKETS = ("commaai/openpilot-lfs", "sunnypilot/sunnypilot-lfs")
UPSTREAM_PKL_PATHS = ("openpilot/selfdrive/modeld/models/big_driving_tinygrad.pkl", "selfdrive/modeld/models/big_driving_tinygrad.pkl")
CHECKPOINT = re.compile(rb"[0-9a-f]{8}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{12}(?:/[0-9]+)?")
CHESTNUT_COMPILE_FLAGS = {"CHESTNUT": "1", "DEV": "MOCKUSB+AMD:LLVM", "FRAME_DEV": "CPU", "FLOAT16": "1", "TC_OPT": "2", "TC_MIN_GLOBALS": "32"}


class _Anything:
  def __init__(self, *args, **kwargs): pass
  def __setstate__(self, state): pass


class _ViewUnpickler(pickle.Unpickler):
  views: list[tuple[int, int]]

  def find_class(self, module, name): return _Anything

  def persistent_load(self, persistent_id):
    self.views.append((persistent_id[0], persistent_id[-1]))  # (nbytes, offset), or (nbytes, dtype, offset) in older pkls
    return _Anything()


def _header_views(header: bytes) -> list[tuple[int, int]]:
  unpickler = _ViewUnpickler(io.BytesIO(header))
  unpickler.views = []
  unpickler.load()
  return unpickler.views


def file_views(path: str) -> tuple[list[tuple[int, int]], bytes, np.memmap]:
  with open(path, "rb") as file:
    header = file.read(struct.unpack("<q", file.read(8))[0])
  return _header_views(header), header, np.memmap(path, np.uint8, "r", offset=8 + len(header))


def _view_digests(views, blob) -> list[str]:
  return [hashlib.sha1(blob[offset:offset + nbytes].tobytes()).hexdigest() for nbytes, offset in views]


def _read(url: str, first: int | None = None, last: int | None = None, data: bytes | None = None, headers: dict | None = None) -> bytes:
  headers = (headers or {}) | ({} if first is None else {"Range": f"bytes={first}-{last}"})
  if url.startswith("https://api.github.com/") and (token := os.environ.get("GH_TOKEN")):
    headers["Authorization"] = f"Bearer {token}"
  with urllib.request.urlopen(urllib.request.Request(url, data=data, headers=headers), timeout=60) as response:
    return response.read()


def _download(url: str, path: str) -> str:
  if not os.path.exists(path):
    subprocess.run(["curl", "-fsSL", "--retry", "5", "-o", path + ".part", url], check=True)
    os.rename(path + ".part", path)
  return path


def _upstream_pkl_url(sha: str) -> str | None:
  for path in UPSTREAM_PKL_PATHS:
    try:
      pointer = _read(f"https://raw.githubusercontent.com/commaai/openpilot/{sha}/{path}").decode()
      oid, size = re.findall(r"sha256:(\w+)", pointer)[0], int(re.findall(r"size (\d+)", pointer)[0])
    except Exception:
      continue
    for bucket in LFS_BUCKETS:
      try:
        _read(url := f"https://huggingface.co/buckets/{bucket}/resolve/sha256/{oid}", 0, 0)
        return url
      except Exception:
        pass
    try:
      endpoint = re.findall(r"url\s*=\s*(\S+)", _read(f"https://raw.githubusercontent.com/commaai/openpilot/{sha}/.lfsconfig").decode())[0]
      body = json.dumps({"operation": "download", "transfer": ["basic"], "objects": [{"oid": oid, "size": size}]}).encode()
      lfs_json = {"Accept": "application/vnd.git-lfs+json", "Content-Type": "application/vnd.git-lfs+json"}
      return json.loads(_read(endpoint + "/objects/batch", data=body, headers=lfs_json))["objects"][0]["actions"]["download"]["href"]
    except Exception:
      return None
  return None


def closest_onnx(digests: list[str], header: bytes, hf_paths: list[str], workdir: str) -> tuple[str, int] | None:
  import onnx
  from onnx import numpy_helper
  checkpoints = tuple(checkpoint.decode() + "/" for checkpoint in CHECKPOINT.findall(header))
  best = None
  for hf_path in [path for path in hf_paths if path.startswith(checkpoints)]:
    onnx_path = _download(f"https://huggingface.co/{HF_MODELS}/resolve/main/{hf_path}", os.path.join(workdir, hf_path.replace("/", "_")))
    initializers = {hashlib.sha1(numpy_helper.to_array(tensor).tobytes()).hexdigest() for tensor in onnx.load(onnx_path).graph.initializer}
    unmatched = sum(digest not in initializers for digest in digests)
    print(f"{hf_path}: {len(digests) - unmatched} of the pkl's {len(digests)} buffers match its initializers")
    if best is None or unmatched < best[1]:
      best = (onnx_path, unmatched)
  return best


def base_pair(views, hf_paths: list[str], workdir: str) -> tuple[str, str] | None:
  for upstream_path in UPSTREAM_PKL_PATHS:
    for commit in json.loads(_read(f"https://api.github.com/repos/commaai/openpilot/commits?path={upstream_path}&per_page=100")):
      if (url := _upstream_pkl_url(commit["sha"])) is None:
        continue
      try:
        header = _read(url, 8, 8 + struct.unpack("<q", _read(url, 0, 7))[0] - 1)
        if _header_views(header) != views:
          continue
      except Exception:
        continue
      base_views, _, base_blob = file_views(base_pkl := _download(url, os.path.join(workdir, f"base_{commit['sha']}.pkl")))
      closest = closest_onnx(_view_digests(base_views, base_blob), header, hf_paths, workdir)
      if closest is not None and closest[1] <= 1:
        print(f"base: comma's pkl at {commit['sha']} with {os.path.basename(closest[0])}")
        return closest[0], base_pkl
  return None


def decode(base_onnx: str, base_pkl: str, target_pkl: str, out_path: str) -> int:
  import onnx
  from onnx import numpy_helper
  views, base_header, base_blob = file_views(base_pkl)
  target_views, target_header, target_blob = file_views(target_pkl)
  if target_views != views:
    raise ValueError(f"{target_pkl} lays its weights out differently from {base_pkl}")
  indices_by_digest = collections.defaultdict(list)
  for index, digest in enumerate(_view_digests(views, base_blob)):
    indices_by_digest[digest].append(index)

  def view_bytes(blob, index: int) -> bytes:
    return blob[views[index][1]:views[index][1] + views[index][0]].tobytes()

  model, used, changed = onnx.load(base_onnx), set(), 0
  for initializer in model.graph.initializer:
    array = numpy_helper.to_array(initializer)
    if not (indices := indices_by_digest.get(hashlib.sha1(array.tobytes()).hexdigest())):
      continue
    if len({view_bytes(target_blob, index) for index in indices}) > 1:
      raise ValueError(f"{initializer.name}: identical in the base, different in the target")
    used.update(indices)
    replacement = np.frombuffer(view_bytes(target_blob, indices[0]), array.dtype).reshape(array.shape)
    if (differs := not np.array_equal(array, replacement)) and (array.dtype.kind != "f" or array.ndim == 0):
      raise ValueError(f"{initializer.name}: {array.dtype} {array.shape} would change, only float weight tensors may")
    changed += differs
    initializer.CopyFrom(numpy_helper.from_array(replacement, initializer.name))
  if unplaced := [index for index in range(len(views)) if index not in used and view_bytes(target_blob, index) != view_bytes(base_blob, index)]:
    raise ValueError(f"{len(unplaced)} of {len(views)} pkl buffers differ from the base and match no initializer of {base_onnx}")
  if CHECKPOINT.sub(b"", base_header) != CHECKPOINT.sub(b"", target_header):  # ETCW kept its layout but adds the residual action raw
    producers = {output: node for node in model.graph.node for output in node.output}
    tanh, = [node for node in model.graph.node if node.op_type == "Tanh" and node.input[0] in producers
             and any("final_layer.residual_action" in name for name in producers[node.input[0]].input)]
    for node in model.graph.node:
      node.input[:] = [tanh.input[0] if name == tanh.output[0] else name for name in node.input]
    model.graph.node.remove(tanh)
    print("its kernels differ from the base's: dropped the residual action's tanh")
  onnx.save(model, out_path)
  return changed


def replay(compiled: str, reference: str) -> list[int]:
  from tinygrad import Tensor
  from openpilot.sunnypilot.modeld_v2.helpers import PlainJit, _device, read_parts
  from openpilot.sunnypilot.modeld_v2.mock_parity import _array
  (header, blob), = read_parts(compiled)[0].values()
  (reference_header, reference_blob), = read_parts(reference)[0].values()
  check, inputs = reference_header["check"], {}
  for path, stored, device in check["inputs"]:
    tensor = Tensor(_array(reference_blob, stored), device=_device(device, None)).realize()
    inputs[path[0]] = tensor if len(path) == 1 else {**inputs.get(path[0], {}), path[1]: tensor}
  result = PlainJit(header, blob, None, verify=False, shared={})(**inputs)
  outputs = inputs[check["output_container"]].values() if check["output_container"] else (result if isinstance(result, (list, tuple)) else [result])
  return [int(np.count_nonzero(got != want)) if got.shape == (want := _array(reference_blob, stored)).shape else -1
          for got, stored in zip([tensor.numpy() for tensor in outputs], check["outputs"], strict=True)]


def main():
  command, paths = sys.argv[1], sys.argv[2:]
  if command == "decode":  # decode <comma's pkl> <output onnx> <workdir>
    views, header, blob = file_views(paths[0])
    tree = json.loads(_read(f"https://huggingface.co/api/models/{HF_MODELS}/tree/main?recursive=true"))
    hf_paths = [entry["path"] for entry in tree if entry["path"].endswith("big_driving_supercombo.onnx")]
    closest = closest_onnx(_view_digests(views, blob), header, hf_paths, paths[2])
    if closest is not None and closest[1] <= 1:  # comma's compile can add one constant buffer the ONNX does not hold
      base = (closest[0], paths[0])
    elif (base := base_pair(views, hf_paths, paths[2])) is None:
      raise SystemExit(f"{paths[0]}: no ONNX on {HF_MODELS} holds its weights, and no pkl of comma's shares its layout")
    changed = decode(*base, paths[0], paths[1])
    with open(paths[1], "rb") as file:
      print(f"wrote {paths[1]} (sha256 {hashlib.sha256(file.read()).hexdigest()}), {changed} initializers differ from {os.path.basename(base[0])}")
  elif command == "gate":  # gate <decoded onnx> <comma's pkl converted by convert_upstream_pkl.py>
    with tempfile.TemporaryDirectory() as directory:
      compiled = os.path.join(directory, "big_driving_tinygrad.pkl")
      subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), "compile_modeld_v2.py"), paths[0], compiled,
                      "--device-input", "*", "--benchmark-runs", "0", "--single-pass"], env=os.environ | CHESTNUT_COMPILE_FLAGS, check=True)
      subprocess.run([sys.executable, "-m", "openpilot.sunnypilot.modeld_v2.decode_upstream_pkl", "replay", compiled, paths[1]],
                     env=os.environ | {"DEV": "MOCKUSB+AMD"}, check=True)
  elif command == "replay":
    differing = replay(*paths)
    print("bit-exact" if not any(differing) else f"differs from commaai's check frame: {differing} values per output")
    sys.exit(1 if any(differing) else 0)


if __name__ == "__main__":
  main()
