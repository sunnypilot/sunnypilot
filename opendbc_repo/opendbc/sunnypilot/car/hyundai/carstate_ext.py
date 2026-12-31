"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

import copy
from enum import StrEnum

from opendbc.car import Bus, structs
from opendbc.can.parser import CANParser
from opendbc.car.hyundai.hyundaicanfd import CanBus
from opendbc.car.hyundai.values import HyundaiFlags, CAR, DBC
from opendbc.sunnypilot.car.hyundai.ccnc import ccnc_hud_enabled
from opendbc.sunnypilot.car.hyundai.adas_drv_interceptor import AdasDrvInterceptorCarState, OffsetCANParser
from opendbc.sunnypilot.car.hyundai.values import HyundaiFlagsSP


class CarStateExt(AdasDrvInterceptorCarState):
  cruise_btns_msg_canfd: str

  def __init__(self, CP, CP_SP):
    AdasDrvInterceptorCarState.__init__(self, CP_SP)
    self.CP = CP
    self.CP_SP = CP_SP

    self.aBasis = 0.0
    self.msg_161 = {}
    self.msg_162 = {}
    self.mdps = {}
    self.cruise_buttons_msg = {}
    self.lfa_alt = {}

  def update_speed_limit(self, cp, cp_cam) -> float:
    speed_limit = 0

    if self.CP.flags & HyundaiFlags.CANFD:
      if self.CP_SP.flags & HyundaiFlagsSP.SPEED_LIMIT_AVAILABLE:
        bus = cp if self.CP.flags & HyundaiFlags.CANFD_LKA_STEER_MSG else cp_cam
        speed_limit = bus.vl["FR_CMR_02_100ms"]["ISLW_SpdCluMainDis"]
    else:
      nav, cam = 0, 0
      if self.CP_SP.flags & HyundaiFlagsSP.SPEED_LIMIT_AVAILABLE:
        nav = cp.vl["Navi_HU"]["SpeedLim_Nav_Clu"]
      if self.CP_SP.flags & HyundaiFlagsSP.HAS_LKAS12:
        cam = cp_cam.vl["LKAS12"]["CF_Lkas_TsrSpeed_Display_Clu"]

      speed_limit = cam if cam not in (0, 255) else nav

    if speed_limit in (0, 255):
      speed_limit = 0

    return speed_limit

  def update_ext(self, ret: structs.CarState, ret_sp: structs.CarStateSP, can_parsers: dict[StrEnum, CANParser], speed_conv: float) -> None:
    cp = can_parsers[Bus.pt]
    cp_cam = can_parsers[Bus.cam]

    self.aBasis = cp.vl["TCS13"]["aBasis"]

    if self.CP_SP.flags & HyundaiFlagsSP.NON_SCC:
      cruise_msg = "LABEL11" if self.CP.flags & HyundaiFlags.EV else \
                   "E_CRUISE_CONTROL" if self.CP.flags & HyundaiFlags.HYBRID else \
                   "EMS16"
      cruise_available_sig = "CC_React" if self.CP.flags & HyundaiFlags.EV else "CRUISE_LAMP_M"
      cruise_enabled_sig = "CC_ACT" if self.CP.flags & HyundaiFlags.EV else "CRUISE_LAMP_S"
      cruise_speed_msg = "E_EMS11" if self.CP.flags & HyundaiFlags.EV else \
                         "ELECT_GEAR" if self.CP.flags & HyundaiFlags.HYBRID else \
                         "EMS_H12" if self.CP.carFingerprint == CAR.HYUNDAI_VENUE_2021_NON_SCC else \
                         "LVR12"
      cruise_speed_sig = "Cruise_Limit_Target" if self.CP.flags & HyundaiFlags.EV else \
                         "SLC_SET_SPEED" if self.CP.flags & HyundaiFlags.HYBRID else \
                         "SLD_VS" if self.CP.carFingerprint == CAR.HYUNDAI_VENUE_2021_NON_SCC else \
                         "CF_Lvr_CruiseSet"
      ret.cruiseState.available = cp.vl[cruise_msg][cruise_available_sig] != 0
      ret.cruiseState.enabled = cp.vl[cruise_msg][cruise_enabled_sig] != 0
      ret.cruiseState.speed = cp.vl[cruise_speed_msg][cruise_speed_sig] * speed_conv
      ret.cruiseState.standstill = False
      ret.cruiseState.nonAdaptive = False

      if not self.CP_SP.flags & HyundaiFlagsSP.NON_SCC_NO_FCA:
        cp_cruise = cp if self.CP_SP.flags & HyundaiFlagsSP.NON_SCC_RADAR_FCA else cp_cam

        aeb_src = "FCA11"
        aeb_warning = cp_cruise.vl[aeb_src]["CF_VSM_Warn"] != 0
        aeb_braking = cp_cruise.vl[aeb_src]["CF_VSM_DecCmdAct"] != 0 or cp_cruise.vl[aeb_src]["FCA_CmdAct"] != 0
        ret.stockFcw = aeb_warning and not aeb_braking
        ret.stockAeb = aeb_warning and aeb_braking

    ret_sp.speedLimit = self.update_speed_limit(cp, cp_cam) * speed_conv

  def update_canfd_ext(self, ret: structs.CarState, ret_sp: structs.CarStateSP, can_parsers: dict[StrEnum, CANParser],
                       speed_factor: float) -> None:
    cp = can_parsers[Bus.pt]
    cp_cam = can_parsers[Bus.cam]

    self.aBasis = cp.vl["TCS"]["aBasis"]

    if ccnc_hud_enabled(self.CP, self.CP_SP):
      if self.CP.flags & HyundaiFlags.CANFD_LKA_STEER_MSG:
        cp_hud = can_parsers[Bus.adas]
      else:
        cp_hud = cp_cam
        self.mdps = copy.copy(cp.vl["MDPS"])
        self.cruise_info = copy.copy(cp_cam.vl["SCC_CONTROL"])
        # reading a message adds it to the parser, and one the car doesn't send is never valid
        if not self.CP.flags & HyundaiFlags.CANFD_ALT_BUTTONS:
          self.cruise_buttons_msg = copy.copy(cp.vl["CRUISE_BUTTONS"])
        if self.CP_SP.flags & HyundaiFlagsSP.CANFD_LFA_ALT_STEER:
          self.lfa_alt = copy.copy(cp_cam.vl["LFA_ALT"])
      self.msg_161 = copy.copy(cp_hud.vl["CCNC_0x161"])
      self.msg_162 = copy.copy(cp_hud.vl["CCNC_0x162"])

    if self.adas_drv_interceptor:
      self.update_adas_drv_interceptor(self.CP, self.CP_SP, can_parsers)

    if self.CP.flags & HyundaiFlags.CANFD_ALT_BUTTONS and self.CP.flags & HyundaiFlags.CANFD_LKA_STEER_MSG:
      self.cruise_buttons_msg = copy.copy(cp.vl[self.cruise_btns_msg_canfd])

    ret_sp.speedLimit = self.update_speed_limit(cp, cp_cam) * speed_factor

  @staticmethod
  def get_parser(CP: structs.CarParams, CP_SP: structs.CarParamsSP) -> dict[StrEnum, CANParser]:
    messages = {}

    if CP_SP.flags & HyundaiFlagsSP.ADAS_ECU_INTERCEPTOR:
      ccnc = CP_SP.flags & HyundaiFlagsSP.CCNC
      hud_msgs = ["CCNC_0x161", "CCNC_0x162"] if ccnc else ["LFAHDA_CLUSTER", "ADRV_0x1ea"]
      if not ccnc and CP.openpilotLongitudinalControl:
        hud_msgs.append("SCC_CONTROL")
      adas_msgs = [(msg, float('nan')) for msg in ["LFA", *hud_msgs]]
      alt_msgs = [(msg, float('nan')) for msg in ["LFA", *([] if ccnc else ["ADRV_0x1ea"])]]
      if CP_SP.flags & HyundaiFlagsSP.ALT_ROUTING:
        messages[Bus.adas] = OffsetCANParser(DBC[CP.carFingerprint][Bus.pt], adas_msgs, CanBus(CP).ECAN)
      else:
        messages[Bus.adas] = CANParser(DBC[CP.carFingerprint][Bus.pt], adas_msgs, CanBus(CP).ACAN)
      messages[Bus.alt] = CANParser(DBC[CP.carFingerprint][Bus.pt], alt_msgs, CanBus(CP).ECAN)

    return messages
