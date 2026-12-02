"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import json
import os
import threading
import time
from collections.abc import Callable
from dataclasses import dataclass

from openpilot.common.swaglog import cloudlog
from openpilot.sunnypilot.system.ble.trip_tracker import TripTracker, derive_engagement_status

AVAILABLE_TOPICS = ("trip", "driving")
MIN_HZ = 0.2
MAX_HZ = 5.0
DEFAULT_HZ = 1.0
WORKER_PERIOD = 0.1  # 10 Hz


@dataclass
class _Sub:
  hz: float
  last_sent: float = 0.0
  dirty: bool = True
  last_ended_trip_id: str | None = None


class TelemetryHub:
  def __init__(self, *, wall: Callable[[], float] = time.time):  # noqa: TID251 unix epoch ms in telemetry envelope
    self._wall = wall
    self._lock = threading.Lock()
    self._subs: dict[str, dict[str, _Sub]] = {}  # device -> topic -> _Sub
    self._latest: dict[str, dict | None] = {}
    self._r_fd, self._w_fd = os.pipe()
    os.set_blocking(self._r_fd, False)
    os.set_blocking(self._w_fd, False)

  @property
  def wakeup_fd(self) -> int:
    return self._r_fd

  def drain_wakeup(self) -> None:
    while True:
      try:
        if not os.read(self._r_fd, 64):
          break
      except BlockingIOError:
        break
      except OSError:
        break

  def close(self) -> None:
    for fd in (self._r_fd, self._w_fd):
      try:
        os.close(fd)
      except OSError:
        pass

  def _wake(self) -> None:
    try:
      os.write(self._w_fd, b"\x01")
    except (BlockingIOError, OSError):
      pass

  def subscribe(self, device: str, topics: dict, now: float) -> dict[str, float]:
    subscribed: dict[str, float] = {}
    with self._lock:
      dev_subs = self._subs.setdefault(device, {})
      for topic, cfg in topics.items():
        if topic not in AVAILABLE_TOPICS:
          continue
        raw_hz = cfg.get("hz", DEFAULT_HZ) if isinstance(cfg, dict) else DEFAULT_HZ
        try:
          hz = max(MIN_HZ, min(MAX_HZ, float(raw_hz)))
        except (TypeError, ValueError):
          hz = DEFAULT_HZ
        existing = dev_subs.get(topic)
        if existing is not None:
          existing.hz = hz
          existing.dirty = True
        else:
          dev_subs[topic] = _Sub(hz=hz, last_sent=0.0, dirty=True)
        subscribed[topic] = hz
      has_latest = any(self._latest.get(t) is not None for t in subscribed)
    if has_latest:
      self._wake()
    return subscribed

  def unsubscribe(self, device: str, topics: list[str] | None = None) -> None:
    with self._lock:
      if not topics:
        self._subs.pop(device, None)
        return
      dev_subs = self._subs.get(device)
      if dev_subs is None:
        return
      for topic in topics:
        dev_subs.pop(topic, None)
      if not dev_subs:
        self._subs.pop(device, None)

  def remove_device(self, device: str) -> None:
    with self._lock:
      self._subs.pop(device, None)

  def update_topic(self, topic: str, data: dict | None, *, force_push: bool = False) -> None:
    wake = False
    with self._lock:
      self._latest[topic] = data
      if data is not None:
        for dev_subs in self._subs.values():
          sub = dev_subs.get(topic)
          if sub is not None:
            if force_push:
              sub.dirty = True
            wake = True
    if wake and force_push:
      self._wake()

  def drain(self, now: float) -> list[tuple[str, bytes]]:
    self.drain_wakeup()
    out: list[tuple[str, bytes]] = []
    ts_ms = int(self._wall() * 1000)
    with self._lock:
      for device, dev_subs in list(self._subs.items()):
        for topic, sub in list(dev_subs.items()):
          data = self._latest.get(topic)
          if data is None:
            continue
          if topic == "trip" and data.get("state") == "ended":
            trip_id = data.get("id")
            if sub.last_ended_trip_id == trip_id and not sub.dirty:
              continue
            sub.last_ended_trip_id = trip_id
          interval = 1.0 / sub.hz
          if not sub.dirty and (now - sub.last_sent) < interval:
            continue
          sub.dirty = False
          sub.last_sent = now
          payload = json.dumps({"t": topic, "ts": ts_ms, "d": data}, separators=(",", ":")).encode("utf-8")
          out.append((device, payload))
    return out


class CerealTelemetryWorker:
  def __init__(self, params, hub: TelemetryHub, tracker: TripTracker | None = None):
    self._params = params
    self._hub = hub
    self._tracker = tracker or TripTracker(is_metric=lambda: self._params.get_bool("IsMetric"))
    self._stop = threading.Event()
    self._thread: threading.Thread | None = None

  def start(self) -> None:
    if self._thread is not None and self._thread.is_alive():
      return
    self._stop.clear()
    self._thread = threading.Thread(target=self._run, name="ble-telemetry", daemon=True)
    self._thread.start()

  def stop(self) -> None:
    self._stop.set()
    if self._thread is not None:
      self._thread.join(timeout=1.5)
      self._thread = None

  def _run(self) -> None:
    try:
      import cereal.messaging as messaging
    except ImportError:
      try:
        import openpilot.cereal.messaging as messaging
      except Exception:
        cloudlog.exception("ble telemetry: failed to import cereal.messaging")
        return
    except Exception:
      cloudlog.exception("ble telemetry: failed to import cereal.messaging")
      return

    sm = messaging.SubMaster([
      "deviceState", "carState", "selfdriveState", "selfdriveStateSP", "onroadEvents", "gpsLocationExternal", "gpsLocation",
    ])
    while not self._stop.is_set():
      try:
        sm.update(0)
        now = time.monotonic()
        started = bool(sm["deviceState"].started) if sm.valid["deviceState"] else False
        cs = sm["carState"] if sm.valid["carState"] else None
        v_ego = float(cs.vEgo) if cs is not None else 0.0
        a_ego = float(cs.aEgo) if cs is not None else 0.0

        lat, lng = None, None
        for gps_svc in ("gpsLocationExternal", "gpsLocation"):
          if sm.valid[gps_svc]:
            gps = sm[gps_svc]
            if gps.hasFix:
              lat, lng = float(gps.latitude), float(gps.longitude)
              break

        if sm.valid["selfdriveState"] and sm.valid["selfdriveStateSP"]:
          ss = sm["selfdriveState"]
          ss_sp = sm["selfdriveStateSP"]
          events = sm["onroadEvents"] if sm.valid["onroadEvents"] else ()
          override_long = any(e.overrideLongitudinal for e in events)
          status = derive_engagement_status(
            ss_state=ss.state.raw if hasattr(ss.state, "raw") else ss.state,
            ss_enabled=bool(ss.enabled),
            mads_available=bool(ss_sp.mads.available),
            mads_enabled=bool(ss_sp.mads.enabled),
            mads_state=ss_sp.mads.state.raw if hasattr(ss_sp.mads.state, "raw") else ss_sp.mads.state,
            override_long=override_long,
          )
        elif sm.valid["selfdriveState"]:
          ss = sm["selfdriveState"]
          status = derive_engagement_status(
            ss_state=ss.state.raw if hasattr(ss.state, "raw") else ss.state,
            ss_enabled=bool(ss.enabled),
            mads_available=False,
            mads_enabled=False,
            mads_state=0,
          )
        else:
          status = "disengaged"

        transitioned = self._tracker.update(
          now, started=started, status=status, v_ego=v_ego, a_ego=a_ego, lat=lat, lng=lng,
        )
        snap = self._tracker.snapshot()
        self._hub.update_topic("trip", snap, force_push=transitioned)

        if started and cs is not None:
          self._hub.update_topic("driving", {
            "v_ego": round(v_ego, 2),
            "a_ego": round(a_ego, 2),
            "v_cruise": round(float(cs.vCruise), 2),
            "status": status,
            "gas_pressed": bool(cs.gasPressed),
            "brake_pressed": bool(cs.brakePressed),
            "steering_pressed": bool(cs.steeringPressed),
          })
      except Exception:
        cloudlog.exception("ble telemetry: worker step failed")
      self._stop.wait(WORKER_PERIOD)
