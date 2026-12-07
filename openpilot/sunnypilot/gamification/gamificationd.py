#!/usr/bin/env python3
"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

import signal
import time

from openpilot.cereal import custom, messaging
from openpilot.common.params import Params
from openpilot.common.realtime import Ratekeeper, drop_realtime
from openpilot.common.swaglog import cloudlog
from openpilot.sunnypilot.gamification.classifier import TripClassifier
from openpilot.sunnypilot.gamification.db import GamificationDB
from openpilot.sunnypilot.gamification.models import TripSample
from openpilot.sunnypilot.gamification.paths import is_gamification_enabled

MADSState = custom.ModularAssistiveDrivingSystem.ModularAssistiveDrivingSystemState
POLL_HZ = 5


def _read_active_model(sm: messaging.SubMaster, params: Params) -> tuple[str, str]:
  if sm.valid["modelManagerSP"]:
    bundle = sm["modelManagerSP"].activeBundle
    internal = getattr(bundle, "internalName", "") or ""
    display = getattr(bundle, "displayName", "") or internal
    if internal:
      return internal, display

  for key in ("ModelManager_ActiveBundleChestnut", "ModelManager_ActiveBundle"):
    try:
      raw = params.get(key)
      if isinstance(raw, dict) and raw.get("internalName"):
        return str(raw["internalName"]), str(raw.get("displayName") or raw["internalName"])
    except Exception:
      pass
  return "default", "Default"


def main() -> None:
  drop_realtime()

  params = Params()
  if not is_gamification_enabled(params):
    # Stay idle while onroad if disabled so manager doesn't respawn loop
    stop = False

    def _idle_stop(signum, frame):
      nonlocal stop
      stop = True

    signal.signal(signal.SIGINT, _idle_stop)
    signal.signal(signal.SIGTERM, _idle_stop)
    while not stop:
      time.sleep(1.0)
    return

  stop_requested = False

  def _handle_stop(signum, frame):
    nonlocal stop_requested
    stop_requested = True

  signal.signal(signal.SIGINT, _handle_stop)
  signal.signal(signal.SIGTERM, _handle_stop)

  sm = messaging.SubMaster([
    "carState",
    "selfdriveState",
    "selfdriveStateSP",
    "driverMonitoringState",
    "modelManagerSP",
  ])
  rk = Ratekeeper(POLL_HZ, print_delay_threshold=None)
  classifier = TripClassifier()

  last_t = time.monotonic()
  model_id, model_name = _read_active_model(sm, params)
  model_check_counter = 0

  try:
    while not stop_requested:
      sm.update(0)
      now = time.monotonic()
      dt = now - last_t
      last_t = now

      if sm.valid["carState"]:
        cs = sm["carState"]
        ss_enabled = bool(sm["selfdriveState"].enabled) if sm.valid["selfdriveState"] else False

        mads_active = False
        if sm.valid["selfdriveStateSP"]:
          mads = sm["selfdriveStateSP"].mads
          mads_active = bool(mads.available and mads.enabled and mads.state != MADSState.paused)

        dm_alert_level = 0
        if sm.valid["driverMonitoringState"]:
          dm_alert_level = int(sm["driverMonitoringState"].alertLevel.raw)

        model_check_counter += 1
        if model_check_counter >= POLL_HZ * 5:
          model_check_counter = 0
          model_id, model_name = _read_active_model(sm, params)

        classifier.update(TripSample(
          dt=dt,
          v_ego=float(cs.vEgo),
          ss_enabled=ss_enabled,
          mads_active=mads_active,
          left_blinker=bool(cs.leftBlinker),
          right_blinker=bool(cs.rightBlinker),
          dm_alert_level=dm_alert_level,
          model_id=model_id,
          model_name=model_name,
        ))

      rk.keep_time()
  finally:
    try:
      trip = classifier.finalize()
      if trip is not None:
        db = GamificationDB()
        db.record_trip(trip)
        cloudlog.info(
          f"gamificationd: saved trip {trip.trip_id} ({trip.assisted_m:.0f}m/{trip.total_m:.0f}m, "
          f"{trip.engagement_pct}%, nags={trip.dm_nags}, model={trip.model_name})"
        )
    except Exception:
      cloudlog.exception("gamificationd: failed to finalize trip")


if __name__ == "__main__":
  main()
