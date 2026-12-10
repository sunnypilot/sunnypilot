"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import json

from openpilot.common.test import Mocker, OpenpilotTestCase
from openpilot.sunnypilot.system.ble import session as s
from openpilot.sunnypilot.system.ble.telemetry import AVAILABLE_TOPICS, TelemetryHub
from openpilot.sunnypilot.system.ble.trip_tracker import TripTracker, derive_engagement_status
from openpilot.sunnypilot.system.tests.test_ble_session import DEVICE, Harness, full_ceremony


class TestEngagementStatusDerivation(OpenpilotTestCase):
  def test_no_mads(self):
    assert derive_engagement_status("enabled", True, False, False, 0) == "engaged"
    assert derive_engagement_status("disabled", False, False, False, 0) == "disengaged"
    assert derive_engagement_status("overriding", True, False, False, 0) == "override"
    assert derive_engagement_status("preEnabled", False, False, False, 0) == "override"

  def test_mads_variants(self):
    assert derive_engagement_status("enabled", True, True, True, "enabled") == "engaged"
    assert derive_engagement_status("disabled", False, True, True, "enabled") == "lat_only"
    assert derive_engagement_status("enabled", True, True, False, "inactive") == "long_only"
    assert derive_engagement_status("disabled", False, True, False, "inactive") == "disengaged"
    assert derive_engagement_status("disabled", False, True, True, "paused") == "override"
    assert derive_engagement_status("enabled", True, True, True, "overriding") == "override"
    assert derive_engagement_status("overriding", True, True, True, "enabled", override_long=True) == "override"
    assert derive_engagement_status("overriding", True, True, True, "enabled", override_long=False) == "engaged"

  def test_capnp_enum_ordinals_and_strings(self):
    from openpilot.cereal import custom, log

    op_state = log.SelfdriveState.OpenpilotState
    mads_state = custom.ModularAssistiveDrivingSystem.ModularAssistiveDrivingSystemState

    cases = [
      (op_state.enabled, True, True, True, mads_state.enabled, False, "engaged"),
      (op_state.disabled, False, True, True, mads_state.enabled, False, "lat_only"),
      (op_state.enabled, True, True, False, mads_state.disabled, False, "long_only"),
      (op_state.disabled, False, True, False, mads_state.disabled, False, "disengaged"),
      (op_state.preEnabled, False, True, True, mads_state.enabled, False, "override"),
      (op_state.softDisabling, True, True, True, mads_state.enabled, False, "engaged"),
      (op_state.disabled, False, True, True, mads_state.paused, False, "override"),
      (op_state.enabled, True, True, True, mads_state.overriding, False, "override"),
      (op_state.overriding, True, False, False, mads_state.disabled, False, "override"),
      (op_state.overriding, True, True, True, mads_state.enabled, True, "override"),
      (op_state.overriding, True, True, True, mads_state.enabled, False, "engaged"),
    ]
    for ss_enum, ss_en, mads_avail, mads_en, mads_enum, ov_long, expected in cases:
      ss = log.SelfdriveState.new_message(state=ss_enum, enabled=ss_en).as_reader()
      ss_sp = custom.SelfdriveStateSP.new_message(
        mads={"state": mads_enum, "available": mads_avail, "enabled": mads_en},
      ).as_reader()
      assert derive_engagement_status(ss.state.raw, ss.enabled, ss_sp.mads.available, ss_sp.mads.enabled, ss_sp.mads.state.raw, ov_long) == expected
      assert derive_engagement_status(str(ss.state), ss.enabled, ss_sp.mads.available, ss_sp.mads.enabled, str(ss_sp.mads.state), ov_long) == expected


class TestTripTracker(OpenpilotTestCase):
  def test_onroad_offroad_lifecycle_and_buckets(self):
    wall = [1_700_000_000.0]
    metric = [True]
    tracker = TripTracker(boot_token="boot1", wall=lambda: wall[0], is_metric=lambda: metric[0])

    assert tracker.snapshot() is None
    assert not tracker.update(0.0, started=False, status="disengaged", v_ego=0.0, a_ego=0.0)
    assert tracker.snapshot() is None

    # Come onroad
    assert tracker.update(1.0, started=True, status="engaged", v_ego=10.0, a_ego=0.0)
    assert not tracker.update(1.5, started=True, status="engaged", v_ego=10.0, a_ego=0.0)
    # 0.5s * 10 m/s = 5.0m engaged
    assert tracker.update(2.0, started=True, status="lat_only", v_ego=20.0, a_ego=0.0)
    # 0.5s * 20 m/s = 10.0m lat_only
    assert not tracker.update(2.5, started=True, status="lat_only", v_ego=20.0, a_ego=0.0)
    # 0.5s * 20 m/s = 10.0m lat_only (total 20.0m, 1.0s)

    snap = tracker.snapshot()
    assert snap is not None
    assert snap["id"] == "boot1-1"
    assert snap["state"] == "active"
    assert snap["status"] == "lat_only"
    assert snap["metric"] is True
    assert snap["duration_s"] == 1.5
    assert snap["distance_m"] == 25.0
    assert snap["dist"]["engaged"] == 5.0
    assert snap["dist"]["lat_only"] == 20.0
    assert snap["time"]["engaged"] == 0.5
    assert snap["time"]["lat_only"] == 1.0
    assert len(snap["segments"]) == 2

    # Go offroad
    wall[0] = 1_700_000_010.0
    assert tracker.update(3.0, started=False, status="disengaged", v_ego=0.0, a_ego=0.0)
    ended = tracker.snapshot()
    assert ended is not None
    assert ended["state"] == "ended"
    assert ended["ended_at"] == 1_700_000_010_000

    # Second trip gets incremented seq
    wall[0] = 1_700_000_020.0
    assert tracker.update(4.0, started=True, status="long_only", v_ego=5.0, a_ego=0.0)
    snap2 = tracker.snapshot()
    assert snap2 is not None
    assert snap2["id"] == "boot1-2"
    assert snap2["state"] == "active"
    assert snap2["distance_m"] == 0.0

  def test_overrides_takeovers_and_hard_brakes(self):
    tracker = TripTracker(boot_token="b1", wall=lambda: 1_700_000_000.0)
    tracker.update(0.0, started=True, status="engaged", v_ego=20.0, a_ego=0.0)
    # engaged -> override increments overrides
    tracker.update(0.5, started=True, status="override", v_ego=20.0, a_ego=0.0)
    # override -> engaged
    tracker.update(1.0, started=True, status="engaged", v_ego=20.0, a_ego=0.0)
    # engaged -> disengaged increments takeovers
    tracker.update(1.5, started=True, status="disengaged", v_ego=20.0, a_ego=0.0)

    # Hard brake at high speed, then another within 3s cooldown (ignored), then after cooldown
    assert tracker.update(2.0, started=True, status="disengaged", v_ego=15.0, a_ego=-4.0)
    assert not tracker.update(3.0, started=True, status="disengaged", v_ego=10.0, a_ego=-4.5)
    assert tracker.update(5.1, started=True, status="disengaged", v_ego=8.0, a_ego=-3.6)

    snap = tracker.snapshot()
    assert snap is not None
    assert snap["overrides"] == 1
    assert snap["takeovers"] == 1
    assert snap["hard_brakes"] == 2

  def test_dt_capped_at_half_second(self):
    tracker = TripTracker(boot_token="b1", wall=lambda: 1_700_000_000.0)
    tracker.update(0.0, started=True, status="engaged", v_ego=10.0, a_ego=0.0)
    tracker.update(10.0, started=True, status="engaged", v_ego=10.0, a_ego=0.0)
    snap = tracker.snapshot()
    assert snap is not None
    assert snap["duration_s"] == 0.5
    assert snap["distance_m"] == 5.0

  def test_live_pose_updates_every_tick(self):
    tracker = TripTracker(boot_token="b1", wall=lambda: 1_700_000_000.0)
    tracker.update(0.0, started=True, status="engaged", v_ego=12.5, a_ego=0.0, lat=37.123456, lng=-122.654321, bearing_deg=92.4)
    # 0.25s and ~3m later: coords stays at 1 entry, but pose reflects latest fix and speed
    tracker.update(0.25, started=True, status="engaged", v_ego=13.25, a_ego=0.0, lat=37.123480, lng=-122.654300, bearing_deg=95.7)
    snap = tracker.snapshot()
    assert snap is not None
    assert len(snap["coords"]) == 1
    assert snap["pose"] == {
      "lat": 37.12348,
      "lng": -122.6543,
      "bearing": 95.7,
      "v_ego": 13.25,
    }


class TestTelemetryHubAndSession(OpenpilotTestCase):
  def test_hub_rate_limiting_and_ended_trip_dedup(self):
    wall = [1_700_000_000.0]
    hub = TelemetryHub(wall=lambda: wall[0])
    try:
      subscribed = hub.subscribe(DEVICE, {"trip": {"hz": 1.0}, "unknown": {"hz": 2.0}}, now=10.0)
      assert subscribed == {"trip": 1.0}

      hub.update_topic("trip", {"id": "t-1", "state": "active", "distance_m": 10.0}, force_push=True)
      msgs = hub.drain(now=10.0)
      assert len(msgs) == 1
      env = json.loads(msgs[0][1])
      assert env["t"] == "trip"
      assert env["d"]["id"] == "t-1"

      # Too soon (0.5s < 1.0s)
      hub.update_topic("trip", {"id": "t-1", "state": "active", "distance_m": 15.0}, force_push=False)
      assert hub.drain(now=10.5) == []

      # Due at 11.0s
      msgs = hub.drain(now=11.0)
      assert len(msgs) == 1

      # Ended trip is sent once, then suppressed until a new trip
      hub.update_topic("trip", {"id": "t-1", "state": "ended", "distance_m": 20.0}, force_push=True)
      assert len(hub.drain(now=11.1)) == 1
      assert hub.drain(now=15.0) == []
    finally:
      hub.close()

  def test_rpc_subscribe_status_capability_and_push_over_session(self, mocker: Mocker):
    hub = TelemetryHub(wall=lambda: 1_700_000_000.0)
    try:
      h = Harness(mocker, values={"IsOffroad": False, "IsEngaged": True})
      h.engine = s.Engine(h.params, h.window, wifi=lambda: h.wifi, wall=lambda: h.clock["wall"], telemetry=hub)
      phone = h.new_phone(device=DEVICE)
      h.open_window(0.0)
      full_ceremony(h, phone, 0.0)

      st = phone.rpc("status.get", 1.0)
      assert "telemetry" in st["result"]["capabilities"]

      sub = phone.rpc("telemetry.subscribe", 1.1, {"topics": {"trip": {"hz": 2.0}}})
      assert sub["result"]["subscribed"] == {"trip": 2.0}
      assert set(sub["result"]["available"]) == set(AVAILABLE_TOPICS)

      hub.update_topic("trip", {"id": "t-9", "state": "active", "status": "engaged"}, force_push=True)
      h.route(h.engine.drain_telemetry(now=1.2))

      telemetry_msg = phone.pop_record(s.TELEMETRY)
      payload = json.loads(telemetry_msg)
      assert payload["t"] == "trip"
      assert payload["d"]["id"] == "t-9"

      unsub = phone.rpc("telemetry.unsubscribe", 1.3, {"topics": ["trip"]})
      assert unsub["result"]["ok"] is True
    finally:
      hub.close()
