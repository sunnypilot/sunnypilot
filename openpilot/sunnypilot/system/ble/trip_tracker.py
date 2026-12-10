"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math
import secrets
import time
from collections.abc import Callable
from dataclasses import dataclass, field

ENGAGED_STATUSES = ("engaged", "lat_only", "long_only")
ALL_STATUSES = ("engaged", "lat_only", "long_only", "override", "disengaged")
MAX_DT = 0.5
MAX_SEGMENTS = 64
MAX_COORDS = 160
COORD_MIN_DIST_M = 25.0
COORD_MIN_DT_S = 5.0
HARD_BRAKE_MIN_SPEED = 2.0  # m/s
HARD_BRAKE_DECEL_THRESHOLD = -3.5  # m/s^2
HARD_BRAKE_COOLDOWN = 3.0  # seconds


def _approx_dist_m(lat1: float, lng1: float, lat2: float, lng2: float) -> float:
  dlat = (lat2 - lat1) * 111_195.0
  dlng = (lng2 - lng1) * 111_195.0 * math.cos(math.radians((lat1 + lat2) * 0.5))
  return math.hypot(dlat, dlng)


def derive_engagement_status(
  ss_state: int | str,
  ss_enabled: bool,
  mads_available: bool,
  mads_enabled: bool,
  mads_state: int | str,
  override_long: bool = False,
) -> str:
  """Derive engagement status matching UIStateSP.update_status without importing raylib."""
  if ss_state in ("preEnabled", 1):
    return "override"

  if ss_state in ("overriding", 4):
    if not mads_available or override_long:
      return "override"

  if mads_state in ("paused", "overriding", 1, 4):
    return "override"

  if not mads_available:
    return "engaged" if ss_enabled else "disengaged"

  if not mads_enabled and not ss_enabled:
    return "disengaged"
  if mads_enabled and ss_enabled:
    return "engaged"
  if mads_enabled:
    return "lat_only"
  return "long_only"


@dataclass
class _Trip:
  id: str
  started_at_ms: int
  ended_at_ms: int | None = None
  state: str = "active"
  status: str = "disengaged"
  metric: bool = True
  duration_s: float = 0.0
  distance_m: float = 0.0
  dist: dict[str, float] = field(default_factory=lambda: dict.fromkeys(ALL_STATUSES, 0.0))
  time: dict[str, float] = field(default_factory=lambda: dict.fromkeys(ALL_STATUSES, 0.0))
  overrides: int = 0
  takeovers: int = 0
  hard_brakes: int = 0
  segments: list[list] = field(default_factory=list)  # [status, meters, seconds]
  coords: list[list] = field(default_factory=list)  # [t_s, lat, lng, status]
  pose_lat: float | None = None
  pose_lng: float | None = None
  pose_bearing: float | None = None
  pose_v_ego: float = 0.0


class TripTracker:
  def __init__(
    self,
    *,
    boot_token: str | None = None,
    wall: Callable[[], float] = time.time,  # noqa: TID251 unix epoch ms for phone display
    is_metric: Callable[[], bool] = lambda: True,
  ):
    self._boot_token = boot_token or secrets.token_hex(4)
    self._wall = wall
    self._is_metric = is_metric
    self._seq = 0
    self._trip: _Trip | None = None
    self._last_now: float | None = None
    self._last_status: str = "disengaged"
    self._last_hard_brake_at: float = -HARD_BRAKE_COOLDOWN

  def update(
    self,
    now: float,
    started: bool,
    status: str,
    v_ego: float,
    a_ego: float,
    lat: float | None = None,
    lng: float | None = None,
    bearing_deg: float | None = None,
  ) -> bool:
    """Advance trip state. Returns True if a significant state/event transition occurred."""
    if status not in ALL_STATUSES:
      status = "disengaged"

    if not started:
      if self._trip is not None and self._trip.state == "active":
        self._end_trip(now)
        return True
      self._last_now = None
      return False

    transitioned = False
    if self._trip is None or self._trip.state != "active":
      self._start_trip(now, status)
      transitioned = True

    trip = self._trip
    assert trip is not None

    dt = 0.0 if self._last_now is None else min(max(now - self._last_now, 0.0), MAX_DT)
    self._last_now = now

    dist = max(v_ego, 0.0) * dt
    trip.duration_s += dt
    trip.distance_m += dist
    trip.dist[status] += dist
    trip.time[status] += dt
    trip.status = status
    trip.metric = self._is_metric()

    if dt > 0.0 or not trip.segments:
      if trip.segments and trip.segments[-1][0] == status:
        trip.segments[-1][1] += dist
        trip.segments[-1][2] += dt
      else:
        trip.segments.append([status, dist, dt])
        if len(trip.segments) > MAX_SEGMENTS:
          # Merge the two oldest segments into one to bound payload size
          first = trip.segments.pop(0)
          trip.segments[0][1] += first[1]
          trip.segments[0][2] += first[2]

    if status != self._last_status:
      transitioned = True
      if status == "override" and self._last_status in ENGAGED_STATUSES:
        trip.overrides += 1
      elif status == "disengaged" and self._last_status in ENGAGED_STATUSES:
        trip.takeovers += 1
      self._last_status = status

    if v_ego > HARD_BRAKE_MIN_SPEED and a_ego < HARD_BRAKE_DECEL_THRESHOLD:
      if now - self._last_hard_brake_at >= HARD_BRAKE_COOLDOWN:
        trip.hard_brakes += 1
        self._last_hard_brake_at = now
        transitioned = True

    trip.pose_v_ego = max(v_ego, 0.0)
    if lat is not None and lng is not None and (abs(lat) > 1e-5 or abs(lng) > 1e-5):
      trip.pose_lat = lat
      trip.pose_lng = lng
      if bearing_deg is not None and math.isfinite(bearing_deg):
        trip.pose_bearing = bearing_deg % 360.0
      self._record_coord(trip, lat, lng, status)

    return transitioned

  def _record_coord(self, trip: _Trip, lat: float, lng: float, status: str) -> None:
    if not trip.coords:
      trip.coords.append([round(trip.duration_s, 1), round(lat, 5), round(lng, 5), status])
      return
    last_t, last_lat, last_lng, last_status = trip.coords[-1]
    dt = trip.duration_s - last_t
    dist = _approx_dist_m(last_lat, last_lng, lat, lng)
    if dist >= COORD_MIN_DIST_M or dt >= COORD_MIN_DT_S or status != last_status:
      trip.coords.append([round(trip.duration_s, 1), round(lat, 5), round(lng, 5), status])
      if len(trip.coords) > MAX_COORDS:
        # Keep endpoints and thin odd interior points to bound payload size
        trip.coords = [trip.coords[0]] + trip.coords[1:-1:2] + [trip.coords[-1]]

  def snapshot(self) -> dict | None:
    trip = self._trip
    if trip is None:
      return None
    out = {
      "id": trip.id,
      "state": trip.state,
      "status": trip.status,
      "metric": trip.metric,
      "started_at": trip.started_at_ms,
      "ended_at": trip.ended_at_ms,
      "duration_s": round(trip.duration_s, 1),
      "distance_m": round(trip.distance_m, 1),
      "dist": {k: round(v, 1) for k, v in trip.dist.items()},
      "time": {k: round(v, 1) for k, v in trip.time.items()},
      "overrides": trip.overrides,
      "takeovers": trip.takeovers,
      "hard_brakes": trip.hard_brakes,
      "segments": [[s, round(m, 1), round(sec, 1)] for s, m, sec in trip.segments],
      "coords": trip.coords,
    }
    if trip.pose_lat is not None and trip.pose_lng is not None:
      out["pose"] = {
        "lat": round(trip.pose_lat, 6),
        "lng": round(trip.pose_lng, 6),
        "bearing": round(trip.pose_bearing, 1) if trip.pose_bearing is not None else None,
        "v_ego": round(trip.pose_v_ego, 2),
      }
    return out

  def _start_trip(self, now: float, status: str) -> None:
    self._seq += 1
    self._trip = _Trip(
      id=f"{self._boot_token}-{self._seq}",
      started_at_ms=int(self._wall() * 1000),
      status=status,
      metric=self._is_metric(),
    )
    self._last_now = now
    self._last_status = status
    self._last_hard_brake_at = now - HARD_BRAKE_COOLDOWN

  def _end_trip(self, now: float) -> None:
    trip = self._trip
    if trip is None:
      return
    trip.state = "ended"
    trip.ended_at_ms = int(self._wall() * 1000)
    self._last_now = None
    self._last_status = "disengaged"
