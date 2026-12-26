#!/usr/bin/env python3
from __future__ import annotations

import sys
import hashlib
import json
import lzma
import os
import struct
import subprocess
import time
import urllib.error
import urllib.request
from collections.abc import Generator

try:
  import requests
  DOWNLOAD_EXCEPTIONS: tuple[type[BaseException], ...] = (
    requests.exceptions.RequestException,
    urllib.error.URLError,
    TimeoutError,
    OSError,
  )
except ImportError:
  requests = None  # type: ignore[assignment]
  DOWNLOAD_EXCEPTIONS = (urllib.error.URLError, TimeoutError, OSError)

SPARSE_CHUNK_FMT = struct.Struct('H2xI4x')

AGNOS_MANIFEST_FILE = "openpilot/system/hardware/comma/agnos.json"
AGNOS_TICI_MANIFEST_FILE = "openpilot/system/hardware/comma/agnos_tici.json"
TICI_ALLOWED_PARTITIONS = frozenset({"boot", "system"})


class StreamingDecompressor:
  def __init__(self, url: str) -> None:
    self.buf = b""
    self._urllib_resp = None

    if requests is not None:
      self.req = requests.get(url, stream=True, headers={'Accept-Encoding': 'identity'}, timeout=60)
      self.it = self.req.iter_content(chunk_size=1024 * 1024)
    else:
      self.req = None
      req = urllib.request.Request(url, headers={'Accept-Encoding': 'identity', 'User-Agent': 'agnos-updater'})
      resp = urllib.request.urlopen(req, timeout=60)
      self._urllib_resp = resp
      self.it = iter(lambda: resp.read(1024 * 1024), b"")

    self.decompressor = lzma.LZMADecompressor(format=lzma.FORMAT_AUTO)
    self.eof = False
    self.sha256 = hashlib.sha256()

  def read(self, length: int) -> bytes:
    while len(self.buf) < length and not self.eof:
      if self.decompressor.needs_input:
        if self.req is not None:
          self.req.raise_for_status()

        try:
          compressed = next(self.it)
        except StopIteration:
          self.eof = True
          if self._urllib_resp is not None:
            self._urllib_resp.close()
          break
      else:
        compressed = b''

      self.buf += self.decompressor.decompress(compressed, max_length=length)

      if self.decompressor.eof:
        self.eof = True
        if self._urllib_resp is not None:
          self._urllib_resp.close()
        break

    result = self.buf[:length]
    self.buf = self.buf[length:]

    self.sha256.update(result)
    return result


def unsparsify(f: StreamingDecompressor) -> Generator[bytes, None, None]:
  # https://source.android.com/devices/bootloader/images#sparse-format
  magic = struct.unpack("I", f.read(4))[0]
  assert(magic == 0xed26ff3a)

  # Version
  major = struct.unpack("H", f.read(2))[0]
  minor = struct.unpack("H", f.read(2))[0]
  assert(major == 1 and minor == 0)

  f.read(2)  # file header size
  f.read(2)  # chunk header size

  block_sz = struct.unpack("I", f.read(4))[0]
  f.read(4)  # total blocks
  num_chunks = struct.unpack("I", f.read(4))[0]
  f.read(4)  # crc checksum

  for _ in range(num_chunks):
    chunk_type, out_blocks = SPARSE_CHUNK_FMT.unpack(f.read(12))

    if chunk_type == 0xcac1:  # Raw
      # TODO: yield in smaller chunks. Yielding only block_sz is too slow. Largest observed data chunk is 252 MB.
      yield f.read(out_blocks * block_sz)
    elif chunk_type == 0xcac2:  # Fill
      filler = f.read(4) * (block_sz // 4)
      for _ in range(out_blocks):
        yield filler
    elif chunk_type == 0xcac3:  # Don't care
      yield b""
    else:
      raise Exception("Unhandled sparse chunk type")


# noop wrapper with same API as unsparsify() for non sparse images
def noop(f: StreamingDecompressor) -> Generator[bytes, None, None]:
  while len(chunk := f.read(1024 * 1024)) > 0:
    yield chunk


def get_target_slot_number() -> int:
  current_slot = subprocess.check_output(["abctl", "--boot_slot"], encoding='utf-8').strip()
  return 1 if current_slot == "_a" else 0


def slot_number_to_suffix(slot_number: int) -> str:
  assert slot_number in (0, 1)
  return '_a' if slot_number == 0 else '_b'


def get_partition_path(target_slot_number: int, partition: dict) -> str:
  path = f"/dev/disk/by-partlabel/{partition['name']}"

  if partition.get('has_ab', True):
    path += slot_number_to_suffix(target_slot_number)

  return path


def get_raw_hash(path: str, partition_size: int) -> str:
  raw_hash = hashlib.sha256()
  pos, chunk_size = 0, 1024 * 1024

  with open(path, 'rb+') as out:
    while pos < partition_size:
      n = min(chunk_size, partition_size - pos)
      raw_hash.update(out.read(n))
      pos += n

  return raw_hash.hexdigest().lower()


def verify_partition(target_slot_number: int, partition: dict[str, str | int], force_full_check: bool = False) -> bool:
  full_check = partition['full_check'] or force_full_check
  path = get_partition_path(target_slot_number, partition)

  if not isinstance(partition['size'], int):
    return False

  partition_size: int = partition['size']

  if not isinstance(partition['hash_raw'], str):
    return False

  partition_hash: str = partition['hash_raw']

  if full_check:
    return get_raw_hash(path, partition_size) == partition_hash.lower()
  else:
    with open(path, 'rb+') as out:
      out.seek(partition_size)
      return out.read(64) == partition_hash.lower().encode()


def clear_partition_hash(target_slot_number: int, partition: dict) -> None:
  path = get_partition_path(target_slot_number, partition)
  with open(path, 'wb+') as out:
    partition_size = partition['size']

    out.seek(partition_size)
    out.write(b"\x00" * 64)
    os.sync()


def extract_compressed_image(target_slot_number: int, partition: dict, cloudlog):
  path = get_partition_path(target_slot_number, partition)
  downloader = StreamingDecompressor(partition['url'])

  with open(path, 'wb+') as out:
    # Flash partition
    last_p = 0
    raw_hash = hashlib.sha256()
    f = unsparsify if partition['sparse'] else noop
    for chunk in f(downloader):
      raw_hash.update(chunk)
      out.write(chunk)
      p = int(out.tell() / partition['size'] * 100)
      if p != last_p:
        last_p = p
        print(f"Installing {partition['name']}: {p}", flush=True)

    if raw_hash.hexdigest().lower() != partition['hash_raw'].lower():
      raise Exception(f"Raw hash mismatch '{raw_hash.hexdigest().lower()}'")

    if downloader.sha256.hexdigest().lower() != partition['hash'].lower():
      raise Exception("Uncompressed hash mismatch")

    if out.tell() != partition['size']:
      raise Exception("Uncompressed size mismatch")

    os.sync()


def flash_partition(target_slot_number: int, partition: dict, cloudlog, standalone=False):
  cloudlog.info(f"Downloading and writing {partition['name']}")

  if verify_partition(target_slot_number, partition):
    cloudlog.info(f"Already flashed {partition['name']}")
    return

  # Clear hash before flashing in case we get interrupted
  full_check = partition['full_check']
  if not full_check:
    clear_partition_hash(target_slot_number, partition)

  path = get_partition_path(target_slot_number, partition)

  extract_compressed_image(target_slot_number, partition, cloudlog)

  # Write hash after successful flash
  if not full_check:
    with open(path, 'wb+') as out:
      out.seek(partition['size'])
      out.write(partition['hash_raw'].lower().encode())


def _is_tici() -> bool:
  try:
    with open("/sys/firmware/devicetree/base/model") as f:
      return "tici" in f.read().strip("\x00")
  except OSError:
    return False


def _validate_tici_manifest(manifest_path: str, cloudlog=None) -> list[dict]:
  def _reject(msg: str) -> RuntimeError:
    if cloudlog is not None:
      cloudlog.error(msg)
    return RuntimeError(msg)

  try:
    with open(manifest_path) as f:
      update = json.load(f)
  except (OSError, json.JSONDecodeError) as e:
    raise _reject(f"Refusing AGNOS OTA on comma 3 (tici): failed to load manifest '{manifest_path}': {e}") from e

  if not isinstance(update, list) or len(update) == 0:
    raise _reject(f"Refusing AGNOS OTA on comma 3 (tici): manifest '{manifest_path}' must be a non-empty list")

  disallowed = []
  non_ab = []
  for idx, partition in enumerate(update):
    if not isinstance(partition, dict):
      raise _reject(f"Refusing AGNOS OTA on comma 3 (tici): manifest entry {idx} in '{manifest_path}' is not an object")
    name = partition.get("name")
    if not isinstance(name, str) or name not in TICI_ALLOWED_PARTITIONS:
      disallowed.append(repr(name))
    if partition.get("has_ab") is not True:
      non_ab.append(repr(name))

  if disallowed:
    raise _reject(
      f"Refusing AGNOS OTA on comma 3 (tici): manifest '{manifest_path}' contains disallowed partitions " +
      f"{', '.join(disallowed)} (allowed: {sorted(TICI_ALLOWED_PARTITIONS)}); set ALLOW_TICI_AGNOS_OTA=1 to override"
    )

  if non_ab:
    raise _reject(
      f"Refusing AGNOS OTA on comma 3 (tici): manifest '{manifest_path}' contains non-A/B partitions " +
      f"{', '.join(non_ab)}; set ALLOW_TICI_AGNOS_OTA=1 to override"
    )

  return update


def _load_manifest(manifest_path: str, cloudlog=None) -> list[dict]:
  if _is_tici() and os.environ.get("ALLOW_TICI_AGNOS_OTA") != "1":
    return _validate_tici_manifest(manifest_path, cloudlog)
  with open(manifest_path) as f:
    return json.load(f)


def swap(manifest_path: str, target_slot_number: int, cloudlog) -> None:
  update = _load_manifest(manifest_path, cloudlog)
  for partition in update:
    if not partition.get('full_check', False):
      clear_partition_hash(target_slot_number, partition)

  while True:
    out = subprocess.check_output(f"abctl --set_active {target_slot_number}", shell=True, stderr=subprocess.STDOUT, encoding='utf8')
    if ("No such file or directory" not in out) and ("lun as boot lun" in out):
      cloudlog.info(f"Swap successful {out}")
      break
    else:
      cloudlog.error(f"Swap failed {out}")


def flash_agnos_update(manifest_path: str, target_slot_number: int, cloudlog, standalone=False) -> None:
  update = _load_manifest(manifest_path, cloudlog)

  cloudlog.info(f"Target slot {target_slot_number}")

  # set target slot as unbootable
  subprocess.run(f"abctl --set_unbootable {target_slot_number}", shell=True)

  for partition in update:
    success = False

    for retries in range(10):
      try:
        flash_partition(target_slot_number, partition, cloudlog, standalone)
        success = True
        break

      except DOWNLOAD_EXCEPTIONS:
        cloudlog.exception("Failed")
        cloudlog.info(f"Failed to download {partition['name']}, retrying ({retries})")
        time.sleep(10)

    if not success:
      cloudlog.info(f"Failed to flash {partition['name']}, aborting")
      raise Exception("Maximum retries exceeded")

  cloudlog.info(f"AGNOS ready on slot {target_slot_number}")


def verify_agnos_update(manifest_path: str, target_slot_number: int) -> bool:
  update = _load_manifest(manifest_path)
  return all(verify_partition(target_slot_number, partition) for partition in update)


if __name__ == "__main__":
  import argparse
  import logging

  default_manifest = AGNOS_TICI_MANIFEST_FILE if _is_tici() else AGNOS_MANIFEST_FILE
  parser = argparse.ArgumentParser(description="Flash and verify AGNOS update",
                                   formatter_class=argparse.ArgumentDefaultsHelpFormatter)

  parser.add_argument("--verify", action="store_true", help="Verify and perform swap if update ready")
  parser.add_argument("--swap", action="store_true", help="Verify and perform swap, downloads if necessary")
  parser.add_argument("manifest", nargs="?", default=default_manifest, help="Manifest json")
  args = parser.parse_args()

  logging.basicConfig(level=logging.INFO)
  logger = logging.getLogger("agnos")

  if _is_tici() and os.environ.get("ALLOW_TICI_AGNOS_OTA") != "1":
    _validate_tici_manifest(args.manifest, logger)

  target_slot_number = get_target_slot_number()
  if args.verify:
    if verify_agnos_update(args.manifest, target_slot_number):
      swap(args.manifest, target_slot_number, logger)
      sys.exit(0)
    sys.exit(1)
  elif args.swap:
    while not verify_agnos_update(args.manifest, target_slot_number):
      logger.error("Verification failed. Flashing AGNOS")
      flash_agnos_update(args.manifest, target_slot_number, logger, standalone=True)

    logger.warning(f"Verification succeeded. Swapping to slot {target_slot_number}")
    swap(args.manifest, target_slot_number, logger)
  else:
    flash_agnos_update(args.manifest, target_slot_number, logger, standalone=True)
