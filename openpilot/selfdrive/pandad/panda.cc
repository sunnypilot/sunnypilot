#include "selfdrive/pandad/panda.h"

#include <unistd.h>

#include <algorithm>
#include <cassert>
#include <cstring>
#include <stdexcept>
#include <vector>

#include "openpilot/cereal/messaging/messaging.h"
#include "common/hardware/hw.h"
#include "common/swaglog.h"
#include "common/util.h"

const bool PANDAD_MAXOUT = getenv("PANDAD_MAXOUT") != nullptr;

namespace {

// Legacy health_t wire layout (version 16) emitted by unmodified comma 3 (dos, STM32F413) v0.10.0 firmware.
// Pure telemetry struct unpacker: keeps MCU firmware and safety code completely untouched.
struct __attribute__((packed)) health_v16_t {
  uint32_t uptime_pkt;
  uint32_t voltage_pkt;
  uint32_t current_pkt;
  uint32_t safety_tx_blocked_pkt;
  uint32_t safety_rx_invalid_pkt;
  uint32_t tx_buffer_overflow_pkt;
  uint32_t rx_buffer_overflow_pkt;
  uint32_t faults_pkt;
  uint8_t ignition_line_pkt;
  uint8_t ignition_can_pkt;
  uint8_t controls_allowed_pkt;
  uint8_t car_harness_status_pkt;
  uint8_t safety_mode_pkt;
  uint16_t safety_param_pkt;
  uint8_t fault_status_pkt;
  uint8_t power_save_enabled_pkt;
  uint8_t heartbeat_lost_pkt;
  uint16_t alternative_experience_pkt;
  float interrupt_load_pkt;
  uint8_t fan_power;
  uint8_t safety_rx_checks_invalid_pkt;
  uint16_t spi_error_count_pkt;
  uint8_t fan_stall_count;
  uint16_t sbu1_voltage_mV;
  uint16_t sbu2_voltage_mV;
  uint8_t som_reset_triggered;
};
static_assert(sizeof(health_v16_t) == 58, "health_v16_t size mismatch");

health_t translate_health_v16(const health_v16_t &v16) {
  health_t h = {};
  h.uptime_pkt = v16.uptime_pkt;
  h.voltage_pkt = static_cast<uint16_t>(std::min<uint32_t>(v16.voltage_pkt, 0xFFFFU));
  h.current_pkt = static_cast<uint16_t>(std::min<uint32_t>(v16.current_pkt, 0xFFFFU));
  h.safety_tx_blocked_pkt = v16.safety_tx_blocked_pkt;
  h.safety_rx_invalid_pkt = v16.safety_rx_invalid_pkt;
  h.tx_buffer_overflow_pkt = v16.tx_buffer_overflow_pkt;
  h.rx_buffer_overflow_pkt = v16.rx_buffer_overflow_pkt;
  h.faults_pkt = v16.faults_pkt;
  h.flags_pkt = 0U;
  if (v16.ignition_line_pkt)            h.flags_pkt |= HEALTH_FLAG_IGNITION_LINE;
  if (v16.ignition_can_pkt)             h.flags_pkt |= HEALTH_FLAG_IGNITION_CAN;
  if (v16.controls_allowed_pkt)         h.flags_pkt |= HEALTH_FLAG_CONTROLS_ALLOWED;
  if (v16.power_save_enabled_pkt)       h.flags_pkt |= HEALTH_FLAG_POWER_SAVE_ENABLED;
  if (v16.heartbeat_lost_pkt)           h.flags_pkt |= HEALTH_FLAG_HEARTBEAT_LOST;
  if (v16.safety_rx_checks_invalid_pkt) h.flags_pkt |= HEALTH_FLAG_SAFETY_RX_CHECKS_INVALID;
  if (v16.som_reset_triggered)          h.flags_pkt |= HEALTH_FLAG_SOM_RESET_TRIGGERED;
  h.car_harness_status_pkt = v16.car_harness_status_pkt;
  h.safety_mode_pkt = v16.safety_mode_pkt;
  h.safety_param_pkt = v16.safety_param_pkt;
  h.fault_status_pkt = v16.fault_status_pkt;
  h.alternative_experience_pkt = v16.alternative_experience_pkt;
  h.interrupt_load_pkt = static_cast<uint8_t>(std::clamp(v16.interrupt_load_pkt, 0.0f, 1.0f) * 255.0f + 0.5f);
  h.fan_power = v16.fan_power;
  h.spi_error_count_pkt = v16.spi_error_count_pkt;
  h.sbu1_voltage_mV = v16.sbu1_voltage_mV;
  h.sbu2_voltage_mV = v16.sbu2_voltage_mV;
  h.sound_output_level_pkt = 0U;
  h.temperature_pkt = 0U;
  return h;
}

}  // namespace

Panda::Panda(std::string serial) {
#ifndef __APPLE__
  if (Hardware::get_device_type() != cereal::InitData::DeviceType::TICI && util::file_exists("/dev/spidev0.0")) {
    try {
      handle = std::make_unique<PandaSpiHandle>(serial);
      LOGW("connected to %s over SPI", handle->hw_serial.c_str());
    } catch (std::exception &e) {
      handle.reset();
    }
  }
#endif
  if (!handle) {
    handle = std::make_unique<PandaUsbHandle>(serial);
    LOGW("connected to %s over USB", handle->hw_serial.c_str());
  }

  hw_type = get_hw_type();
  can_reset_communications();
}

std::string Panda::hw_serial() {
  return handle->hw_serial;
}

std::vector<std::string> Panda::list() {
  std::vector<std::string> serials;
#ifndef __APPLE__
  if (Hardware::get_device_type() != cereal::InitData::DeviceType::TICI && util::file_exists("/dev/spidev0.0")) {
    serials = PandaSpiHandle::list();
  }
#endif
  for (const auto &s : PandaUsbHandle::list()) {
    if (std::find(serials.begin(), serials.end(), s) == serials.end()) {
      serials.push_back(s);
    }
  }
  return serials;
}

void Panda::set_safety_model(cereal::CarParams::SafetyModel safety_model, uint16_t safety_param) {
  handle->control_write(0xdc, (uint16_t)safety_model, safety_param);
}

void Panda::set_alternative_experience(uint16_t alternative_experience, uint16_t safety_param_sp) {
  handle->control_write(0xdf, alternative_experience, safety_param_sp);
}

std::string Panda::serial_read(int port_number) {
  std::string ret;
  char buffer[USBPACKET_MAX_SIZE] = {};
  // Stock v0.10.0 comma 3 (dos) firmware uses 0xe0 (UART read) rather than 0xb6 (UART-less debug log read).
  const uint8_t req = (hw_type == cereal::PandaState::PandaType::DOS) ? 0xe0 : 0xb6;

  while (true) {
    int bytes_read = handle->control_read(req, port_number, 0, (unsigned char *)buffer, USBPACKET_MAX_SIZE);
    if (bytes_read <= 0) {
      break;
    }
    ret.append(buffer, bytes_read);
  }

  return ret;
}


cereal::PandaState::PandaType Panda::get_hw_type() {
  unsigned char hw_query[1] = {0};

  handle->control_read(0xc1, 0, 0, hw_query, 1);
  return (cereal::PandaState::PandaType)(hw_query[0]);
}

void Panda::set_fan_speed(uint16_t fan_speed) {
  handle->control_write(0xb1, fan_speed, 0);
}

uint16_t Panda::get_fan_speed() {
  uint16_t fan_speed_rpm = 0;
  handle->control_read(0xb2, 0, 0, (unsigned char*)&fan_speed_rpm, sizeof(fan_speed_rpm));
  return fan_speed_rpm;
}

void Panda::set_ir_pwr(uint16_t ir_pwr) {
  handle->control_write(0xb0, ir_pwr, 0);
}

std::optional<health_t> Panda::get_state() {
  if (hw_type == cereal::PandaState::PandaType::DOS) {
    health_v16_t v16 = {};
    int err = handle->control_read(0xd2, 0, 0, (unsigned char*)&v16, sizeof(v16));
    return (err >= static_cast<int>(sizeof(v16))) ? std::make_optional(translate_health_v16(v16)) : std::nullopt;
  }
  health_t health {0};
  int err = handle->control_read(0xd2, 0, 0, (unsigned char*)&health, sizeof(health));
  return err >= 0 ? std::make_optional(health) : std::nullopt;
}

std::optional<can_health_t> Panda::get_can_state(uint16_t can_number) {
  can_health_t can_health {0};
  int err = handle->control_read(0xc2, can_number, 0, (unsigned char*)&can_health, sizeof(can_health));
  return err >= 0 ? std::make_optional(can_health) : std::nullopt;
}

void Panda::set_loopback(bool loopback) {
  handle->control_write(0xe5, loopback, 0);
}

std::optional<std::vector<uint8_t>> Panda::get_firmware_version() {
  std::vector<uint8_t> fw_sig_buf(128);
  int read_1 = handle->control_read(0xd3, 0, 0, &fw_sig_buf[0], 64);
  int read_2 = handle->control_read(0xd4, 0, 0, &fw_sig_buf[64], 64);
  return ((read_1 == 64) && (read_2 == 64)) ? std::make_optional(fw_sig_buf) : std::nullopt;
}


bool Panda::up_to_date() {
  if (hw_type == cereal::PandaState::PandaType::DOS) {
    LOGW("legacy comma 3 (dos) panda: keeping unmodified stock F4 firmware");
    return true;
  }
  if (auto fw_sig = get_firmware_version()) {
    for (auto fn : { "panda.bin.signed", "panda_h7.bin.signed" }) {
      auto content = util::read_file(std::string("../../../panda/board/obj/") + fn);
      if (content.size() >= fw_sig->size() &&
          memcmp(content.data() + content.size() - fw_sig->size(), fw_sig->data(), fw_sig->size()) == 0) {
        return true;
      }
    }
  }
  return false;
}

void Panda::set_power_saving(bool power_saving) {
  handle->control_write(0xe7, power_saving, 0);
}


void Panda::send_heartbeat(bool engaged, bool engaged_mads) {
  handle->control_write(0xf3, engaged, engaged_mads);
}


void Panda::set_can_fd_auto(uint16_t bus, bool enabled) {
  if (hw_type == cereal::PandaState::PandaType::DOS) {
    return;
  }
  handle->control_write(0xe8, bus, enabled);
}


static uint8_t len_to_dlc(uint8_t len) {
  if (len <= 8) {
    return len;
  }
  if (len <= 24) {
    return 8 + ((len - 8) / 4) + ((len % 4) ? 1 : 0);
  } else {
    return 11 + (len / 16) + ((len % 16) ? 1 : 0);
  }
}

void Panda::pack_can_buffer(const capnp::List<cereal::CanData>::Reader &can_data_list,
                            std::function<void(uint8_t *, size_t)> write_func) {
  int32_t pos = 0;
  uint8_t send_buf[2 * USB_TX_SOFT_LIMIT];

  for (const auto &cmsg : can_data_list) {
    // check if the message is intended for this panda
    uint8_t bus = cmsg.getSrc();
    if (bus >= PANDA_BUS_OFFSET) {
      continue;
    }
    auto can_data = cmsg.getDat();
    uint8_t data_len_code = len_to_dlc(can_data.size());
    assert(can_data.size() <= 64);
    assert(can_data.size() == dlc_to_len[data_len_code]);

    can_header header = {};
    header.addr = cmsg.getAddress();
    header.extended = (cmsg.getAddress() >= 0x800) ? 1 : 0;
    header.data_len_code = data_len_code;
    header.bus = bus;
    header.checksum = 0;

    memcpy(&send_buf[pos], (uint8_t *)&header, sizeof(can_header));
    memcpy(&send_buf[pos + sizeof(can_header)], (uint8_t *)can_data.begin(), can_data.size());
    uint32_t msg_size = sizeof(can_header) + can_data.size();

    // set checksum
    ((can_header *) &send_buf[pos])->checksum = calculate_checksum(&send_buf[pos], msg_size);

    pos += msg_size;

    if (pos >= USB_TX_SOFT_LIMIT) {
      write_func(send_buf, pos);
      pos = 0;
    }
  }

  // send remaining packets
  if (pos > 0) write_func(send_buf, pos);
}

void Panda::can_send(const capnp::List<cereal::CanData>::Reader &can_data_list) {
  pack_can_buffer(can_data_list, [=](uint8_t* data, size_t size) {
    handle->bulk_write(3, data, size);
  });
}

bool Panda::can_receive(std::vector<can_frame>& out_vec) {
  // Check if enough space left in buffer to store RECV_SIZE data
  assert(receive_buffer_size + RECV_SIZE <= sizeof(receive_buffer));

  int recv = handle->bulk_read(0x81, &receive_buffer[receive_buffer_size], RECV_SIZE);

  if (PANDAD_MAXOUT) {
    static uint8_t junk[RECV_SIZE];
    handle->bulk_read(0xab, junk, RECV_SIZE - recv);
  }

  bool ret = true;
  if (recv > 0) {
    receive_buffer_size += recv;
    ret = unpack_can_buffer(receive_buffer, receive_buffer_size, out_vec);
  }
  return ret;
}

void Panda::can_reset_communications() {
  handle->control_write(0xc0, 0, 0);
}

bool Panda::unpack_can_buffer(uint8_t *data, uint32_t &size, std::vector<can_frame> &out_vec) {
  int pos = 0;

  while (pos <= size - sizeof(can_header)) {
    can_header header;
    memcpy(&header, &data[pos], sizeof(can_header));

    const uint8_t data_len = dlc_to_len[header.data_len_code];
    if (pos + sizeof(can_header) + data_len > size) {
      // we don't have all the data for this message yet
      break;
    }

    if (calculate_checksum(&data[pos], sizeof(can_header) + data_len) != 0) {
      LOGE("Panda CAN checksum failed");
      size = 0;
      can_reset_communications();
      return false;
    }

    can_frame &canData = out_vec.emplace_back();
    canData.address = header.addr;
    canData.src = header.bus;
    if (header.rejected) {
      canData.src += CAN_REJECTED_BUS_OFFSET;
    }
    if (header.returned) {
      canData.src += CAN_RETURNED_BUS_OFFSET;
    }

    canData.dat.assign((char *)&data[pos + sizeof(can_header)], data_len);

    pos += sizeof(can_header) + data_len;
  }

  // move the overflowing data to the beginning of the buffer for the next round
  memmove(data, &data[pos], size - pos);
  size -= pos;

  return true;
}

uint8_t Panda::calculate_checksum(uint8_t *data, uint32_t len) {
  uint8_t checksum = 0U;
  for (uint32_t i = 0U; i < len; i++) {
    checksum ^= data[i];
  }
  return checksum;
}
