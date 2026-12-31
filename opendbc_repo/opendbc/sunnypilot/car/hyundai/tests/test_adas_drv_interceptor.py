"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import unittest

from opendbc.can import CANPacker
from opendbc.car import Bus, gen_empty_fingerprint, structs
from opendbc.car.hyundai.hyundaicanfd import CanBus
from opendbc.car.hyundai.interface import CarInterface
from opendbc.car.hyundai.values import CAR, DBC, HyundaiFlags
from opendbc.safety.tests.libsafety import libsafety_py
from opendbc.sunnypilot.car.hyundai.values import HyundaiFlagsSP

ACAN, ECAN = 0, 1


class TestAdasDrvInterceptor(unittest.TestCase):
  def _interface(self, heartbeat_buses, lka_steering=True, long=False, ccnc=False):
    fingerprint = gen_empty_fingerprint()
    if lka_steering:
      fingerprint[CanBus(None, fingerprint).CAM] = {0x50: 16}
    fingerprint[ECAN] = {0x1CF: 8, **({0x161: 32, 0x162: 32} if ccnc else {})}
    for bus in heartbeat_buses:
      fingerprint[bus][0x1258] = 64
    CP = CarInterface.get_params(CAR.HYUNDAI_IONIQ_5, fingerprint, [], long, False, False)
    CP_SP = CarInterface.get_params_sp(CP, CAR.HYUNDAI_IONIQ_5, fingerprint, [], long, False, False)
    return CarInterface(CP, CP_SP)

  def test_detection(self):
    interceptor, alt_routing = HyundaiFlagsSP.ADAS_ECU_INTERCEPTOR, HyundaiFlagsSP.ALT_ROUTING
    for buses, lka_steering, flags in (((), True, 0), ((ACAN,), True, interceptor), ((ECAN,), True, interceptor | alt_routing),
                                       ((ACAN, ECAN), True, interceptor), ((ECAN,), False, 0)):
      with self.subTest(buses=buses, lka_steering=lka_steering):
        CI = self._interface(buses, lka_steering)
        self.assertEqual(flags, CI.CP_SP.flags & (interceptor | alt_routing))

  def test_opt_msg(self):
    for bus in (ACAN, ECAN):
      for long in (False, True):
        with self.subTest(bus=bus, long=long):
          CI = self._interface((bus,), long=long)
          CI.update([])
          sends = CI.apply(structs.CarControl().as_reader(), structs.CarControlSP(), 0)[1]
          self.assertEqual([(bus, 0x4F if long else 0x03)], [(src, dat[7]) for addr, dat, src in sends if addr == 0x1256])

  def test_angle_steering(self):
    car = CAR.GENESIS_GV80_2025
    safety = libsafety_py.libsafety
    self.addCleanup(safety.set_current_safety_param_sp, 0)

    for bus in (ACAN, ECAN):
      for long in (False, True):
        with self.subTest(bus=bus, long=long):
          fingerprint = gen_empty_fingerprint()
          fingerprint[2] = {0x110: 32}
          fingerprint[bus][0x1258] = 64
          CP = CarInterface.get_params(car, fingerprint, [], long, False, False)
          CP_SP = CarInterface.get_params_sp(CP, car, fingerprint, [], long, False, False)
          self.assertEqual(long, CP.openpilotLongitudinalControl)
          self.assertTrue(CP.flags & HyundaiFlags.CANFD_LKA_STEER_MSG_ALT)
          self.assertTrue(CP_SP.flags & HyundaiFlagsSP.CCNC)

          safety.set_current_safety_param_sp(CP_SP.safetyParam)
          safety.set_safety_hooks(structs.CarParams.SafetyModel.hyundaiCanfd, CP.safetyConfigs[-1].safetyParam)
          safety.init_tests()
          safety.set_controls_allowed(True)

          CI = CarInterface(CP, CP_SP)
          CC = structs.CarControl(enabled=True, latActive=True, longActive=long).as_reader()
          sent = set()
          for i in range(10):
            CI.update([])
            for addr, dat, src in CI.apply(CC, structs.CarControlSP(), i * 10_000_000)[1]:
              sent.add((addr, src))
              self.assertTrue(safety.safety_tx_hook(libsafety_py.make_CANPacket(addr, src, dat)), hex(addr))
          expected = {(0xCB, ECAN), (0x110, ACAN), (0x161, ECAN), (0x162, ECAN), (0x1256, bus)}
          self.assertEqual(expected | ({(0x1A0, ECAN)} if long else set()), sent)

  def test_parser(self):
    for ccnc, msg, attr in ((True, "CCNC_0x161", "msg_161"), (False, "LFAHDA_CLUSTER", "msg_1e0")):
      for bus, offset in ((ACAN, 0), (ECAN, 0x2000)):
        with self.subTest(msg=msg, bus=bus):
          CI = self._interface((bus,), ccnc=ccnc)
          packer = CANPacker(DBC[CI.CP.carFingerprint][Bus.pt])
          for i, (src, off) in enumerate(((bus, offset), (ACAN, 0x2000), (ECAN, 0), (2, offset))):
            addr, dat, _ = packer.make_can_msg(msg, src, {"LFA_ICON": 2 if i == 0 else 1})
            CI.update([(i + 1, [(addr + off, dat, src)])])
          self.assertEqual(2, getattr(CI.CS, attr)["LFA_ICON"])


if __name__ == "__main__":
  unittest.main()
