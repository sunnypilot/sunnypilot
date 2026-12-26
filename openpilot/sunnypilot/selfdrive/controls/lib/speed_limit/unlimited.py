"""Helpers for handling unrestricted speed limit markers."""
import math

from openpilot.common.constants import CV

UNLIMITED_CAR_KPH = 253.
# mapd reports OSM maxspeed=none (e.g. German Autobahn) as 145 km/h. No posted limit uses 145.
UNLIMITED_MAP_KPH = 145.
UNLIMITED_TARGET_MS = 130. * CV.KPH_TO_MS


def is_unlimited_car_limit(speed_ms: float) -> bool:
  return math.isclose(speed_ms * CV.MS_TO_KPH, UNLIMITED_CAR_KPH, abs_tol=0.1)


def is_unlimited_map_limit(speed_ms: float) -> bool:
  return is_unlimited_car_limit(speed_ms) or math.isclose(speed_ms * CV.MS_TO_KPH, UNLIMITED_MAP_KPH, abs_tol=0.1)
