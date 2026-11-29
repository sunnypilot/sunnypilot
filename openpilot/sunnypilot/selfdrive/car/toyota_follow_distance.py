from __future__ import annotations

from typing import cast

from opendbc.car import Bus, structs
from opendbc.car.interfaces import CarInterfaceBase
from opendbc.car.toyota.carstate import CarState as ToyotaCarState
from opendbc.car.toyota.values import CAR
from openpilot.cereal import log, messaging
from openpilot.common.params import Params


PERSONALITY_BY_DISTANCE = {
  1: log.LongitudinalPersonality.relaxed,
  2: log.LongitudinalPersonality.standard,
  3: log.LongitudinalPersonality.aggressive,
}


def uses_factory_follow_distance(CP: structs.CarParams | None) -> bool:
  return CP is not None and CP.carFingerprint == CAR.TOYOTA_RAV4_PRIME and CP.openpilotLongitudinalControl and not CP.passive


def factory_follow_distance_configured(params: Params) -> bool:
  cp_bytes = params.get("CarParams") or params.get("CarParamsPersistent")
  return cp_bytes is not None and uses_factory_follow_distance(messaging.log_from_bytes(cp_bytes, structs.CarParams))


class ToyotaFollowDistance:
  def __init__(self, CI: CarInterfaceBase, params: Params):
    self.car_state = cast(ToyotaCarState, CI.CS)
    self.parser = CI.can_parsers[Bus.pt]
    # Toyota registers this message on first access. Make the first CAN batch eligible too.
    self.parser.vl["PCM_CRUISE_2"]
    self.params = params
    self.personality: int | None = None

  def update(self) -> None:
    # The parser retains the last value in vl when the PCM frame stops arriving.
    if not self.parser.vl_all["PCM_CRUISE_2"]["PCM_FOLLOW_DISTANCE"]:
      return
    personality = PERSONALITY_BY_DISTANCE.get(self.car_state.pcm_follow_distance)
    if personality is None or personality == self.personality:
      return
    if self.personality is not None or personality != self.params.get("LongitudinalPersonality", return_default=True):
      self.params.put("LongitudinalPersonality", personality)
    self.personality = personality

  def controller_command(self, CC: structs.CarControl) -> structs.CarControl:
    # Toyota's controller otherwise tries to cycle the factory gap to match the HUD request.
    # Give it back the same raw PCM value it compares against, including 0 when unavailable.
    bars = 4 - int(self.car_state.pcm_follow_distance)
    if CC.hudControl.leadDistanceBars == bars:
      return CC
    command = CC.as_builder()
    command.hudControl.leadDistanceBars = bars
    return command.as_reader()
