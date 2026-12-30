#!/usr/bin/env python3
import unittest

from panda import Panda, PandaDFU, McuType


class FakeHandle:
  def __init__(self, hw_type, bcd):
    self.hw_type = hw_type
    self.bcd = bcd

  def controlRead(self, *args):
    return self.hw_type

  def get_bcd_device(self):
    return self.bcd


class TestMcuType(unittest.TestCase):
  def _panda(self, hw_type, bcd=0x2300, bootstub=True):
    p = Panda.__new__(Panda)
    p._handle_open = False
    p._handle = FakeHandle(hw_type, bcd)
    p.bootstub = bootstub
    return p

  def test_type_endpoint(self):
    for bootstub in (False, True):
      for hw_type in Panda.SUPPORTED_DEVICES:
        p = self._panda(hw_type, bootstub=bootstub)
        assert p.get_type() == hw_type
        assert p.get_mcu_type() == (McuType.F4 if hw_type == Panda.HW_TYPE_DOS else McuType.H7)

  def test_old_dos_bootstubs(self):
    no_type = self._panda(Panda.NO_HW_TYPE_ENDPOINT)
    assert no_type.get_mcu_type() == McuType.F4

    only_bcd = self._panda(Panda.NO_HW_TYPE_ENDPOINT, bcd=0x0600)
    assert only_bcd.get_type() == Panda.HW_TYPE_DOS
    assert only_bcd.get_mcu_type() == McuType.F4

  def test_dfu_serial_without_link(self):
    # recover() asks for it after the panda was put into DFU
    p = self._panda(Panda.HW_TYPE_DOS)
    p._serial = "0123456789abcdef01234567"
    p._mcu_type = McuType.F4
    p._handle = None
    assert p.get_dfu_serial() == PandaDFU.st_serial_to_dfu_serial(p._serial, McuType.F4)


if __name__ == "__main__":
  unittest.main()
