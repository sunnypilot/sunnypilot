#ifndef SAFETY_MODES_HYUNDAI_CANFD_H
#define SAFETY_MODES_HYUNDAI_CANFD_H

#include "opendbc/safety/declarations.h"
#include "opendbc/safety/modes/hyundai_common.h"
#include "opendbc/safety/modes/hyundai_canfd_angle_models.h"

#define HYUNDAI_CANFD_CRUISE_BUTTON_TX_MSGS(bus) \
  {0x1CF, (bus), 8, .check_relay = false},  /* CRUISE_BUTTON */   \

#define HYUNDAI_CANFD_CRUISE_BUTTON_ALT_TX_MSGS(bus) \
  {0x1AA, bus, 16, .check_relay = false},  /* CRUISE_BUTTONS_ALT */ \

#define HYUNDAI_CANFD_LKA_STEER_MSG_COMMON_TX_MSGS(a_can, e_can) \
  HYUNDAI_CANFD_CRUISE_BUTTON_TX_MSGS(e_can)                        \
  {0x50,  (a_can), 16, .check_relay = (a_can) == 0},  /* LKAS */      \
  {0x2A4, (a_can), 24, .check_relay = (a_can) == 0},  /* CAM_0x2A4 */ \

#define HYUNDAI_CANFD_LKA_STEER_MSG_ALT_COMMON_TX_MSGS(a_can, e_can) \
  HYUNDAI_CANFD_CRUISE_BUTTON_TX_MSGS(e_can)                        \
  {0x110, (a_can), 32, .check_relay = (a_can) == 0},  /* LKAS_ALT */  \
  {0x362, (a_can), 32, .check_relay = (a_can) == 0},  /* CAM_0x362 */ \

#define HYUNDAI_CANFD_LFA_STEERING_COMMON_TX_MSGS(e_can)  \
  {0x12A, (e_can), 16, .check_relay = (e_can) == 0},  /* LFA */            \
  {0x1E0, (e_can), 16, .check_relay = (e_can) == 0},  /* LFAHDA_CLUSTER */ \

#define HYUNDAI_CANFD_SCC_CONTROL_COMMON_TX_MSGS(e_can, longitudinal) \
  {0x1A0, (e_can), 32, .check_relay = (longitudinal)},  /* SCC_CONTROL */ \

#define HYUNDAI_CANFD_LKA_STEER_MSG_ADAS_DRV_INTERCEPTOR_COMMON_TX_MSGS(lka_addr, lka_len) \
  HYUNDAI_CANFD_CRUISE_BUTTON_TX_MSGS(1)                                                 \
  HYUNDAI_CANFD_CRUISE_BUTTON_ALT_TX_MSGS(1)                                             \
  {(lka_addr), 0, (lka_len), .check_relay = true},  /* LKAS, LKAS_ALT */                 \
  HYUNDAI_CANFD_LFA_STEERING_COMMON_TX_MSGS(1)                                           \
  {0x1256, 0, 8, .check_relay = false},                                                  \
  {0x1256, 1, 8, .check_relay = false},                                                  \

#define HYUNDAI_CANFD_ADAS_DRV_INTERCEPTOR_CCNC_TX_MSGS \
  {0x161, 1, 32, .check_relay = false},  /* CCNC_0x161 */ \
  {0x162, 1, 32, .check_relay = false},  /* CCNC_0x162 */ \

#define HYUNDAI_CANFD_LFA_ALT_ADAS_DRV_INTERCEPTOR_COMMON_TX_MSGS \
  HYUNDAI_CANFD_CRUISE_BUTTON_TX_MSGS(1)                          \
  HYUNDAI_CANFD_CRUISE_BUTTON_ALT_TX_MSGS(1)                      \
  {0x110, 0, 32, .check_relay = true},  /* LKAS_ALT */            \
  {0xCB, 1, 24, .check_relay = false},  /* LFA_ALT */             \
  {0x1256, 0, 8, .check_relay = false},                           \
  {0x1256, 1, 8, .check_relay = false},                           \
  HYUNDAI_CANFD_ADAS_DRV_INTERCEPTOR_CCNC_TX_MSGS                 \

// *** Addresses checked in rx hook ***
#define HYUNDAI_CANFD_EV_HYBRID_GAS_ADDR_CHECK(pt_bus)                                                                  \
  {.msg = {{0x35, (pt_bus), 32, 100U, .max_counter = 0xffU, .ignore_quality_flag = true},                  \
           {0x105, (pt_bus), 32, 100U, .max_counter = 0xffU, .ignore_quality_flag = true}, { 0 }}},        \

// ICE: ACCELERATOR_BRAKE_ALT (0x100). Some ICE cars also send an invalid ACCELERATOR_ALT (0x105)
#define HYUNDAI_CANFD_ICE_GAS_ADDR_CHECK(pt_bus)                                                                        \
  {.msg = {{0x100, (pt_bus), 32, 100U, .max_counter = 0xffU, .ignore_quality_flag = true}, { 0 }, { 0 }}}, \

#define HYUNDAI_CANFD_COMMON_RX_CHECKS(pt_bus)                                                                          \
  {.msg = {{0x175, (pt_bus), 24, 50U, .max_counter = 0xffU, .ignore_quality_flag = true}, { 0 }, { 0 }}},  \
  {.msg = {{0xa0, (pt_bus), 24, 100U, .max_counter = 0xffU, .ignore_quality_flag = true}, { 0 }, { 0 }}},  \
  {.msg = {{0xea, (pt_bus), 24, 100U, .max_counter = 0xffU, .ignore_quality_flag = true}, { 0 }, { 0 }}},  \

#define HYUNDAI_CANFD_STD_BUTTONS_RX_CHECKS(pt_bus)                                                                                            \
  HYUNDAI_CANFD_COMMON_RX_CHECKS(pt_bus)                                                                                                       \
  {.msg = {{0x1cf, (pt_bus), 8, 50U, .ignore_checksum = true, .max_counter = 0xfU, .ignore_quality_flag = true}, { 0 }, { 0 }}},  \

#define HYUNDAI_CANFD_ALT_BUTTONS_RX_CHECKS(pt_bus)                                                                                              \
  HYUNDAI_CANFD_COMMON_RX_CHECKS(pt_bus)                                                                                                         \
  {.msg = {{0x1aa, (pt_bus), 16, 50U, .ignore_checksum = true, .max_counter = 0xffU, .ignore_quality_flag = true}, { 0 }, { 0 }}},  \

// SCC_CONTROL (from ADAS unit or camera)
#define HYUNDAI_CANFD_SCC_ADDR_CHECK(scc_bus)                                                                            \
  {.msg = {{0x1a0, (scc_bus), 32, 50U, .max_counter = 0xffU, .ignore_quality_flag = true}, { 0 }, { 0 }}},  \

static unsigned int hyundai_canfd_get_lka_addr(void) {
  return safety_setup.hyundai_canfd_lka_steer_msg_alt ? 0x110U : 0x50U;
}

static uint8_t hyundai_canfd_get_counter(const CANPacket_t *msg) {
  uint8_t ret = 0;
  if (GET_LEN(msg) == 8U) {
    ret = msg->data[1] >> 4;
  } else {
    ret = msg->data[2];
  }
  return ret;
}

static uint32_t hyundai_canfd_get_checksum(const CANPacket_t *msg) {
  uint32_t chksum = GET_BYTES_LE(msg, 0, 2);
  return chksum;
}

static void hyundai_canfd_rx_hook(const CANPacket_t *msg) {
  const unsigned pt_bus = safety_setup.hyundai_canfd_lka_steer_msg ? 1U : 0U;
  const unsigned int scc_bus = safety_setup.hyundai_camera_scc ? 2U : pt_bus;

  // driver torque
  if (msg_matches(msg, 0xeaU, pt_bus)) {
    int torque_driver_new = from_offset(GET_BYTES_LE(msg, 10, 2) & 0x1FFFU, 4095);
    update_sample(&safety.torque_driver, torque_driver_new);

    int angle_meas_new = to_signed(GET_BYTES_LE(msg, 16, 2), 16);
    update_sample(&safety.angle_meas, angle_meas_new);
  }

  // cruise buttons
  const unsigned int button_addr = safety_setup.hyundai_canfd_alt_buttons ? 0x1aaU : 0x1cfU;
  if (msg_matches(msg, button_addr, pt_bus)) {
    bool main_button = false;
    uint8_t cruise_button = 0U;
    if (msg_matches(msg, 0x1cfU, pt_bus)) {
      cruise_button = msg->data[2] & 0x7U;
      main_button = GET_BIT(msg, 19U);
      safety.mads_button_press = GET_BIT(msg, 23U) ? MADS_BUTTON_PRESSED : MADS_BUTTON_NOT_PRESSED;
    } else {
      cruise_button = (msg->data[4] >> 4) & 0x7U;
      main_button = GET_BIT(msg, 34U);
      safety.mads_button_press = GET_BIT(msg, 39U) ? MADS_BUTTON_PRESSED : MADS_BUTTON_NOT_PRESSED;
    }
    hyundai_common_cruise_buttons_check(cruise_button, main_button);
  }

  // gas press, different for EV, hybrid, and ICE models
  if (msg_matches(msg, 0x35U, pt_bus) && safety_setup.hyundai_ev_gas_signal) {
    safety.gas_pressed = msg->data[5] != 0U;
  }
  if (msg_matches(msg, 0x105U, pt_bus) && safety_setup.hyundai_hybrid_gas_signal) {
    safety.gas_pressed = ((msg->data[12] >> 7) | msg->data[13] | (msg->data[14] & 1U)) != 0U;
  }
  if (msg_matches(msg, 0x100U, pt_bus)) {
    safety.gas_pressed = GET_BIT(msg, 176U);
  }

  // brake press
  if (msg_matches(msg, 0x175U, pt_bus)) {
    safety.brake_pressed = GET_BIT(msg, 81U);
  }

  // vehicle moving
  if (msg_matches(msg, 0xa0U, pt_bus)) {
    uint32_t fl = (GET_BYTES_LE(msg, 8, 2)) & 0x3FFFU;
    uint32_t fr = (GET_BYTES_LE(msg, 10, 2)) & 0x3FFFU;
    uint32_t rl = (GET_BYTES_LE(msg, 12, 2)) & 0x3FFFU;
    uint32_t rr = (GET_BYTES_LE(msg, 14, 2)) & 0x3FFFU;
    safety.vehicle_moving = (fl > HYUNDAI_STANDSTILL_THRSLD) || (fr > HYUNDAI_STANDSTILL_THRSLD) ||
                     (rl > HYUNDAI_STANDSTILL_THRSLD) || (rr > HYUNDAI_STANDSTILL_THRSLD);

    // average of all 4 wheel speeds. Conversion: raw * 0.03125 / 3.6 = m/s
    UPDATE_VEHICLE_SPEED((fr + rr + rl + fl) / 4.0 * 0.03125 * KPH_TO_MS);
  }

  // cruise state
  if (!safety_setup.hyundai_longitudinal && msg_matches(msg, 0x1a0U, scc_bus)) {
    // 1=enabled, 2=driver override
    uint8_t cruise_status = (msg->data[8] >> 4) & 0x7U;
    bool cruise_engaged = (cruise_status == 1U) || (cruise_status == 2U);
    hyundai_common_cruise_state_check(cruise_engaged);
    safety.acc_main_on = GET_BIT(msg, 66U);
  }

  hyundai_common_reset_acc_main_on_mismatches();
}

static bool hyundai_canfd_tx_hook(const CANPacket_t *msg) {
  const TorqueSteeringLimits HYUNDAI_CANFD_TORQUE_STEERING_LIMITS = {
    .max_torque = 270,
    .max_rt_delta = 112,
    .max_rate_up = 2,
    .max_rate_down = 3,
    .driver_torque_allowance = 250,
    .driver_torque_multiplier = 2,
    .type = TorqueDriverLimited,

    // the EPS faults when the steering angle is above a certain threshold for too long. to prevent this,
    // we allow setting torque actuation bit to 0 while maintaining the requested torque value for two consecutive frames
    .min_valid_request_frames = 89,
    .max_invalid_request_frames = 2,
    .min_valid_request_rt_interval = 810000,  // 810ms; a ~10% buffer on cutting every 90 frames
    .has_steer_req_tolerance = true,
  };

  const AngleSteeringLimits HYUNDAI_CANFD_ANGLE_STEERING_LIMITS = {
    .max_angle = 3600,
    .angle_deg_to_can = 10,
    .frequency = 100U,
  };

  // the MDPS faults when LFA_ALT requests more than ~175 deg
  const AngleSteeringLimits HYUNDAI_CANFD_ANGLE_STEERING_LIMITS_LFA_ALT = {
    .max_angle = 1750,
    .angle_deg_to_can = 10,
    .frequency = 100U,
  };

  // Per-vehicle angle steering params, resolved at init from safety_param_sp
  const AngleSteeringParams *HYUNDAI_STEERING_PARAMS = hyundai_get_angle_params(safety_setup.hyundai_canfd_angle_model_id);

  bool tx = true;

  // steering
  const bool lka_steering = safety_setup.hyundai_canfd_lka_steer_msg && !safety_setup.hyundai_longitudinal && !safety_setup.hyundai_canfd_adas_drv_interceptor;
  unsigned int steer_addr = lka_steering ? hyundai_canfd_get_lka_addr() : 0x12aU;
  if (safety_setup.hyundai_canfd_lfa_alt_steer) {
    steer_addr = 0xcbU;
  }
  if (msg->addr == steer_addr) {
    if (safety_setup.hyundai_canfd_angle_steering) {
      bool steer_angle_req;
      int desired_angle;
      uint8_t gain_raw;
      bool violation = false;
      if (safety_setup.hyundai_canfd_lfa_alt_steer) {
        // LFA_ALT: ADAS_ActvACISta bit 24, ADAS_ActvACILvl2Sta bit 28, ADAS_StrAnglReqVal bit 32,
        // ADAS_ACIAnglTqRedcGainVal bit 48, FCA_ESA_ActvSta bit 56, FCA_ESA_TqBstGainVal bit 64
        steer_angle_req = (msg->data[3] >> 4U) == 2U;
        desired_angle = ((msg->data[5] & 0x3FU) << 8U) | msg->data[4];
        gain_raw = msg->data[6];

        // the MDPS also acts on the level 1 interface and the emergency steering boost, never requested
        if (((msg->data[3] & 0xFU) != 0U) || ((msg->data[7] & 0x3U) != 0U) || (msg->data[8] != 0U)) {
          violation = true;
        }
      } else {
        const int lkas_angle_active = (msg->data[9] >> 4U) & 0x3U;
        steer_angle_req = lkas_angle_active != 1;
        desired_angle = (msg->data[11] << 6U) | (msg->data[10] >> 2U);
        // ADAS_ACIAnglTqRedcGainVal: bit 96, 8 bits, unsigned
        gain_raw = msg->data[12];
      }
      desired_angle = to_signed(desired_angle, 14);

      // gain raw 0-250 valid, 251-255 reserved
      if (gain_raw > 250U) {
        violation = true;
      }
      if (!steer_angle_req && (gain_raw != 0U)) {
        violation = true;
      }

      const AngleSteeringLimits *angle_limits = safety_setup.hyundai_canfd_lfa_alt_steer ? &HYUNDAI_CANFD_ANGLE_STEERING_LIMITS_LFA_ALT : &HYUNDAI_CANFD_ANGLE_STEERING_LIMITS;
      if (steer_angle_cmd_checks_vm(desired_angle, steer_angle_req, *angle_limits, *HYUNDAI_STEERING_PARAMS) || violation) {
        tx = false;
      }
    } else {
      int desired_torque = from_offset((GET_BYTES_LE(msg, 5, 2) >> 1U) & 0x7FFU, 1024);
      bool steer_req = GET_BIT(msg, 52U);

      if (steer_torque_cmd_checks(desired_torque, steer_req, HYUNDAI_CANFD_TORQUE_STEERING_LIMITS)) {
        tx = false;
      }
    }
  }

  if (safety_setup.hyundai_canfd_lfa_alt_steer && (msg->addr == 0x110U)) {
    const int lkas_angle_active = (msg->data[9] >> 4U) & 0x3U;
    if ((lkas_angle_active != 1) || (msg->data[12] != 0U)) {
      tx = false;
    }
  }

  // cruise buttons check
  if (((msg->addr == 0x1cfU) || (msg->addr == 0x1aaU)) && !(safety_setup.hyundai_ccnc && safety_setup.hyundai_camera_scc && safety_setup.hyundai_longitudinal)) {
    uint8_t button = (msg->addr == 0x1cfU) ? (msg->data[2] & 0x7U) : ((msg->data[4] >> 4) & 0x7U);
    bool is_cancel = (button == HYUNDAI_BTN_CANCEL);
    bool is_resume = (button == HYUNDAI_BTN_RESUME);
    bool is_set = (button == HYUNDAI_BTN_SET);

    bool allowed = (is_cancel && safety.cruise_engaged_prev) || ((is_resume || is_set) && safety.controls_allowed);
    if (!allowed) {
      tx = false;
    }
  }

  // UDS: only tester present ("\x02\x3E\x80\x00\x00\x00\x00\x00") allowed on diagnostics address
  if ((safety_setup.hyundai_canfd_lka_steer_msg && (msg->addr == 0x730U)) || (!safety_setup.hyundai_camera_scc && (msg->addr == 0x7D0U))) {
    if (GET_BYTES_64_LE(msg, 0, 8) != 0x0000000000803E02ULL) {
      tx = false;
    }
  }

  if (msg->addr == 0x1256U) {
    const int mode = (msg->data[3] << 8) | msg->data[4];
    const int param = (msg->data[5] << 8) | msg->data[6];
    if ((mode != 5) || (param != 1) || ((msg->data[7] & ~0x7FU) != 0U)) {
      tx = false;
    }
  }

  // ACCEL: safety check
  if (msg->addr == 0x1a0U) {
    int desired_accel_raw = from_offset(GET_BYTES_LE(msg, 16, 2) & 0x7FFU, 1023);
    int desired_accel_val = from_offset(GET_BYTES_LE(msg, 17, 2) >> 4, 1023);

    bool violation = false;

    if (safety_setup.hyundai_longitudinal) {
      const bool raw_violation = longitudinal_accel_checks(desired_accel_raw, HYUNDAI_LONG_LIMITS);
      const bool val_violation = longitudinal_accel_checks(desired_accel_val, HYUNDAI_LONG_LIMITS);
      violation = raw_violation || val_violation;
    } else {
      // only used to cancel on here
      const uint8_t acc_mode = (msg->data[8] >> 4) & 0x7U;
      if (acc_mode != 4U) {
        violation = true;
      }

      if ((desired_accel_raw != 0) || (desired_accel_val != 0)) {
        violation = true;
      }
    }

    if (violation) {
      tx = false;
    }

    safety.hyundai_acc_main_on_tx = GET_BIT(msg, 66U);
    hyundai_common_acc_main_on_sync();
  }

  return tx;
}

static safety_config hyundai_canfd_init(uint16_t param) {
  const uint16_t HYUNDAI_PARAM_CANFD_LKA_STEER_MSG_ALT = 128;
  const uint16_t HYUNDAI_PARAM_CANFD_ALT_BUTTONS = 32;

  static const CanMsg HYUNDAI_CANFD_LKA_STEER_MSG_TX_MSGS[] = {
    HYUNDAI_CANFD_LKA_STEER_MSG_COMMON_TX_MSGS(0, 1)
  };

  static const CanMsg HYUNDAI_CANFD_LKA_STEER_MSG_ALT_TX_MSGS[] = {
    HYUNDAI_CANFD_LKA_STEER_MSG_ALT_COMMON_TX_MSGS(0, 1)
  };

  static const CanMsg HYUNDAI_CANFD_LKA_STEER_MSG_ALT_BUTTONS_TX_MSGS[] = {
    HYUNDAI_CANFD_LKA_STEER_MSG_COMMON_TX_MSGS(0, 1)
    HYUNDAI_CANFD_CRUISE_BUTTON_ALT_TX_MSGS(1)
  };

  static const CanMsg HYUNDAI_CANFD_LKA_STEER_MSG_ALT_ALT_BUTTONS_TX_MSGS[] = {
    HYUNDAI_CANFD_LKA_STEER_MSG_ALT_COMMON_TX_MSGS(0, 1)
    HYUNDAI_CANFD_CRUISE_BUTTON_ALT_TX_MSGS(1)
  };

  static const CanMsg HYUNDAI_CANFD_LKA_STEER_MSG_ADAS_DRV_INTERCEPTOR_TX_MSGS[] = {
    HYUNDAI_CANFD_LKA_STEER_MSG_ADAS_DRV_INTERCEPTOR_COMMON_TX_MSGS(0x50, 16)
    {0x1EA, 1, 32, .check_relay = false},  // ADRV_0x1ea
  };

  static const CanMsg HYUNDAI_CANFD_LKA_STEER_MSG_ALT_ADAS_DRV_INTERCEPTOR_TX_MSGS[] = {
    HYUNDAI_CANFD_LKA_STEER_MSG_ADAS_DRV_INTERCEPTOR_COMMON_TX_MSGS(0x110, 32)
    {0x1EA, 1, 32, .check_relay = false},  // ADRV_0x1ea
  };

  static const CanMsg HYUNDAI_CANFD_LKA_STEER_MSG_ADAS_DRV_INTERCEPTOR_CCNC_TX_MSGS[] = {
    HYUNDAI_CANFD_LKA_STEER_MSG_ADAS_DRV_INTERCEPTOR_COMMON_TX_MSGS(0x50, 16)
    HYUNDAI_CANFD_ADAS_DRV_INTERCEPTOR_CCNC_TX_MSGS
  };

  static const CanMsg HYUNDAI_CANFD_LKA_STEER_MSG_ALT_ADAS_DRV_INTERCEPTOR_CCNC_TX_MSGS[] = {
    HYUNDAI_CANFD_LKA_STEER_MSG_ADAS_DRV_INTERCEPTOR_COMMON_TX_MSGS(0x110, 32)
    HYUNDAI_CANFD_ADAS_DRV_INTERCEPTOR_CCNC_TX_MSGS
  };

  static const CanMsg HYUNDAI_CANFD_LKA_STEER_MSG_LONG_ADAS_DRV_INTERCEPTOR_TX_MSGS[] = {
    HYUNDAI_CANFD_LKA_STEER_MSG_ADAS_DRV_INTERCEPTOR_COMMON_TX_MSGS(0x50, 16)
    HYUNDAI_CANFD_SCC_CONTROL_COMMON_TX_MSGS(1, true)
    {0x1EA, 1, 32, .check_relay = false},  // ADRV_0x1ea
  };

  static const CanMsg HYUNDAI_CANFD_LKA_STEER_MSG_ALT_LONG_ADAS_DRV_INTERCEPTOR_TX_MSGS[] = {
    HYUNDAI_CANFD_LKA_STEER_MSG_ADAS_DRV_INTERCEPTOR_COMMON_TX_MSGS(0x110, 32)
    HYUNDAI_CANFD_SCC_CONTROL_COMMON_TX_MSGS(1, true)
    {0x1EA, 1, 32, .check_relay = false},  // ADRV_0x1ea
  };

  static const CanMsg HYUNDAI_CANFD_LKA_STEER_MSG_LONG_ADAS_DRV_INTERCEPTOR_CCNC_TX_MSGS[] = {
    HYUNDAI_CANFD_LKA_STEER_MSG_ADAS_DRV_INTERCEPTOR_COMMON_TX_MSGS(0x50, 16)
    HYUNDAI_CANFD_SCC_CONTROL_COMMON_TX_MSGS(1, true)
    HYUNDAI_CANFD_ADAS_DRV_INTERCEPTOR_CCNC_TX_MSGS
  };

  static const CanMsg HYUNDAI_CANFD_LKA_STEER_MSG_ALT_LONG_ADAS_DRV_INTERCEPTOR_CCNC_TX_MSGS[] = {
    HYUNDAI_CANFD_LKA_STEER_MSG_ADAS_DRV_INTERCEPTOR_COMMON_TX_MSGS(0x110, 32)
    HYUNDAI_CANFD_SCC_CONTROL_COMMON_TX_MSGS(1, true)
    HYUNDAI_CANFD_ADAS_DRV_INTERCEPTOR_CCNC_TX_MSGS
  };

  static const CanMsg HYUNDAI_CANFD_LFA_ALT_ADAS_DRV_INTERCEPTOR_TX_MSGS[] = {
    HYUNDAI_CANFD_LFA_ALT_ADAS_DRV_INTERCEPTOR_COMMON_TX_MSGS
  };

  static const CanMsg HYUNDAI_CANFD_LFA_ALT_LONG_ADAS_DRV_INTERCEPTOR_TX_MSGS[] = {
    HYUNDAI_CANFD_LFA_ALT_ADAS_DRV_INTERCEPTOR_COMMON_TX_MSGS
    HYUNDAI_CANFD_SCC_CONTROL_COMMON_TX_MSGS(1, true)
  };

  static const CanMsg HYUNDAI_CANFD_LKA_STEER_MSG_LONG_TX_MSGS[] = {
    HYUNDAI_CANFD_LKA_STEER_MSG_COMMON_TX_MSGS(0, 1)
    HYUNDAI_CANFD_LFA_STEERING_COMMON_TX_MSGS(1)
    HYUNDAI_CANFD_SCC_CONTROL_COMMON_TX_MSGS(1, true)
    {0x51,  0, 32, .check_relay = false},  // ADRV_0x51
    {0x730, 1,  8, .check_relay = false},  // tester present for ADAS ECU disable
    {0x160, 1, 16, .check_relay = false},  // ADRV_0x160
    {0x1EA, 1, 32, .check_relay = false},  // ADRV_0x1ea
    {0x200, 1,  8, .check_relay = false},  // ADRV_0x200
    {0x345, 1,  8, .check_relay = false},  // ADRV_0x345
    {0x1DA, 1, 32, .check_relay = false},  // ADRV_0x1da
  };

  static const CanMsg HYUNDAI_CANFD_LFA_STEERING_TX_MSGS[] = {
    HYUNDAI_CANFD_CRUISE_BUTTON_TX_MSGS(2)
    HYUNDAI_CANFD_LFA_STEERING_COMMON_TX_MSGS(0)
    HYUNDAI_CANFD_SCC_CONTROL_COMMON_TX_MSGS(0, false)
  };

  // ADRV_0x160 is checked for radar liveness
  static const CanMsg HYUNDAI_CANFD_LFA_STEERING_LONG_TX_MSGS[] = {
    HYUNDAI_CANFD_CRUISE_BUTTON_TX_MSGS(2)
    HYUNDAI_CANFD_LFA_STEERING_COMMON_TX_MSGS(0)
    HYUNDAI_CANFD_SCC_CONTROL_COMMON_TX_MSGS(0, true)
    {0x160, 0, 16, .check_relay = true},  // ADRV_0x160
    {0x7D0, 0, 8, .check_relay = false},  // tester present for radar ECU disable
  };

  // the camera's ADRV_0x160 (AEB status) is forwarded
#define HYUNDAI_CANFD_LFA_STEERING_CAMERA_SCC_TX_MSGS(longitudinal) \
    HYUNDAI_CANFD_CRUISE_BUTTON_TX_MSGS(2) \
    HYUNDAI_CANFD_LFA_STEERING_COMMON_TX_MSGS(0) \
    HYUNDAI_CANFD_SCC_CONTROL_COMMON_TX_MSGS(0, (longitudinal)) \

  // angle steering straight to the MDPS on LFA_ALT, the camera's LFA and LFAHDA_CLUSTER are forwarded
#define HYUNDAI_CANFD_LFA_ALT_STEERING_CAMERA_SCC_CCNC_TX_MSGS(longitudinal) \
    {0xCB,  0, 24, .check_relay = true},            /* LFA_ALT */        \
    HYUNDAI_CANFD_SCC_CONTROL_COMMON_TX_MSGS(0, (longitudinal))          \
    {0x1CF, 2,  8, .check_relay = (longitudinal)},  /* CRUISE_BUTTONS */ \
    {0x161, 0, 32, .check_relay = true},            /* CCNC_0x161 */     \
    {0x162, 0, 32, .check_relay = true},            /* CCNC_0x162 */     \
    {0xEA,  2, 24, .check_relay = true},            /* MDPS */           \

  hyundai_common_init(param);

  safety_setup.hyundai_canfd_alt_buttons = GET_FLAG(param, HYUNDAI_PARAM_CANFD_ALT_BUTTONS);
  safety_setup.hyundai_canfd_lka_steer_msg_alt = GET_FLAG(param, HYUNDAI_PARAM_CANFD_LKA_STEER_MSG_ALT);
  safety_setup.hyundai_canfd_angle_steering = GET_FLAG(safety_setup.current_safety_param_sp, HYUNDAI_PARAM_SP_CANFD_ANGLE_STEERING);
  safety_setup.hyundai_canfd_angle_model_id = hyundai_get_angle_model_id(safety_setup.current_safety_param_sp);
  const bool lfa_alt_camera_scc = GET_FLAG(safety_setup.current_safety_param_sp, HYUNDAI_PARAM_SP_CANFD_LFA_ALT_STEER) &&
                                  !safety_setup.hyundai_canfd_lka_steer_msg && safety_setup.hyundai_camera_scc && safety_setup.hyundai_ccnc;
  const bool lfa_alt_interceptor = safety_setup.hyundai_canfd_lka_steer_msg && safety_setup.hyundai_canfd_adas_drv_interceptor;
  safety_setup.hyundai_canfd_lfa_alt_steer = safety_setup.hyundai_canfd_angle_steering && (lfa_alt_camera_scc || lfa_alt_interceptor);

  const bool ice_gas = !safety_setup.hyundai_ev_gas_signal && !safety_setup.hyundai_hybrid_gas_signal;

  safety_config ret;
  if (safety_setup.hyundai_longitudinal) {
    if (safety_setup.hyundai_canfd_lka_steer_msg) {
      static const RxCheck hyundai_canfd_lka_steer_msg_long_rx_checks[] = {
        HYUNDAI_CANFD_EV_HYBRID_GAS_ADDR_CHECK(1)
        HYUNDAI_CANFD_STD_BUTTONS_RX_CHECKS(1)
      };

      static const RxCheck hyundai_canfd_lka_steer_msg_long_ice_rx_checks[] = {
        HYUNDAI_CANFD_ICE_GAS_ADDR_CHECK(1)
        HYUNDAI_CANFD_STD_BUTTONS_RX_CHECKS(1)
      };

      static const RxCheck hyundai_canfd_lka_steer_msg_alt_buttons_long_rx_checks[] = {
        HYUNDAI_CANFD_EV_HYBRID_GAS_ADDR_CHECK(1)
        HYUNDAI_CANFD_ALT_BUTTONS_RX_CHECKS(1)
      };

      static const RxCheck hyundai_canfd_lka_steer_msg_alt_buttons_long_ice_rx_checks[] = {
        HYUNDAI_CANFD_ICE_GAS_ADDR_CHECK(1)
        HYUNDAI_CANFD_ALT_BUTTONS_RX_CHECKS(1)
      };

      if (safety_setup.hyundai_canfd_alt_buttons) {
        if (ice_gas) {
          SET_RX_CHECKS(hyundai_canfd_lka_steer_msg_alt_buttons_long_ice_rx_checks, ret);
        } else {
          SET_RX_CHECKS(hyundai_canfd_lka_steer_msg_alt_buttons_long_rx_checks, ret);
        }
      } else {
        if (ice_gas) {
          SET_RX_CHECKS(hyundai_canfd_lka_steer_msg_long_ice_rx_checks, ret);
        } else {
          SET_RX_CHECKS(hyundai_canfd_lka_steer_msg_long_rx_checks, ret);
        }
      }
      SET_TX_MSGS(HYUNDAI_CANFD_LKA_STEER_MSG_LONG_TX_MSGS, ret);

      if (safety_setup.hyundai_canfd_adas_drv_interceptor) {
        if (safety_setup.hyundai_canfd_lfa_alt_steer) {
          SET_TX_MSGS(HYUNDAI_CANFD_LFA_ALT_LONG_ADAS_DRV_INTERCEPTOR_TX_MSGS, ret);
        } else if (safety_setup.hyundai_ccnc) {
          if (safety_setup.hyundai_canfd_lka_steer_msg_alt) {
            SET_TX_MSGS(HYUNDAI_CANFD_LKA_STEER_MSG_ALT_LONG_ADAS_DRV_INTERCEPTOR_CCNC_TX_MSGS, ret);
          } else {
            SET_TX_MSGS(HYUNDAI_CANFD_LKA_STEER_MSG_LONG_ADAS_DRV_INTERCEPTOR_CCNC_TX_MSGS, ret);
          }
        } else {
          if (safety_setup.hyundai_canfd_lka_steer_msg_alt) {
            SET_TX_MSGS(HYUNDAI_CANFD_LKA_STEER_MSG_ALT_LONG_ADAS_DRV_INTERCEPTOR_TX_MSGS, ret);
          } else {
            SET_TX_MSGS(HYUNDAI_CANFD_LKA_STEER_MSG_LONG_ADAS_DRV_INTERCEPTOR_TX_MSGS, ret);
          }
        }
      }
    } else {
      // Longitudinal checks for LFA steering
      static const RxCheck hyundai_canfd_long_rx_checks[] = {
        HYUNDAI_CANFD_EV_HYBRID_GAS_ADDR_CHECK(0)
        HYUNDAI_CANFD_STD_BUTTONS_RX_CHECKS(0)
      };

      static const RxCheck hyundai_canfd_long_ice_rx_checks[] = {
        HYUNDAI_CANFD_ICE_GAS_ADDR_CHECK(0)
        HYUNDAI_CANFD_STD_BUTTONS_RX_CHECKS(0)
      };

      static const RxCheck hyundai_canfd_alt_buttons_long_rx_checks[] = {
        HYUNDAI_CANFD_EV_HYBRID_GAS_ADDR_CHECK(0)
        HYUNDAI_CANFD_ALT_BUTTONS_RX_CHECKS(0)
      };

      static const RxCheck hyundai_canfd_alt_buttons_long_ice_rx_checks[] = {
        HYUNDAI_CANFD_ICE_GAS_ADDR_CHECK(0)
        HYUNDAI_CANFD_ALT_BUTTONS_RX_CHECKS(0)
      };

      static const CanMsg hyundai_canfd_lfa_steering_camera_scc_tx_msgs[] = {
        HYUNDAI_CANFD_LFA_STEERING_CAMERA_SCC_TX_MSGS(true)
      };

      static const CanMsg hyundai_canfd_lfa_steering_camera_scc_ccnc_tx_msgs[] = {
        HYUNDAI_CANFD_LFA_STEERING_COMMON_TX_MSGS(0)
        HYUNDAI_CANFD_SCC_CONTROL_COMMON_TX_MSGS(0, true)
        {0x1CF, 2,  8, .check_relay = true},  // CRUISE_BUTTONS
        {0x161, 0, 32, .check_relay = true},  // CCNC_0x161
        {0x162, 0, 32, .check_relay = true},  // CCNC_0x162
        {0xEA,  2, 24, .check_relay = true},  // MDPS
      };

      if (safety_setup.hyundai_canfd_alt_buttons) {
        if (ice_gas) {
          SET_RX_CHECKS(hyundai_canfd_alt_buttons_long_ice_rx_checks, ret);
        } else {
          SET_RX_CHECKS(hyundai_canfd_alt_buttons_long_rx_checks, ret);
        }
      } else {
        if (ice_gas) {
          SET_RX_CHECKS(hyundai_canfd_long_ice_rx_checks, ret);
        } else {
          SET_RX_CHECKS(hyundai_canfd_long_rx_checks, ret);
        }
      }

      static const CanMsg hyundai_canfd_lfa_alt_steering_camera_scc_ccnc_tx_msgs[] = {
        HYUNDAI_CANFD_LFA_ALT_STEERING_CAMERA_SCC_CCNC_TX_MSGS(true)
      };

      if (safety_setup.hyundai_camera_scc) {
        if (safety_setup.hyundai_canfd_lfa_alt_steer) {
          SET_TX_MSGS(hyundai_canfd_lfa_alt_steering_camera_scc_ccnc_tx_msgs, ret);
        } else if (safety_setup.hyundai_ccnc) {
          SET_TX_MSGS(hyundai_canfd_lfa_steering_camera_scc_ccnc_tx_msgs, ret);
        } else {
          SET_TX_MSGS(hyundai_canfd_lfa_steering_camera_scc_tx_msgs, ret);
        }
      } else {
        SET_TX_MSGS(HYUNDAI_CANFD_LFA_STEERING_LONG_TX_MSGS, ret);
      }
    }
  } else {
    if (safety_setup.hyundai_canfd_lka_steer_msg) {
      // *** LKA steering checks ***
      // E-CAN is on bus 1, SCC messages are sent on cars with ADRV ECU.
      static const RxCheck hyundai_canfd_lka_steer_msg_rx_checks[] = {
        HYUNDAI_CANFD_EV_HYBRID_GAS_ADDR_CHECK(1)
        HYUNDAI_CANFD_STD_BUTTONS_RX_CHECKS(1)
        HYUNDAI_CANFD_SCC_ADDR_CHECK(1)
      };

      static const RxCheck hyundai_canfd_lka_steer_msg_ice_rx_checks[] = {
        HYUNDAI_CANFD_ICE_GAS_ADDR_CHECK(1)
        HYUNDAI_CANFD_STD_BUTTONS_RX_CHECKS(1)
        HYUNDAI_CANFD_SCC_ADDR_CHECK(1)
      };

      static const RxCheck hyundai_canfd_lka_steer_msg_alt_buttons_rx_checks[] = {
        HYUNDAI_CANFD_EV_HYBRID_GAS_ADDR_CHECK(1)
        HYUNDAI_CANFD_ALT_BUTTONS_RX_CHECKS(1)
        HYUNDAI_CANFD_SCC_ADDR_CHECK(1)
      };

      static const RxCheck hyundai_canfd_lka_steer_msg_alt_buttons_ice_rx_checks[] = {
        HYUNDAI_CANFD_ICE_GAS_ADDR_CHECK(1)
        HYUNDAI_CANFD_ALT_BUTTONS_RX_CHECKS(1)
        HYUNDAI_CANFD_SCC_ADDR_CHECK(1)
      };

      if (safety_setup.hyundai_canfd_alt_buttons) {
        if (ice_gas) {
          SET_RX_CHECKS(hyundai_canfd_lka_steer_msg_alt_buttons_ice_rx_checks, ret);
        } else {
          SET_RX_CHECKS(hyundai_canfd_lka_steer_msg_alt_buttons_rx_checks, ret);
        }
        if (safety_setup.hyundai_canfd_lka_steer_msg_alt) {
          SET_TX_MSGS(HYUNDAI_CANFD_LKA_STEER_MSG_ALT_ALT_BUTTONS_TX_MSGS, ret);
        } else {
          SET_TX_MSGS(HYUNDAI_CANFD_LKA_STEER_MSG_ALT_BUTTONS_TX_MSGS, ret);
        }
      } else {
        if (ice_gas) {
          SET_RX_CHECKS(hyundai_canfd_lka_steer_msg_ice_rx_checks, ret);
        } else {
          SET_RX_CHECKS(hyundai_canfd_lka_steer_msg_rx_checks, ret);
        }
        if (safety_setup.hyundai_canfd_lka_steer_msg_alt) {
          SET_TX_MSGS(HYUNDAI_CANFD_LKA_STEER_MSG_ALT_TX_MSGS, ret);
        } else {
          SET_TX_MSGS(HYUNDAI_CANFD_LKA_STEER_MSG_TX_MSGS, ret);
        }
      }

      if (safety_setup.hyundai_canfd_adas_drv_interceptor) {
        if (safety_setup.hyundai_canfd_lfa_alt_steer) {
          SET_TX_MSGS(HYUNDAI_CANFD_LFA_ALT_ADAS_DRV_INTERCEPTOR_TX_MSGS, ret);
        } else if (safety_setup.hyundai_ccnc) {
          if (safety_setup.hyundai_canfd_lka_steer_msg_alt) {
            SET_TX_MSGS(HYUNDAI_CANFD_LKA_STEER_MSG_ALT_ADAS_DRV_INTERCEPTOR_CCNC_TX_MSGS, ret);
          } else {
            SET_TX_MSGS(HYUNDAI_CANFD_LKA_STEER_MSG_ADAS_DRV_INTERCEPTOR_CCNC_TX_MSGS, ret);
          }
        } else {
          if (safety_setup.hyundai_canfd_lka_steer_msg_alt) {
            SET_TX_MSGS(HYUNDAI_CANFD_LKA_STEER_MSG_ALT_ADAS_DRV_INTERCEPTOR_TX_MSGS, ret);
          } else {
            SET_TX_MSGS(HYUNDAI_CANFD_LKA_STEER_MSG_ADAS_DRV_INTERCEPTOR_TX_MSGS, ret);
          }
        }
      }
    } else if (!safety_setup.hyundai_camera_scc) {
      // Radar sends SCC messages on these cars instead of camera
      static const RxCheck hyundai_canfd_radar_scc_rx_checks[] = {
        HYUNDAI_CANFD_EV_HYBRID_GAS_ADDR_CHECK(0)
        HYUNDAI_CANFD_STD_BUTTONS_RX_CHECKS(0)
        HYUNDAI_CANFD_SCC_ADDR_CHECK(0)
      };

      static const RxCheck hyundai_canfd_radar_scc_ice_rx_checks[] = {
        HYUNDAI_CANFD_ICE_GAS_ADDR_CHECK(0)
        HYUNDAI_CANFD_STD_BUTTONS_RX_CHECKS(0)
        HYUNDAI_CANFD_SCC_ADDR_CHECK(0)
      };

      static const RxCheck hyundai_canfd_alt_buttons_radar_scc_rx_checks[] = {
        HYUNDAI_CANFD_EV_HYBRID_GAS_ADDR_CHECK(0)
        HYUNDAI_CANFD_ALT_BUTTONS_RX_CHECKS(0)
        HYUNDAI_CANFD_SCC_ADDR_CHECK(0)
      };

      static const RxCheck hyundai_canfd_alt_buttons_radar_scc_ice_rx_checks[] = {
        HYUNDAI_CANFD_ICE_GAS_ADDR_CHECK(0)
        HYUNDAI_CANFD_ALT_BUTTONS_RX_CHECKS(0)
        HYUNDAI_CANFD_SCC_ADDR_CHECK(0)
      };

      SET_TX_MSGS(HYUNDAI_CANFD_LFA_STEERING_TX_MSGS, ret);

      if (safety_setup.hyundai_canfd_alt_buttons) {
        if (ice_gas) {
          SET_RX_CHECKS(hyundai_canfd_alt_buttons_radar_scc_ice_rx_checks, ret);
        } else {
          SET_RX_CHECKS(hyundai_canfd_alt_buttons_radar_scc_rx_checks, ret);
        }
      } else {
        if (ice_gas) {
          SET_RX_CHECKS(hyundai_canfd_radar_scc_ice_rx_checks, ret);
        } else {
          SET_RX_CHECKS(hyundai_canfd_radar_scc_rx_checks, ret);
        }
      }
    } else {
      // *** LFA steering checks ***
      // Camera sends SCC messages on LFA steering cars.
      // Both button messages exist on some platforms, so we ensure we track the correct one using flag
      static const RxCheck hyundai_canfd_rx_checks[] = {
        HYUNDAI_CANFD_EV_HYBRID_GAS_ADDR_CHECK(0)
        HYUNDAI_CANFD_STD_BUTTONS_RX_CHECKS(0)
        HYUNDAI_CANFD_SCC_ADDR_CHECK(2)
      };

      static const RxCheck hyundai_canfd_ice_rx_checks[] = {
        HYUNDAI_CANFD_ICE_GAS_ADDR_CHECK(0)
        HYUNDAI_CANFD_STD_BUTTONS_RX_CHECKS(0)
        HYUNDAI_CANFD_SCC_ADDR_CHECK(2)
      };

      static const RxCheck hyundai_canfd_alt_buttons_rx_checks[] = {
        HYUNDAI_CANFD_EV_HYBRID_GAS_ADDR_CHECK(0)
        HYUNDAI_CANFD_ALT_BUTTONS_RX_CHECKS(0)
        HYUNDAI_CANFD_SCC_ADDR_CHECK(2)
      };

      static const RxCheck hyundai_canfd_alt_buttons_ice_rx_checks[] = {
        HYUNDAI_CANFD_ICE_GAS_ADDR_CHECK(0)
        HYUNDAI_CANFD_ALT_BUTTONS_RX_CHECKS(0)
        HYUNDAI_CANFD_SCC_ADDR_CHECK(2)
      };

      static const CanMsg hyundai_canfd_lfa_steering_camera_scc_tx_msgs[] = {
        HYUNDAI_CANFD_LFA_STEERING_CAMERA_SCC_TX_MSGS(false)
      };

      static const CanMsg hyundai_canfd_lfa_steering_camera_scc_ccnc_tx_msgs[] = {
        HYUNDAI_CANFD_LFA_STEERING_CAMERA_SCC_TX_MSGS(false)
        {0x161, 0, 32, .check_relay = true},  // CCNC_0x161
        {0x162, 0, 32, .check_relay = true},  // CCNC_0x162
        {0xEA,  2, 24, .check_relay = true},  // MDPS
      };

      static const CanMsg hyundai_canfd_lfa_alt_steering_camera_scc_ccnc_tx_msgs[] = {
        HYUNDAI_CANFD_LFA_ALT_STEERING_CAMERA_SCC_CCNC_TX_MSGS(false)
      };

      if (safety_setup.hyundai_canfd_lfa_alt_steer) {
        SET_TX_MSGS(hyundai_canfd_lfa_alt_steering_camera_scc_ccnc_tx_msgs, ret);
      } else if (safety_setup.hyundai_ccnc) {
        SET_TX_MSGS(hyundai_canfd_lfa_steering_camera_scc_ccnc_tx_msgs, ret);
      } else {
        SET_TX_MSGS(hyundai_canfd_lfa_steering_camera_scc_tx_msgs, ret);
      }

      if (safety_setup.hyundai_canfd_alt_buttons) {
        if (ice_gas) {
          SET_RX_CHECKS(hyundai_canfd_alt_buttons_ice_rx_checks, ret);
        } else {
          SET_RX_CHECKS(hyundai_canfd_alt_buttons_rx_checks, ret);
        }
      } else {
        if (ice_gas) {
          SET_RX_CHECKS(hyundai_canfd_ice_rx_checks, ret);
        } else {
          SET_RX_CHECKS(hyundai_canfd_rx_checks, ret);
        }
      }
    }
  }

  return ret;
}

static const safety_hooks hyundai_canfd_hooks = {
  .init = hyundai_canfd_init,
  .rx = hyundai_canfd_rx_hook,
  .tx = hyundai_canfd_tx_hook,
  .get_counter = hyundai_canfd_get_counter,
  .get_checksum = hyundai_canfd_get_checksum,
  .compute_checksum = hyundai_common_canfd_compute_checksum,
};

#endif  // SAFETY_MODES_HYUNDAI_CANFD_H
