"""Route status derived from the actual navRoute/navInstruction state.

The UI should never present a remembered destination as an active route.  This tracker keeps the four states the
destination dialog exposes: set, unavailable, cleared and recomputed.
"""
from __future__ import annotations

from enum import StrEnum
from dataclasses import dataclass

import numpy as np

from openpilot.selfdrive.navigation.route import cumulative_distance


class RouteState(StrEnum):
  CLEARED = "cleared"
  SET = "set"
  ACTIVE = "active"
  UNAVAILABLE = "unavailable"
  RECOMPUTED = "recomputed"


@dataclass(frozen=True)
class RouteStatus:
  state: RouteState
  message: str
  detail: str = ""
  route_distance_m: float = 0.0

  @property
  def is_active(self) -> bool:
    return self.state in (RouteState.ACTIVE, RouteState.RECOMPUTED)


WAITING_TIMEOUT_S = 8.0
RECOMPUTED_HOLD_S = 5.0


class RouteStatusTracker:
  """Compare successive destination/route snapshots and report what the UI can actually show."""

  def __init__(self, waiting_timeout_s: float = WAITING_TIMEOUT_S, recomputed_hold_s: float = RECOMPUTED_HOLD_S):
    self.waiting_timeout_s = waiting_timeout_s
    self.recomputed_hold_s = recomputed_hold_s
    self._destination: tuple[float, float] | None = None
    self._requested_at: float | None = None
    self._active_route_key: tuple | None = None
    self._recomputed_at: float | None = None

  @staticmethod
  def _key(destination: dict | None) -> tuple[float, float] | None:
    if not isinstance(destination, dict):
      return None
    try:
      return round(float(destination["latitude"]), 7), round(float(destination["longitude"]), 7)
    except (KeyError, TypeError, ValueError):
      return None

  @staticmethod
  def _route_key_of(coordinates) -> tuple | None:
    if coordinates is None or len(coordinates) < 2:
      return None
    return tuple((round(float(c[0]), 6), round(float(c[1]), 6)) for c in coordinates)

  @staticmethod
  def _route_distance(coordinates) -> float:
    if coordinates is None or len(coordinates) < 2:
      return 0.0
    try:
      return float(cumulative_distance(np.asarray(coordinates, dtype=np.float64).reshape((-1, 2)))[-1])
    except (IndexError, TypeError, ValueError):
      return 0.0

  def update(self, destination: dict | None, route_coordinates, instruction_valid: bool, now: float) -> RouteStatus:
    destination_key = self._key(destination)
    route_key = self._route_key_of(route_coordinates)
    distance = self._route_distance(route_coordinates)

    if destination_key is None:
      self._destination = self._requested_at = self._active_route_key = self._recomputed_at = None
      return RouteStatus(RouteState.CLEARED, "No destination set", "Set a coordinate to request a route.")

    if destination_key != self._destination:
      self._destination = destination_key
      self._requested_at = now
      self._active_route_key = None
      self._recomputed_at = None
      # A new destination invalidates the old route immediately, even if navd has not answered yet.
      if route_key is not None and instruction_valid:
        self._active_route_key = route_key
        return RouteStatus(RouteState.SET, "Destination set — route received", f"{distance / 1000:.1f} km", distance)
      return RouteStatus(RouteState.SET, "Destination set — requesting route", "Waiting for the navigation service.")

    if route_key is None or not instruction_valid:
      self._active_route_key = None
      self._recomputed_at = None
      if self._requested_at is not None and now - self._requested_at < self.waiting_timeout_s:
        return RouteStatus(RouteState.SET, "Destination set — requesting route", "Waiting for the navigation service.")
      return RouteStatus(RouteState.UNAVAILABLE, "Route unavailable", "Check GPS and the route service connection.")

    if self._active_route_key is None:
      self._active_route_key = route_key
      return RouteStatus(RouteState.ACTIVE, "Route active", f"{distance / 1000:.1f} km", distance)

    if route_key != self._active_route_key:
      self._active_route_key = route_key
      self._recomputed_at = now
      return RouteStatus(RouteState.RECOMPUTED, "Route updated — recomputed", f"{distance / 1000:.1f} km", distance)

    if self._recomputed_at is not None and now - self._recomputed_at < self.recomputed_hold_s:
      return RouteStatus(RouteState.RECOMPUTED, "Route updated — recomputed", f"{distance / 1000:.1f} km", distance)

    self._recomputed_at = None
    return RouteStatus(RouteState.ACTIVE, "Route active", f"{distance / 1000:.1f} km", distance)
