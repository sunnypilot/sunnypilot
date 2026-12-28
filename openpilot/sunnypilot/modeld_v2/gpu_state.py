import ctypes
from typing import TYPE_CHECKING, cast

from tinygrad.device import Device

from openpilot.common.swaglog import cloudlog
from openpilot.selfdrive.modeld.modeld import ChestnutGpuState

if TYPE_CHECKING:
  from tinygrad.runtime.ops_nv import NVDevice

NV2080_CTRL_CMD_THERMAL_SYSTEM_EXECUTE_V2 = 0x20800513
THERMAL_SYSTEM_GET_STATUS_SENSOR_READING = 0x1500


class GpuState(ChestnutGpuState):
  def send(self) -> None:
    if self.big and "NV" in Device._opened_devices and self.sends % 100 == 0:
      try:
        device = cast("NVDevice", Device["NV"])
        # the generated thermal structs only exist for some driver versions, so the params are laid out by hand:
        # api 1.0, 44-byte instructions, one instruction reading sensor 0 (the gpu), its value lands in word 10
        words = (ctypes.c_int32 * (6 + 32 * 11))(1, 0, 44, 0, 0, 1, 0, 0, THERMAL_SYSTEM_GET_STATUS_SENSOR_READING, 0)
        device.iface.rm_control(device.subdevice, NV2080_CTRL_CMD_THERMAL_SYSTEM_EXECUTE_V2, words)
        self.metrics, self.valid = {'tempC': words[10]}, True
      except Exception:
        if self.valid:
          cloudlog.exception("chestnut state read failed")
        self.valid = False
        self.metrics = {}
    super().send()
