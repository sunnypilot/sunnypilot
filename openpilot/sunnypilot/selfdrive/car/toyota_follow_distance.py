from __future__ import annotations

from typing import cast

from opendbc.car import Bus, structs
from opendbc.car.interfaces import CarInterfaceBase
from opendbc.car.toyota.carstate import CarState as ToyotaCarState
from opendbc.car.toyota.values import ToyotaFlags
from openpilot.cereal import log, messaging
from openpilot.common.params import Params


PERSONALITY_BY_DISTANCE = {
  1: log.LongitudinalPersonality.relaxed,
  2: log.LongitudinalPersonality.standard,
  3: log.LongitudinalPersonality.aggressive,
}


def uses_factory_follow_distance(CP: structs.CarParams | None) -> bool:
  return (CP is not None and CP.brand == "toyota" and bool(CP.flags & ToyotaFlags.SECOC)
          and CP.openpilotLongitudinalControl and not CP.passive)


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
