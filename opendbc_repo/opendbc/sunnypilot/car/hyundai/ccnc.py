"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from collections.abc import Callable

import numpy as np
from opendbc.can import CANPacker
from opendbc.car import DT_CTRL, structs
from opendbc.car.common.conversions import Conversions as CV
from opendbc.car.common.filter_simple import FirstOrderFilter
from opendbc.car.crc import CRC8J1850, mk_crc8_fun
from opendbc.car.hyundai.hyundaicanfd import CanBus
from opendbc.car.hyundai.values import HyundaiFlags, Buttons
from opendbc.sunnypilot.car.hyundai.lead_data_ext import LeadData, lead_state
from opendbc.sunnypilot.car.hyundai.mads import MadsDataSP
from opendbc.sunnypilot.car.hyundai.values import HyundaiFlagsSP

cruise_buttons_checksum = mk_crc8_fun(CRC8J1850, init_crc=0x97, xor_out=0x97)  # mk_crc8_fun xors init with xor_out: register starts at 0

CANCEL_BUTTON_DELAY_FRAMES = 10  # 100 ms
MAIN_PRESS_FRAMES = 12  # 120 ms
OVERRIDE_BLINK_FRAMES = 100
OVERRIDE_BLINK_ON_FRAMES = 60
STOP_DISTANCE_BP = [0.0, 5.0]  # m/s
STOP_DISTANCE_V = [3.5, 6.0]  # m
T_FOLLOW = {1: 1.25, 2: 1.45, 3: 1.75}  # s
TARGET_DISTANCE_MAX = 204.6  # m
LEAD_FILTER_RC = 0.5  # s
ADAS_DRV_ALERTS_2_KEEP = (7, 8, 9, 10, 14, 21)


def drop_adas_drv_cruise_alerts(values: dict) -> None:
  if values["ALERTS_2"] not in ADAS_DRV_ALERTS_2_KEEP and values["ALERTS_2"]:
    values["ALERTS_2"] = 0
    values["SOUNDS_2"] = 0
  if values["ALERTS_3"] or values["ALERTS_4"] or values["ALERTS_5"]:
    values.update({"ALERTS_3": 0, "ALERTS_4": 0, "ALERTS_5": 0, "SOUNDS_3": 0, "SOUNDS_4": 0})


def ccnc_hud_enabled(CP: structs.CarParams, CP_SP: structs.CarParamsSP) -> bool:
  if not CP_SP.flags & HyundaiFlagsSP.CCNC:
    return False
  if CP.flags & HyundaiFlags.CANFD_LKA_STEER_MSG:
    return bool(CP_SP.flags & HyundaiFlagsSP.ADAS_ECU_INTERCEPTOR)
  return True


def create_ccnc_mdps(packer, CAN, mdps):
  values = {k: v for k, v in mdps.items() if k != "COUNTER"}

  values.update({
    "MDPS_LkaToiActvSta": 0,
    "MDPS_LkaToiUnblSta": 1,
  })

  return packer.make_can_msg("MDPS", CAN.CAM, values)


def create_ccnc_0x161(packer, CAN, frame, msg_161, enabled, lat_active, paused, long_enabled, main_cruise_enabled, gas_override,
                      hud_control, set_speed, v_ego, lead_visible, show_distance_bars, adas_drv_interceptor, lead_data):
  # TODO-SP: LCA standby icon for all ccNC cars
  lca_standby = 1 if adas_drv_interceptor and main_cruise_enabled else 0

  values = {k: v for k, v in msg_161.items() if k != "COUNTER"}

  values.update({
    "LKA_ICON": 4 if lat_active else 3,
    "LFA_ICON": 2 if lat_active else 1 if paused else 0,
    "LANELINE_LEFT": 6 if lat_active else 0,
    "LANELINE_RIGHT": 6 if lat_active else 0,
    "CENTERLINE": 1 if lat_active else 0,
    "LCA_LEFT_ICON": 2 if lat_active else lca_standby,
    "LCA_RIGHT_ICON": 2 if lat_active else lca_standby,
    "DAW_ICON": 0,
  })

  # suppress consider taking a break and its chime, which outlasts the alert by ~30 s with ALERTS_2 0
  if values["ALERTS_2"] in (0, 5):
    values.update({
      "ALERTS_2": 0,
      "SOUNDS_2": 0,
    })

  if long_enabled:
    if adas_drv_interceptor:
      drop_adas_drv_cruise_alerts(values)
    override_blink = gas_override and frame % OVERRIDE_BLINK_FRAMES < OVERRIDE_BLINK_ON_FRAMES
    long_active = enabled and not gas_override
    hud_state = 2 if long_active else (3 if override_blink else 0) if enabled else 1 if main_cruise_enabled else 0
    spacing_state = 1 if long_active or (enabled and override_blink) else 0

    t_follow = T_FOLLOW.get(hud_control.leadDistanceBars, 1.45)
    stop_distance = float(np.interp(v_ego, STOP_DISTANCE_BP, STOP_DISTANCE_V))
    target_distance = min(TARGET_DISTANCE_MAX, max(0.0, t_follow * v_ego + stop_distance))

    if enabled and show_distance_bars and not values["ALERTS_3"]:
      values["ALERTS_3"] = 6 + hud_control.leadDistanceBars

    values.update({
      "SETSPEED": hud_state,
      "SETSPEED_HUD": hud_state,
      "SETSPEED_SPEED": set_speed if main_cruise_enabled else 255,
      "DISTANCE": hud_control.leadDistanceBars if enabled else 4 if main_cruise_enabled else 0,
      "DISTANCE_SPACING": spacing_state,
      "DISTANCE_LEAD": (2 if long_active else 1 if main_cruise_enabled else 0) if lead_visible else 0,
      "DISTANCE_CAR": 2 if enabled else 1 if main_cruise_enabled else 0,
      "HDA_ICON": hud_state,
      "SLA_ICON": 0,
      "NAV_ICON": 0,
      "TARGET": spacing_state,
      "TARGET_DISTANCE": target_distance if enabled else TARGET_DISTANCE_MAX,
    })

    if adas_drv_interceptor:
      values.update({
        "DISTANCE_LEAD": lead_state(enabled, gas_override, main_cruise_enabled, lead_data),
        "TARGET_DISTANCE": lead_data.target_distance,
      })

  return packer.make_can_msg("CCNC_0x161", CAN.ECAN, values)


# side slot laterals are unsigned
CCNC_SIDE_SLOTS = {"LEAD_LEFT": -1, "LEAD_RIGHT": 1}


def ccnc_lead_slots(msg_162) -> tuple[tuple[float, float] | None, dict[str, tuple[float, float]]]:
  ecu_lead = (msg_162["LEAD_DISTANCE"], msg_162["LEAD_LATERAL"]) if msg_162.get("LEAD") else None
  side_slots = {slot: (msg_162[f"{slot}_DISTANCE"], sign * msg_162[f"{slot}_LATERAL"])
                for slot, sign in CCNC_SIDE_SLOTS.items() if msg_162.get(slot)}
  return ecu_lead, side_slots


def create_ccnc_0x162(packer, CAN, msg_162, enabled, long_enabled, main_cruise_enabled, gas_override, lead_visible, lead_distance,
                      adas_drv_interceptor, lead_data: LeadData, hidden_slot):
  values = {k: v for k, v in msg_162.items() if k != "COUNTER"}

  if long_enabled:
    values.update({
      "LEAD": (2 if enabled and not gas_override else 1 if main_cruise_enabled else 0) if lead_visible else 0,
      "LEAD_DISTANCE": min(TARGET_DISTANCE_MAX, max(0.0, lead_distance)) if lead_visible else TARGET_DISTANCE_MAX,
      "LEAD_LATERAL": 0,
    })

    if adas_drv_interceptor:
      values.update({
        "LEAD": lead_state(enabled, gas_override, main_cruise_enabled, lead_data),
        "LEAD_DISTANCE": lead_data.lead_distance,
        "LEAD_LATERAL": lead_data.lead_lateral,
      })
      if hidden_slot is not None:
        values.update({hidden_slot: 0, f"{hidden_slot}_DISTANCE": 0, f"{hidden_slot}_LATERAL": 0})

  return packer.make_can_msg("CCNC_0x162", CAN.ECAN, values)


def create_ccnc_buttons(packer, CAN, cruise_buttons_msg, main_btn, alt_buttons, counter):
  values = cruise_buttons_msg.copy()

  values.update({
    "COUNTER": counter,
    "ADAPTIVE_CRUISE_MAIN_BTN": 1 if main_btn else 0,
    "NORMAL_CRUISE_MAIN_BTN": 0,
  })

  if alt_buttons:
    return packer.make_can_msg("CRUISE_BUTTONS_ALT", CAN.CAM, values)

  dat = packer.make_can_msg("CRUISE_BUTTONS", CAN.CAM, values)[1]
  values["_CHECKSUM"] = cruise_buttons_checksum(dat[1:])

  return packer.make_can_msg("CRUISE_BUTTONS", CAN.CAM, values)


def create_ccnc_alt_buttons(packer, CAN, cruise_buttons_msg, cnt, btn):
  values = cruise_buttons_msg.copy()

  values.update({
    "COUNTER": cnt,
    "CRUISE_BUTTONS": btn,
  })

  return packer.make_can_msg("CRUISE_BUTTONS_ALT", CAN.ECAN, values)


class CcncCarController:
  CP: structs.CarParams
  CAN: CanBus
  packer: CANPacker
  frame: int
  mads: MadsDataSP
  lead_one: structs.LeadData
  lead_distance: float
  lead_visible: bool
  cancel_counter: int
  adas_drv_interceptor: bool
  lead_data: LeadData
  lead_hidden_slot: str | None
  update_lead_handover: Callable[..., None]

  def __init__(self, CP, CP_SP):
    self.ccnc_lfa_steering = bool(CP_SP.flags & HyundaiFlagsSP.CCNC and not (CP.flags & HyundaiFlags.CANFD_LKA_STEER_MSG))
    self.ccnc_hud = ccnc_hud_enabled(CP, CP_SP)
    self.ccnc_lka_alt_buttons = bool(CP_SP.flags & HyundaiFlagsSP.CCNC and CP.flags & HyundaiFlags.CANFD_LKA_STEER_MSG and
                                     CP.flags & HyundaiFlags.CANFD_ALT_BUTTONS)
    self.lead_distance_filter = FirstOrderFilter(TARGET_DISTANCE_MAX, LEAD_FILTER_RC, 5 * DT_CTRL, initialized=False)
    self.lead_distance_bars_last = None
    self.distance_bar_frame = 0
    self.buttons_counter = 0

  def create_alt_button_msgs(self, CS, CC):
    can_sends = []

    if (self.frame - self.last_button_frame) * DT_CTRL > 0.25:
      btn = None
      if CC.cruiseControl.cancel:
        if self.cancel_counter > CANCEL_BUTTON_DELAY_FRAMES:
          btn = Buttons.CANCEL
      elif CC.cruiseControl.resume:
        btn = Buttons.RES_ACCEL

      if btn is not None:
        for _ in range(10):
          can_sends.append(create_ccnc_alt_buttons(self.packer, self.CAN, CS.cruise_buttons_msg, CS.buttons_counter + 1, btn))
        self.last_button_frame = self.frame

    return can_sends

  @staticmethod
  def _get_set_speed(v_cruise_cluster, is_metric):
    unit_conv = 1 if is_metric else CV.KPH_TO_MPH
    max_speed = 145 if is_metric else 90
    min_speed = 40 if is_metric else 25
    set_speed = round(v_cruise_cluster * unit_conv)
    return min_speed if set_speed > max_speed else set_speed

  def update_ccnc(self, CS, CC):
    can_sends = []

    if self.ccnc_lka_alt_buttons and not self.CP.openpilotLongitudinalControl:
      can_sends.extend(self.create_alt_button_msgs(CS, CC))

    if not self.ccnc_hud:
      return can_sends

    if self.ccnc_lfa_steering:
      can_sends.append(create_ccnc_mdps(self.packer, self.CAN, CS.mdps))

    if self.CP.openpilotLongitudinalControl:
      if not CC.enabled or CC.hudControl.leadDistanceBars != self.lead_distance_bars_last:
        self.distance_bar_frame = self.frame
      self.lead_distance_bars_last = CC.hudControl.leadDistanceBars

      if self.frame % 2 == 0 and self.CP.flags & HyundaiFlags.CANFD_CAMERA_SCC:
        press_main = CS.cruise_info["MainMode_ACC"] and self.frame % (2 * MAIN_PRESS_FRAMES) < MAIN_PRESS_FRAMES
        alt_buttons = self.CP.flags & HyundaiFlags.CANFD_ALT_BUTTONS
        can_sends.append(create_ccnc_buttons(self.packer, self.CAN, CS.cruise_buttons_msg, press_main, alt_buttons, self.buttons_counter))
        self.buttons_counter = (self.buttons_counter + 1) % (256 if alt_buttons else 15)  # stock counts 0-255 on alt buttons, 0-14 otherwise

      if self.frame % 5 == 0:
        if not self.lead_visible:
          self.lead_distance_filter.initialized = False
        elif self.lead_one.status:
          self.lead_distance_filter.update(self.lead_distance)

    if self.frame % 5 == 0:
      if self.adas_drv_interceptor and self.CP.openpilotLongitudinalControl:
        self.update_lead_handover(*ccnc_lead_slots(CS.msg_162), 5 * DT_CTRL)

      lat_active = self.mads.lat_active if self.mads.enable_mads else CC.enabled
      paused = self.mads.enable_mads and self.mads.paused
      set_speed = self._get_set_speed(CS.out.vCruiseCluster, CS.is_metric)

      can_sends.append(create_ccnc_0x161(self.packer, self.CAN, self.frame, CS.msg_161, CC.enabled, lat_active, paused,
                                         self.CP.openpilotLongitudinalControl, CS.main_cruise_enabled, CC.cruiseControl.override,
                                         CC.hudControl, set_speed, CS.out.vEgo, self.lead_visible,
                                         self.frame - self.distance_bar_frame < 400, self.adas_drv_interceptor, self.lead_data))
      can_sends.append(create_ccnc_0x162(self.packer, self.CAN, CS.msg_162, CC.enabled, self.CP.openpilotLongitudinalControl,
                                         CS.main_cruise_enabled, CC.cruiseControl.override, self.lead_visible,
                                         self.lead_distance_filter.x, self.adas_drv_interceptor, self.lead_data, self.lead_hidden_slot))

    return can_sends
