"""Helpers for handling unrestricted speed limit markers."""
import math

from openpilot.common.constants import CV

UNLIMITED_CAR_KPH = 253.
UNLIMITED_TARGET_MS = 130. * CV.KPH_TO_MS


def is_unlimited_car_limit(speed_ms: float) -> bool:
  return math.isclose(speed_ms * CV.MS_TO_KPH, UNLIMITED_CAR_KPH, abs_tol=0.1)
