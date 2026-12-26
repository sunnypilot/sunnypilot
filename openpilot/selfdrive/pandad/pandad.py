#!/usr/bin/env python3
# simple pandad wrapper that updates the panda first
import os
import usb1
import time
import signal
import struct
import subprocess

from panda import Panda, PandaDFU, PandaProtocolMismatch, McuType, FW_PATH
from openpilot.common.basedir import BASEDIR
from openpilot.common.params import Params
from openpilot.common.hardware import HARDWARE
from openpilot.common.swaglog import cloudlog

from openpilot.sunnypilot.selfdrive.pandad.rivian_long_flasher import flash_rivian_long

# Legacy comma 3 internal STM32F413 panda (dos) constants — kept local so panda/ submodule stays untouched.
HW_TYPE_DOS = b'\x06'
HEALTH_V16_STRUCT = struct.Struct("<IIIIIIIIBBBBBHBBBHfBBHBHHB")
assert HEALTH_V16_STRUCT.size == 58


def _dos_heartbeat_lost(p: Panda) -> bool:
  dat = p._handle.controlRead(Panda.REQUEST_IN, 0xd2, 0, 0, HEALTH_V16_STRUCT.size)
  if len(dat) < HEALTH_V16_STRUCT.size:
    return False
  fields = HEALTH_V16_STRUCT.unpack(dat[:HEALTH_V16_STRUCT.size])
  return bool(fields[16])  # heartbeat_lost_pkt


def get_expected_signature() -> bytes:
  fn = os.path.join(FW_PATH, McuType.H7.config.app_fn)
  return Panda.get_signature_from_firmware(fn)

def flash_panda(panda_serial: str):
  panda = Panda(panda_serial)

  if panda.get_type() == HW_TYPE_DOS:
    if panda.bootstub:
      cloudlog.error(f"comma 3 (tici) dos panda {panda_serial} stuck in bootstub; refusing to flash H7 firmware onto F4 MCU")
      panda.close()
      time.sleep(1.0)
      raise RuntimeError("comma 3 (tici) dos panda stuck in bootstub")
    cloudlog.info("legacy comma 3 (dos) panda detected; keeping unmodified stock F4 firmware")
    panda.close()
    return

  # skip flashing if the detected panda is not supported
  if panda.get_type() not in Panda.SUPPORTED_DEVICES:
    cloudlog.warning(f"Panda {panda_serial} is not supported (hw_type: {panda.get_type()}), skipping flash...")
    panda.close()
    return

  fw_signature = get_expected_signature()
  internal_panda = panda.is_internal()

  panda_version = "bootstub" if panda.bootstub else panda.get_version()
  panda_signature = b"" if panda.bootstub else panda.get_signature()
  cloudlog.warning(f"Panda {panda_serial} connected, version: {panda_version}, signature {panda_signature.hex()[:16]}, expected {fw_signature.hex()[:16]}")

  if panda.bootstub or panda_signature != fw_signature:
    cloudlog.info("Panda firmware out of date, update required")
    panda.flash()
    cloudlog.info("Done flashing")

  if panda.bootstub:
    bootstub_version = panda.get_version()
    cloudlog.info(f"Flashed firmware not booting, flashing development bootloader. {bootstub_version=}, {internal_panda=}")
    if internal_panda:
      HARDWARE.recover_internal_panda()
    panda.recover(reset=(not internal_panda))
    cloudlog.info("Done flashing bootstub")

  if panda.bootstub:
    cloudlog.info("Panda still not booting, exiting")
    raise AssertionError

  panda_signature = panda.get_signature()
  if panda_signature != fw_signature:
    cloudlog.info("Version mismatch after flashing, exiting")
    raise AssertionError

  panda.close()


def check_panda_support(panda_serials: list[str]) -> list[str]:
  spi_serials = set() if HARDWARE.get_device_type() == "tici" else set(Panda.spi_list())
  for serial in panda_serials:
    if serial in spi_serials:
      return [serial]

  for serial in panda_serials:
    panda = Panda(serial)
    is_internal = panda.is_internal() or panda.get_type() == HW_TYPE_DOS
    panda.close()
    if is_internal:
      return [serial]

  return []


def main() -> None:
  # signal pandad to close the relay and exit
  def signal_handler(signum, frame):
    cloudlog.info(f"Caught signal {signum}, exiting")
    nonlocal do_exit
    do_exit = True
    if process is not None:
      process.send_signal(signal.SIGINT)

  process = None
  do_exit = False
  signal.signal(signal.SIGINT, signal_handler)

  # check health for lost heartbeat
  try:
    for s in Panda.list():
      with Panda(s) as p:
        if p.get_type() == HW_TYPE_DOS:
          if not p.bootstub and _dos_heartbeat_lost(p):
            Params().put_bool("PandaHeartbeatLost", True, block=True)
            cloudlog.event("heartbeat lost", deviceState={"hw_type": "dos"})
          continue
        health = p.health()
        if p.is_internal() and health["heartbeat_lost"]:
          Params().put_bool("PandaHeartbeatLost", True, block=True)
          cloudlog.event("heartbeat lost", deviceState=health)
  except Exception:
    cloudlog.exception("pandad.uncaught_exception")

  is_tici = HARDWARE.get_device_type() == "tici"
  count = 0
  while not do_exit:
    try:
      cloudlog.event("pandad.flash_and_connect", count=count)
      if is_tici:
        # Never enter DFU or flash H7 firmware onto comma 3's STM32F413 (dos) MCU
        HARDWARE.reset_internal_panda()
        # allow USB disconnect to settle before polling for re-enumeration (~1-3s)
        time.sleep(0.2)
        if not Panda.wait_for_panda(None, timeout=5):
          cloudlog.error("comma 3 (tici) dos panda not ready; refusing to flash H7 firmware onto F4 MCU")
          time.sleep(1.0)
          count += 1
          continue
      else:
        if (count % 2) == 0:
          HARDWARE.reset_internal_panda()
        else:
          HARDWARE.recover_internal_panda()

        # Flash all Pandas in DFU mode
        for serial in PandaDFU.list():
          cloudlog.info(f"Panda in DFU mode found, flashing recovery {serial}")
          PandaDFU(serial).recover()
          time.sleep(1)
      count += 1

      panda_serials = Panda.list()
      if len(panda_serials):
        # custom flasher for xnor's Rivian Longitudinal Upgrade Kit
        flash_rivian_long(panda_serials)
        # find the internal supported panda (e.g. skip external Black Panda)
        panda_serials = check_panda_support(panda_serials)

        assert len(panda_serials) == 1
        cloudlog.info(f"{len(panda_serials)} panda found, connecting - {panda_serials}")
        flash_panda(panda_serials[0])

        # run real pandad
        os.environ['MANAGER_DAEMON'] = 'pandad'
        process = subprocess.Popen(["./pandad"], cwd=os.path.join(BASEDIR, "openpilot/selfdrive/pandad"))
        process.wait()
    # TODO: wrap all panda exceptions in a base panda exception
    except usb1.USBError:
      # a panda was disconnected while setting everything up. let's try again
      cloudlog.exception("Panda USB exception while setting up")
    except PandaProtocolMismatch:
      cloudlog.exception("pandad.protocol_mismatch")
    except Exception:
      cloudlog.exception("pandad.uncaught_exception")


if __name__ == "__main__":
  main()
