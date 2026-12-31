"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

from opendbc.car import structs
from opendbc.car.can_definitions import CanData

LEFT_SIDE = 0x41
RIGHT_SIDE = 0x42

# BLINDSPOTD1/D2 are zone codes: 0 when idle, ~46-53 for a detection; lower values are noise.
BLINDSPOT_NOISE_FLOOR = 35
POLL_RESPONSE_SID = 0x61
# A target at the zone edge alternates detection and clear replies; hold so the output does not flicker.
BLINDSPOT_HOLD_FRAMES = 100  # CarState frames, 1 s

# Drop the session below 6 mph (it breaks the eagle-eye camera); re-enable above 7 mph to avoid toggling.
MIN_BSM_DEBUG_SPEED = 2.7  # m/s, ~6 mph
BSM_DEBUG_ENABLE_SPEED = 3.1  # m/s, ~7 mph
E_BSM_RATE = 20  # frames between polls


def create_set_bsm_debug_mode(side: int, enabled: bool) -> CanData:
  dat = b"\x02\x10\x60\x00\x00\x00\x00" if enabled else b"\x02\x10\x01\x00\x00\x00\x00"
  return CanData(0x750, bytes([side]) + dat, 0)


def create_bsm_polling_status(side: int) -> CanData:
  return CanData(0x750, bytes([side]) + b"\x02\x21\x69\x00\x00\x00\x00", 0)


class EnhancedBsmCarState:
  def __init__(self):
    self._hold = {LEFT_SIDE: 0, RIGHT_SIDE: 0}

  def update(self, cp) -> tuple[bool, bool]:
    for side in self._hold:
      self._hold[side] = max(0, self._hold[side] - 1)

    debug = cp.vl_all["DEBUG"]
    for side, sid, d1, d2 in zip(debug["BLINDSPOTSIDE"], debug["SERVICE_ID"], debug["BLINDSPOTD1"], debug["BLINDSPOTD2"], strict=True):
      if side in self._hold and sid == POLL_RESPONSE_SID and (d1 > BLINDSPOT_NOISE_FLOOR or d2 > BLINDSPOT_NOISE_FLOOR):
        self._hold[side] = BLINDSPOT_HOLD_FRAMES

    return self._hold[LEFT_SIDE] > 0, self._hold[RIGHT_SIDE] > 0


class _BsmSideController:
  def __init__(self, side: int):
    self.side = side
    self.debug_enabled = False
    self.last_poll_frame = 0

  def update(self, frame: int, poll_phase: int, vego: float) -> list[CanData]:
    can_sends = []

    vego_ok = vego > (MIN_BSM_DEBUG_SPEED if self.debug_enabled else BSM_DEBUG_ENABLE_SPEED)

    if vego_ok:
      if not self.debug_enabled:
        can_sends.append(create_set_bsm_debug_mode(self.side, True))
        self.debug_enabled = True
        self.last_poll_frame = frame
      elif frame % E_BSM_RATE == poll_phase:
        can_sends.append(create_bsm_polling_status(self.side))
        self.last_poll_frame = frame
      return can_sends

    if self.debug_enabled and frame - self.last_poll_frame > 50:
      can_sends.append(create_set_bsm_debug_mode(self.side, False))
      self.debug_enabled = False

    return can_sends


class EnhancedBsmCarController:
  def __init__(self):
    self._left = _BsmSideController(LEFT_SIDE)
    self._right = _BsmSideController(RIGHT_SIDE)

  def update(self, CS: structs.CarState, frame: int) -> list[CanData]:
    if frame <= 200:
      return []

    can_sends = self._left.update(frame, E_BSM_RATE // 4, CS.out.vEgo)
    can_sends += self._right.update(frame, 3 * E_BSM_RATE // 4, CS.out.vEgo)
    return can_sends
