import unittest
from enum import IntFlag

from opendbc.sunnypilot.car.hyundai.lead_data_ext import LEAD_DISTANCE_MAX, LeadDataCarController, CanLeadData, CanFdLeadData, \
  is_following_lead
from opendbc.car import structs
from opendbc.car.hyundai.values import HyundaiFlags


def make_carparams(flags: IntFlag = HyundaiFlags.LEGACY):
  cp = structs.CarParams()
  cp.carFingerprint = "HYUNDAI_SONATA"
  cp.flags = flags.value
  return cp


def make_carcontrolsp(leadDistance=10.0, leadRelSpeed=0.0, leadVisible=True):
  c = structs.CarControlSP()
  c.leadOne.dRel = leadDistance
  c.leadOne.vRel = leadRelSpeed
  c.leadOne.status = leadVisible
  return c


class TestLeadDataCarController(unittest.TestCase):
  def test_update_object_gap(self):
    ctrl = LeadDataCarController(make_carparams())
    # Initial value should be 0
    self.assertEqual(ctrl.object_gap, 0)

    # Set to 15 (should become 2 after hysteresis)
    for _ in range(ctrl.LEAD_HYSTERESIS_FRAMES):
      ctrl._update_object_gap(15)
    self.assertEqual(ctrl.object_gap, 2)

    # Set to 22 (should become 3 after hysteresis)
    for _ in range(ctrl.LEAD_HYSTERESIS_FRAMES):
      ctrl._update_object_gap(22)
    self.assertEqual(ctrl.object_gap, 3)

    # Set to 0 (should become 0 after hysteresis)
    for _ in range(ctrl.LEAD_HYSTERESIS_FRAMES):
      ctrl._update_object_gap(0)
    self.assertEqual(ctrl.object_gap, 0)

  def test_update_lead_visible_hysteresis(self):
    ctrl = LeadDataCarController(make_carparams())
    ctrl._update_lead_visible_hysteresis(True)
    self.assertIsInstance(ctrl.lead_visible, bool)
    ctrl._update_lead_visible_hysteresis(False)
    self.assertIsInstance(ctrl.lead_visible, bool)

  def test_update(self):
    ctrl = LeadDataCarController(make_carparams())
    sp = make_carcontrolsp(leadDistance=25, leadRelSpeed=-0.5, leadVisible=True)
    ctrl.update_lead_data(sp)
    self.assertEqual(ctrl.lead_distance, 25)
    self.assertEqual(ctrl.lead_rel_speed, -0.5)
    self.assertIsInstance(ctrl.lead_visible, bool)

  def test_lead_data_can(self):
    ctrl = LeadDataCarController(make_carparams())
    ctrl.object_gap = 1
    ctrl.lead_distance = 10
    ctrl.lead_rel_speed = -0.3
    ctrl.lead_visible = True
    ld = ctrl.lead_data
    self.assertIsInstance(ld, CanLeadData)
    self.assertEqual(ld.object_rel_gap, 2)

  def test_lead_data_canfd(self):
    ctrl = LeadDataCarController(make_carparams(HyundaiFlags.CANFD))
    ctrl.object_gap = 1
    ctrl.lead_distance = 10
    ctrl.lead_rel_speed = 1.0
    ctrl.lead_visible = True
    ld = ctrl.lead_data
    self.assertIsInstance(ld, CanFdLeadData)
    self.assertEqual(ld.object_rel_gap, 1)

  def test_lead_distance_smoothed_canfd(self):
    ctrl = LeadDataCarController(make_carparams(HyundaiFlags.CANFD))
    self.assertEqual(ctrl.lead_data.lead_distance, LEAD_DISTANCE_MAX)
    sent = []
    for i in range(200):
      ctrl.update_lead_data(make_carcontrolsp(leadDistance=27.0 if i % 2 else 28.0))
      sent.append(ctrl.lead_data.lead_distance)
    self.assertTrue(26.9 < sent[-1] < 28.1)
    self.assertLess(max(sent[-50:]) - min(sent[-50:]), 0.2)
    for _ in range(90):
      ctrl.update_lead_data(make_carcontrolsp(leadDistance=50.0))
    self.assertLess(ctrl.lead_data.lead_distance, 28.1)
    for _ in range(20):
      ctrl.update_lead_data(make_carcontrolsp(leadDistance=50.0))
    self.assertEqual(ctrl.lead_data.lead_distance, 50.0)
    for _ in range(ctrl.lead_off_frames):
      ctrl.update_lead_data(make_carcontrolsp(leadVisible=False))
    self.assertEqual(ctrl.lead_data.lead_distance, LEAD_DISTANCE_MAX)

  def test_is_following_lead(self):
    self.assertFalse(is_following_lead(25.0, 25.5, 3, 80.0))
    self.assertTrue(is_following_lead(25.0, 26.5, 3, 80.0))
    self.assertTrue(is_following_lead(25.0, 25.5, 3, 45.0))


class TestCameraSccLeadHud(unittest.TestCase):
  def test_desired_follow_distance_matches_long_mpc(self):
    from opendbc.sunnypilot.car.hyundai.lead_data_ext import desired_follow_distance
    self.assertAlmostEqual(desired_follow_distance(20.0, 2), 1.45 * 20 + 6.0)
    self.assertAlmostEqual(desired_follow_distance(20.0, 1), 1.25 * 20 + 6.0)
    self.assertAlmostEqual(desired_follow_distance(20.0, 3), 1.45 * 20 + 6.0)
    self.assertAlmostEqual(desired_follow_distance(0.0, 2), 6.0)
    self.assertEqual(desired_follow_distance(200.0, 2), 204.6)

  def test_smoothing_all_canfd(self):
    for flags in (HyundaiFlags.CANFD, HyundaiFlags.CANFD | HyundaiFlags.CANFD_CAMERA_SCC):
      CP = structs.CarParams()
      CP.flags = int(flags)
      lead = LeadDataCarController(CP)
      self.assertTrue(lead.lead_distance_smooth)
      self.assertEqual(lead.lead_data.lead_distance, 204.6)
    self.assertFalse(LeadDataCarController(make_carparams()).lead_distance_smooth)

  def test_target_distance_rate_limited(self):
    from types import SimpleNamespace
    from opendbc.car import DT_CTRL
    from opendbc.sunnypilot.car.hyundai.lead_data_ext import TARGET_DISTANCE_RATE
    CP = structs.CarParams()
    CP.flags = int(HyundaiFlags.CANFD)
    ctrl = LeadDataCarController(CP)

    def step(enabled, bars, v_ego=20.0):
      CC = SimpleNamespace(enabled=enabled, actuators=SimpleNamespace(accel=0.0), hudControl=SimpleNamespace(setSpeed=20.0, leadDistanceBars=bars))
      ctrl.update_lead_data(make_carcontrolsp(), v_ego, CC)
      return ctrl.lead_data.target_distance

    self.assertEqual(step(False, 2), 204.6)
    # shows and hides at once
    self.assertAlmostEqual(step(True, 2), 35.0)
    self.assertEqual(step(False, 2), 204.6)
    self.assertAlmostEqual(step(True, 2), 35.0)
    # 1.45 -> 1.25 s at 20 m/s: 4 m at 60 m/s
    step_m = TARGET_DISTANCE_RATE * DT_CTRL
    self.assertAlmostEqual(step(True, 1), 35.0 - step_m)
    for _ in range(10):
      step(True, 1)
    self.assertAlmostEqual(ctrl.target_distance, 31.0)

  def test_camera_scc_acc_control(self):
    from opendbc.can import CANPacker, CANParser
    from opendbc.car.hyundai.hyundaicanfd import CanBus, create_acc_control
    from types import SimpleNamespace
    packer = CANPacker("hyundai_canfd_generated")
    tuning = SimpleNamespace(stopping=False, actual_accel=0.0, jerk_lower=0, jerk_upper=0, comfort_band_upper=0, comfort_band_lower=0)
    hud = SimpleNamespace(leadDistanceBars=2, setSpeed=20.0)
    CAN = CanBus(None, {0: {}, 1: {}, 2: {}})
    parser = CANParser("hyundai_canfd_generated", [("SCC_CONTROL", 50)], CAN.ECAN)

    def send(enabled, main_on, gas, lead, camera_scc=True):
      lead.target_distance = 35.0 if enabled else 204.6
      msg = create_acc_control(packer, CAN, enabled, 0, 0, False, gas, 100, hud, lead, main_on, tuning, camera_scc=camera_scc)
      parser.update([(0, [msg])])
      return parser.vl["SCC_CONTROL"]

    # target 1.45 * 20 + 6 = 35 m; a closing lead inside it is being followed
    lead = CanFdLeadData(3, 30.3, -1.0, True, lead_following=True)
    for enabled, main_on, gas, obj_sta, target, gap, bars in ((True, True, False, 2, 35.0, 3, 2), (False, True, False, 1, 204.6, 0, 4),
                                                             (True, True, True, 1, 35.0, 3, 2), (False, False, False, 0, 204.6, 0, 0)):
      vl = send(enabled, main_on, gas, lead)
      self.assertEqual(vl["SCC_ObjSta"], obj_sta)
      self.assertAlmostEqual(vl["TARGET_DISTANCE"], target, places=1)
      self.assertAlmostEqual(vl["ACC_ObjDist"], 30.3, places=1)
      self.assertEqual(vl["ZEROS_6"], 0x100)
      self.assertEqual(vl["ObjGap"], gap)
      self.assertEqual(vl["DISTANCE_SETTING"], bars)

    # far, pulling away, at set speed, not braking: seen, not followed
    self.assertEqual(send(True, True, False, CanFdLeadData(5, 60.0, 1.0, True))["SCC_ObjSta"], 1)
    self.assertEqual(send(True, True, False, CanFdLeadData(0, 204.6, 0.0, False))["SCC_ObjSta"], 0)

    # HDA2 and other non camera SCC: same line, icon and bars
    vl = send(True, True, False, CanFdLeadData(3, 30.3, -1.0, True, lead_following=True), camera_scc=False)
    self.assertEqual((vl["SCC_ObjSta"], vl["DISTANCE_SETTING"], vl["ObjGap"], vl["ZEROS_6"]), (2, 2, 0, 0))
    self.assertAlmostEqual(vl["TARGET_DISTANCE"], 35.0, places=1)

  def test_ccnc_lead_hud(self):
    from opendbc.can import CANPacker
    from opendbc.car.hyundai.hyundaicanfd import CanBus
    from opendbc.sunnypilot.car.hyundai.ccnc import create_ccnc_0x161, create_ccnc_0x162
    from types import SimpleNamespace
    packer = CANPacker("hyundai_canfd_generated")
    CAN = CanBus(None, {0: {}, 1: {}, 2: {}})
    msg_161 = {s: 0 for s in packer.dbc.name_to_msg["CCNC_0x161"].sigs}
    msg_162 = {s: 0 for s in packer.dbc.name_to_msg["CCNC_0x162"].sigs}
    hud = SimpleNamespace(leadDistanceBars=2)
    from opendbc.can import CANParser
    parser = CANParser("hyundai_canfd_generated", [("CCNC_0x161", 20), ("CCNC_0x162", 20)], CAN.ECAN)

    def send(enabled, main_on, lead):
      msgs = [create_ccnc_0x161(packer, CAN, 0, msg_161, enabled, enabled, False, True, main_on, False, hud, 60, lead, False),
              create_ccnc_0x162(packer, CAN, msg_162, enabled, True, main_on, False, lead)]
      parser.update([(0, msgs)])
      return parser.vl["CCNC_0x161"], parser.vl["CCNC_0x162"]

    seen = CanFdLeadData(5, 60.0, 1.0, True, lead_following=False, target_distance=35.0)
    v161, v162 = send(True, True, seen)
    self.assertEqual((v161["DISTANCE_LEAD"], v162["LEAD"], v161["DISTANCE"]), (1, 1, 2))
    self.assertAlmostEqual(v161["TARGET_DISTANCE"], 35.0, places=1)
    self.assertAlmostEqual(v162["LEAD_DISTANCE"], 60.0, places=1)
    followed = CanFdLeadData(3, 30.3, -1.0, True, lead_following=True, target_distance=35.0)
    v161, v162 = send(True, True, followed)
    self.assertEqual((v161["DISTANCE_LEAD"], v162["LEAD"]), (2, 2))
    v161, v162 = send(False, True, CanFdLeadData(3, 30.3, -1.0, True))
    self.assertEqual((v161["DISTANCE_LEAD"], v162["LEAD"], v161["DISTANCE"]), (1, 1, 4))

  def test_camera_scc_following_held(self):
    from types import SimpleNamespace
    CP = structs.CarParams()
    CP.flags = int(HyundaiFlags.CANFD | HyundaiFlags.CANFD_CAMERA_SCC)
    ctrl = LeadDataCarController(CP)

    def step(distance, rel_speed, accel):
      CC = SimpleNamespace(enabled=True, actuators=SimpleNamespace(accel=accel), hudControl=SimpleNamespace(setSpeed=20.0, leadDistanceBars=2))
      ctrl.update_lead_data(make_carcontrolsp(distance, rel_speed, True), 20.0, CC)
      return ctrl.lead_data.lead_following

    # target 35 m at 20 m/s: closing inside it is followed, far and pulling away at set speed is not
    # a change shows after LEAD_HYSTERESIS_FRAMES in a row; a shorter blip is held
    for _ in range(ctrl.LEAD_HYSTERESIS_FRAMES - 1):
      self.assertFalse(step(30.0, -1.0, -0.5))
    self.assertTrue(step(30.0, -1.0, -0.5))
    for _ in range(ctrl.LEAD_HYSTERESIS_FRAMES - 1):
      self.assertTrue(step(60.0, 1.0, 0.2))
    self.assertTrue(step(30.0, -1.0, -0.5))
    for _ in range(ctrl.LEAD_HYSTERESIS_FRAMES - 1):
      self.assertTrue(step(60.0, 1.0, 0.2))
    self.assertFalse(step(60.0, 1.0, 0.2))

  def test_camera_scc_object_gap_by_headway(self):
    CP = structs.CarParams()
    CP.flags = int(HyundaiFlags.CANFD | HyundaiFlags.CANFD_CAMERA_SCC)
    ctrl = LeadDataCarController(CP)
    # headway past 4 m at 20 m/s: 1.0 s, 1.2 s, 1.5 s, 2.5 s
    for distance, gap in ((24.0, 2), (28.0, 3), (34.0, 4), (54.0, 5), (0, 0)):
      for _ in range(ctrl.LEAD_HYSTERESIS_FRAMES):
        ctrl._update_object_gap(distance, 20.0)
      self.assertEqual(ctrl.object_gap, gap)
