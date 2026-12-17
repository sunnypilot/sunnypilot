"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from tinygrad.runtime.support.system import USBPCIDevice
from tinygrad.runtime.support.usb import USB3


def main():
  bridges = USB3.list_devices(0xADD1, 0x0001) + USB3.list_devices(0x3801, 0x0001)
  if not bridges:
    raise SystemExit("no chestnut bridge")
  print(f"{USBPCIDevice('CHESTNUT', *bridges[0]).read_config(0, 2):#x}")


if __name__ == "__main__":
  main()
