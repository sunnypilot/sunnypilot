"""Shared destination handling for the navigation stack.

The destination is the existing ``NavDestination`` JSON parameter.  Keep all writers on this helper so the on-road UI,
Athena and any future caller agree on the payload and validation.
"""
from __future__ import annotations

import math
from typing import TYPE_CHECKING

if TYPE_CHECKING:
  from openpilot.common.params import Params

PARAM = "NavDestination"
LATITUDE_RANGE = (-90.0, 90.0)
LONGITUDE_RANGE = (-180.0, 180.0)


class InvalidDestination(ValueError):
  pass


def validate_coordinates(latitude: float, longitude: float) -> tuple[float, float]:
  """Return finite floats inside the legal latitude/longitude ranges."""
  try:
    lat, lon = float(latitude), float(longitude)
  except (TypeError, ValueError) as exc:
    raise InvalidDestination("destination coordinates must be numbers") from exc
  if not (math.isfinite(lat) and math.isfinite(lon)):
    raise InvalidDestination("destination coordinates must be finite")
  if not LATITUDE_RANGE[0] <= lat <= LATITUDE_RANGE[1]:
    raise InvalidDestination("latitude must be between -90 and 90")
  if not LONGITUDE_RANGE[0] <= lon <= LONGITUDE_RANGE[1]:
    raise InvalidDestination("longitude must be between -180 and 180")
  return lat, lon


def _params(params: Params | None) -> Params:
  if params is not None:
    return params
  # Imported lazily so pure validation/parsing works without the built params library.
  from openpilot.common.params import Params
  return Params()


def set_destination(latitude: float, longitude: float, params: Params | None = None) -> dict[str, float]:
  """Write the existing NavDestination parameter and return the stored payload."""
  lat, lon = validate_coordinates(latitude, longitude)
  destination = {"latitude": lat, "longitude": lon}
  _params(params).put(PARAM, destination, block=True)
  return destination


# The request names this helper as "the shared NavDestination setter".
set_nav_destination = set_destination


def clear_destination(params: Params | None = None) -> None:
  _params(params).remove(PARAM)


clear_nav_destination = clear_destination


def get_destination(params: Params | None = None) -> dict[str, float] | None:
  """Read and validate the existing NavDestination parameter."""
  raw = _params(params).get(PARAM)
  if not isinstance(raw, dict):
    return None
  try:
    lat, lon = validate_coordinates(raw.get("latitude"), raw.get("longitude"))
  except InvalidDestination:
    return None
  return {"latitude": lat, "longitude": lon}


def destination_from_text(latitude: str, longitude: str) -> dict[str, float]:
  """Parse two text-field values without touching Params (used by the UI)."""
  try:
    lat, lon = float(latitude.strip()), float(longitude.strip())
  except (AttributeError, ValueError) as exc:
    raise InvalidDestination("enter a latitude and longitude") from exc
  lat, lon = validate_coordinates(lat, lon)
  return {"latitude": lat, "longitude": lon}
