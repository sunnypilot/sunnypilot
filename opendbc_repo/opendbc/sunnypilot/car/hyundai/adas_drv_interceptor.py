"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from collections.abc import Callable
import copy
from enum import StrEnum

from opendbc.can import CANPacker
from opendbc.can.parser import CANParser
from opendbc.car import DT_CTRL, Bus, structs
from opendbc.car.hyundai.hyundaicanfd import CanBus
from opendbc.car.hyundai.values import HyundaiFlags
from opendbc.sunnypilot.car.hyundai.lead_data_ext import LEAD_DISTANCE_MAX
from opendbc.sunnypilot.car.hyundai.lfa_alt import ACI_INACTIVE, create_lfa_alt
from opendbc.sunnypilot.car.hyundai.values import HyundaiFlagsSP

LFA_PRESS_FRAMES = 2  # 20 ms
LFA_PRESS_PERIOD = 50  # 0.5 s
HUD_TIMEOUT_FRAMES = 15  # 150 ms
LC_FUNC_ERROR = 7
ALT_ROUTING_OFFSET = 0x2000
SCC_LAT_POS_SCALE = 0.2  # m
SCC_LAT_POS_OFFSET = -20.0  # m
ADRV_0X1EA_SLOTS = {
  "FRONT_LEFT": {"NEW_SIGNAL_2": 0, "NEW_SIGNAL_3": 0, "NEW_SIGNAL_23": 0, "NEW_SIGNAL_4": 0, "NEW_SIGNAL_25": 0},
  "FRONT_RIGHT": {"NEW_SIGNAL_6": 0, "NEW_SIGNAL_7": 0, "NEW_SIGNAL_27": 0, "NEW_SIGNAL_8": 0, "NEW_SIGNAL_28": 0, "NEW_SIGNAL_9": 0},
}


def create_intercept_msg(packer, bus, long_enabled):
  values = {
    "REQUESTED_SAFETY_MODE": 5,
    "REQUESTED_SAFETY_PARAM": 1,
    "FEATURE_1": 1,
    "FEATURE_2": 1,
    "FEATURE_NAV_SEGMENT": 1 if long_enabled else 0,
    "FEATURE_NAV_SEGMENT_UPDATE": 1 if long_enabled else 0,
    "FEATURE_NAV_PROFILE": 1 if long_enabled else 0,
  }

  return packer.make_can_msg("ADAS_DRV_INTERCEPT_OPT", bus, values)


def create_lfa(packer, CAN, lfa, enabled, lat_active, apply_torque, lfa_button):
  values = {k: v for k, v in lfa.items() if k != "COUNTER"}

  values.update({
    "LKA_SysIndReq": 2 if enabled else 1,
    "StrTqReqVal": apply_torque,
    "ActToiSta": 1 if lat_active else 0,
    "ToiFltSta": 0,
    "LKA_SysWrn": 0,
    "LKA_HndsoffSnd": 0,
    "LKA_StrSnd": 0,
    "FCA_ESA_CtrlSta": 0,
    "Damping_Gain": 100,
    "LFA_BUTTON": 1 if lfa_button else 0,
  })

  return packer.make_can_msg("LFA", CAN.ECAN, values)


def create_lkas(packer, CP, CAN, lkas, lat_active, apply_torque, lfa_button):
  values = {k: v for k, v in lkas.items() if k != "COUNTER"}

  values.update({
    "StrTqReqVal": apply_torque,
    "ActToiSta": 1 if lat_active else 0,
    "LFA_BUTTON": 1 if lfa_button else 0,
  })

  lkas_msg = "LKAS_ALT" if CP.flags & HyundaiFlags.CANFD_LKA_STEER_MSG_ALT else "LKAS"
  return packer.make_can_msg(lkas_msg, CAN.ACAN, values)


def create_lkas_angle_standby(packer, CAN, lkas, enabled, apply_angle, lfa_button):
  values = {k: v for k, v in lkas.items() if k != "COUNTER"}

  values.update({
    "LKA_OptUsmSta": 0,
    "LKA_RcgSta": 0,
    "LKA_SysIndReq": 2 if enabled else 1,
    "LKA_SysWrn": 0,
    "LKA_UsmMod": 0,
    "StrTqReqVal": 0,
    "ActToiSta": 0,
    "Damping_Gain": 100,
    "LKAS_ANGLE_ACTIVE": ACI_INACTIVE,
    "ADAS_StrAnglReqVal": apply_angle,
    "ADAS_ACIAnglTqRedcGainVal": 0,
    "LFA_BUTTON": 1 if lfa_button else 0,
  })

  return packer.make_can_msg("LKAS_ALT", CAN.ACAN, values)


def create_lfahda_cluster(packer, CAN, msg_1e0, enabled, lfa_icon):
  values = {k: v for k, v in msg_1e0.items() if k != "COUNTER"}

  values.update({
    "HDA_ICON": 1 if enabled else 0,
    "LFA_ICON": lfa_icon,
  })

  return packer.make_can_msg("LFAHDA_CLUSTER", CAN.ECAN, values)


def adas_drv_lead_slots(scc_control, msg_1ea) -> tuple[tuple[float, float] | None, dict[str, tuple[float, float]]]:
  ecu_lead = None
  if scc_control and scc_control["ACC_ObjDist"] < LEAD_DISTANCE_MAX:
    ecu_lead = (scc_control["ACC_ObjDist"], scc_control["SET_ME_TMP_64"] * SCC_LAT_POS_SCALE + SCC_LAT_POS_OFFSET)

  s = {k: int(v) for k, v in msg_1ea.items()}
  slots = {
    "FRONT_LEFT": ((s["NEW_SIGNAL_2"] | s["NEW_SIGNAL_3"] << 2 | s["NEW_SIGNAL_23"] << 10) * 0.1,
                   -(s["NEW_SIGNAL_4"] | s["NEW_SIGNAL_25"] << 6) * 0.1),
    "FRONT_RIGHT": ((s["NEW_SIGNAL_6"] | s["NEW_SIGNAL_7"] << 5 | s["NEW_SIGNAL_27"] << 10) * 0.1,
                    (s["NEW_SIGNAL_8"] | s["NEW_SIGNAL_28"] << 7) * 0.1),
  }
  return ecu_lead, {slot: v for slot, v in slots.items() if v[0] > 0}


def create_adrv_0x1ea(packer, CAN, msg_1ea, lc_usm, lat_active, hidden_slot):
  values = {k: v for k, v in msg_1ea.items() if k != "COUNTER"}

  values.update({
    "SET_ME_1C": (int(msg_1ea["SET_ME_1C"]) & 0xE3) | (lc_usm << 2),
    "NEW_SIGNAL_1": 1 if lat_active else 0,
    "NEW_SIGNAL_21": 0,
  })

  if hidden_slot == "FRONT_LEFT":
    values.update(ADRV_0X1EA_SLOTS[hidden_slot])
    values["NEW_SIGNAL_5"] = int(msg_1ea["NEW_SIGNAL_5"]) & 0x2
  elif hidden_slot == "FRONT_RIGHT":
    values.update(ADRV_0X1EA_SLOTS[hidden_slot])

  return packer.make_can_msg("ADRV_0x1ea", CAN.ECAN, values)


def latest(can_parsers: list[CANParser], msg: str) -> CANParser:
  return max(can_parsers, key=lambda cp: cp.ts_nanos[msg]["COUNTER"])


class OffsetCANParser(CANParser):
  def update(self, strings, sendcan: bool = False):
    if strings and not isinstance(strings[0], list | tuple):
      strings = [strings]

    return super().update([(t, [(addr - ALT_ROUTING_OFFSET, dat, src) for addr, dat, src in frames if src == self.bus])
                           for t, frames in strings], sendcan)


class AdasDrvInterceptorCarState:
  def __init__(self, CP_SP: structs.CarParamsSP):
    self.adas_drv_interceptor = bool(CP_SP.flags & HyundaiFlagsSP.ADAS_ECU_INTERCEPTOR)
    self.adas_drv_lfa = {}
    self.lkas = {}
    self.msg_1e0 = {}
    self.adas_drv_1ea = {}
    self.adas_drv_scc = {}
    self.adas_drv_lc_usm = 2

  def update_adas_drv_interceptor(self, CP: structs.CarParams, CP_SP: structs.CarParamsSP, can_parsers: dict[StrEnum, CANParser]) -> None:
    cp_adas = can_parsers[Bus.adas]
    cp_alt = can_parsers[Bus.alt]
    lkas_msg = "LKAS_ALT" if CP.flags & HyundaiFlags.CANFD_LKA_STEER_MSG_ALT else "LKAS"

    self.adas_drv_lfa = copy.copy(latest([cp_adas, cp_alt], "LFA").vl["LFA"])
    self.lkas = copy.copy(can_parsers[Bus.cam].vl[lkas_msg])
    if not CP_SP.flags & HyundaiFlagsSP.CCNC:
      self.msg_1e0 = copy.copy(cp_adas.vl["LFAHDA_CLUSTER"])
      cp_1ea = latest([cp_adas, cp_alt], "ADRV_0x1ea")
      if cp_1ea.ts_nanos["ADRV_0x1ea"]["COUNTER"]:
        self.adas_drv_1ea = copy.copy(cp_1ea.vl["ADRV_0x1ea"])
      lc_usm = (int(self.adas_drv_1ea["SET_ME_1C"]) >> 2) & 0x7 if self.adas_drv_1ea else LC_FUNC_ERROR
      if lc_usm != LC_FUNC_ERROR:
        self.adas_drv_lc_usm = lc_usm
      if CP.openpilotLongitudinalControl:
        self.adas_drv_scc = copy.copy(cp_adas.vl["SCC_CONTROL"])


class AdasDrvInterceptorCarController:
  CP: structs.CarParams
  CAN: CanBus
  packer: CANPacker
  frame: int
  lfa_icon: int
  lfa_alt_steering: bool
  apply_angle_last: float
  lead_hidden_slot: str | None
  update_lead_handover: Callable[..., None]

  def __init__(self, CP_SP: structs.CarParamsSP):
    self.adas_drv_interceptor = bool(CP_SP.flags & HyundaiFlagsSP.ADAS_ECU_INTERCEPTOR)
    self.adas_drv_ccnc = bool(CP_SP.flags & HyundaiFlagsSP.CCNC)
    self.adas_drv_alt_routing = bool(CP_SP.flags & HyundaiFlagsSP.ALT_ROUTING)
    self.adas_drv_lfa_on = False
    self.adas_drv_hud_counter = None
    self.adas_drv_hud_frame = -HUD_TIMEOUT_FRAMES

  def adas_drv_lfa_press(self, hud) -> bool:
    counter = hud.get("COUNTER")
    if counter != self.adas_drv_hud_counter:
      if None not in (counter, self.adas_drv_hud_counter):
        self.adas_drv_hud_frame = self.frame
      self.adas_drv_hud_counter = counter

    hud_fresh = self.frame - self.adas_drv_hud_frame < HUD_TIMEOUT_FRAMES
    if hud_fresh:
      self.adas_drv_lfa_on = hud.get("LFA_ICON", 0) != 0

    return hud_fresh and not self.adas_drv_lfa_on and (self.frame + 1) % LFA_PRESS_PERIOD < LFA_PRESS_FRAMES

  def create_adas_drv_interceptor_msgs(self, CS, CC, apply_steer_req, apply_torque):
    hud = CS.msg_161 if self.adas_drv_ccnc else CS.msg_1e0
    lfa_button = self.adas_drv_lfa_press(hud)
    opt_bus = self.CAN.ECAN if self.adas_drv_alt_routing else self.CAN.ACAN

    can_sends = [create_intercept_msg(self.packer, opt_bus, self.CP.openpilotLongitudinalControl)]

    if self.lfa_alt_steering:
      can_sends.append(create_lfa_alt(self.packer, self.CAN, apply_steer_req, self.apply_angle_last, apply_torque))
      if self.CP.flags & HyundaiFlags.CANFD_LKA_STEER_MSG_ALT:
        can_sends.append(create_lkas_angle_standby(self.packer, self.CAN, CS.lkas, CC.enabled, self.apply_angle_last, lfa_button))
    else:
      can_sends.extend([
        create_lfa(self.packer, self.CAN, CS.adas_drv_lfa, CC.latActive, apply_steer_req, apply_torque, lfa_button),
        create_lkas(self.packer, self.CP, self.CAN, CS.lkas, apply_steer_req, apply_torque, lfa_button),
      ])

    if self.frame % 5 == 0 and not self.adas_drv_ccnc:
      can_sends.append(create_lfahda_cluster(self.packer, self.CAN, CS.msg_1e0, CC.enabled, self.lfa_icon))
      if CS.adas_drv_1ea:
        if self.CP.openpilotLongitudinalControl:
          self.update_lead_handover(*adas_drv_lead_slots(CS.adas_drv_scc, CS.adas_drv_1ea), 5 * DT_CTRL)
        can_sends.append(create_adrv_0x1ea(self.packer, self.CAN, CS.adas_drv_1ea, CS.adas_drv_lc_usm, CC.latActive,
                                           self.lead_hidden_slot))

    return can_sends
