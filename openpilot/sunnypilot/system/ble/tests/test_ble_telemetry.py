"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import json
from types import SimpleNamespace

from openpilot.cereal import custom, log
from openpilot.common.parameterized import parameterized
from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.selfdrive.ui.engagement import engagement_status
from openpilot.sunnypilot.system.ble import telemetry
from openpilot.sunnypilot.system.ble.telemetry import TelemetryHub
from openpilot.sunnypilot.system.ble.trip_tracker import MAX_SEGMENTS, TripTracker

OP = log.SelfdriveState.OpenpilotState
MADS = custom.ModularAssistiveDrivingSystem.ModularAssistiveDrivingSystemState


class TestTelemetry(OpenpilotTestCase):
  def test_engagement_status(self):
    cases = [
      (OP.enabled, True, True, True, MADS.enabled, False, "engaged"),
      (OP.disabled, False, True, True, MADS.enabled, False, "lat_only"),
      (OP.enabled, True, True, False, MADS.disabled, False, "long_only"),
      (OP.disabled, False, True, False, MADS.disabled, False, "disengaged"),
      (OP.preEnabled, False, True, True, MADS.enabled, False, "override"),
      (OP.disabled, False, True, True, MADS.paused, False, "override"),
      (OP.overriding, True, False, False, MADS.disabled, False, "override"),
      (OP.overriding, True, True, True, MADS.enabled, True, "override"),
      (OP.overriding, True, True, True, MADS.enabled, False, "engaged"),
    ]
    for state, enabled, available, mads_enabled, mads_state, override_long, expected in cases:
      ss = log.SelfdriveState.new_message(state=state, enabled=enabled).as_reader()
      ss_sp = custom.SelfdriveStateSP.new_message(mads={"state": mads_state, "available": available, "enabled": mads_enabled}).as_reader()
      events = [SimpleNamespace(overrideLongitudinal=override_long)]
      assert engagement_status(ss, ss_sp, events) == expected

  def test_trip_lifecycle(self):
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

  def test_dropped_segments_keep_their_status(self):
    tracker = TripTracker(boot_token="b1", wall=lambda: 1_700_000_000.0)
    for i in range(MAX_SEGMENTS * 2):
      tracker.update(i * 0.5, started=True, status="engaged" if i % 2 else "disengaged", v_ego=10.0, a_ego=0.0)
    snap = tracker.snapshot()
    assert snap is not None
    assert len(snap["segments"]) == MAX_SEGMENTS
    for status in ("engaged", "disengaged"):
      assert sum(m for s, m, _ in snap["segments"] if s == status) <= snap["dist"][status]

  def test_hub_rate_limiting_and_ended_trip_dedup(self):
    hub = TelemetryHub(wall=lambda: 1_700_000_000.0)
    assert hub.subscribe("/org/bluez/hci0/dev_A", {"trip": {"hz": 5.0}, "unknown": {"hz": 2.0}}) == {"trip": 1.0}

    hub.update_topic("trip", {"id": "t-1", "state": "active", "distance_m": 10.0}, force_push=True)
    msgs = hub.drain(now=10.0)
    assert [json.loads(m)["d"]["id"] for _, m in msgs] == ["t-1"]

    hub.update_topic("trip", {"id": "t-1", "state": "active", "distance_m": 15.0})
    assert hub.drain(now=10.5) == []
    assert len(hub.drain(now=11.0)) == 1

    hub.update_topic("trip", {"id": "t-1", "state": "ended", "distance_m": 20.0}, force_push=True)
    assert len(hub.drain(now=11.1)) == 1
    assert hub.drain(now=15.0) == []

  def test_a_missed_drive_end_starts_a_new_trip(self):
    tracker = TripTracker(boot_token="b1", wall=lambda: 1_700_000_000.0)
    for now, drive in ((0.0, 1), (0.4, 1), (9.0, 1)):
      tracker.update(now, started=True, status="engaged", v_ego=10.0, a_ego=0.0, drive=drive)
    snap = tracker.snapshot()
    assert snap is not None and snap["id"] == "b1-1" and snap["distance_m"] > 0
    tracker.update(9000.0, started=True, status="engaged", v_ego=10.0, a_ego=0.0, drive=2)
    snap = tracker.snapshot()
    assert snap is not None and snap["id"] == "b1-2" and snap["distance_m"] == 0

  @parameterized.expand([(False, False), (True, False), (True, True)], names=["invalid", "late_speed"])
  def test_reconnect_waits_for_device_state(self, invalid: bool, late_speed: bool, mocker):
    tracker = TripTracker(boot_token="b1")
    tracker.update(0.0, started=True, status="engaged", v_ego=10.0, a_ego=0.0, drive=1)
    hub = TelemetryHub()
    hub.subscribe("phone", {"trip": {}, "driving": {}})
    worker = telemetry.CerealTelemetryWorker(mocker.MagicMock(), hub, tracker)
    # A new SubMaster can receive deviceState before selfdriveState.
    state = telemetry.messaging.new_message("deviceState", valid=True)
    state.deviceState.started = True
    state.deviceState.startedMonoTime = 1
    car = telemetry.messaging.new_message("carState", valid=True)
    car.carState.vEgo = 10.0
    # A speed received during an invalid deviceState must not be sent on recovery.
    first = [telemetry.messaging.new_message("deviceState", valid=False).as_reader()] if invalid else []
    second = []
    if late_speed:
      second.append(car.as_reader())
    else:
      first.append(car.as_reader())
    polls = iter([(1.0, first), (1.1, second), (1.2, [state.as_reader()])])
    mocker.patch.object(telemetry.messaging.SubMaster, "update", lambda sm, _: sm.update_msgs(*next(polls)))
    mocker.patch.object(worker._stop, "is_set", side_effect=[False, False, False, True])
    sent: list[tuple[str, bytes]] = []
    mocker.patch.object(worker._stop, "wait", side_effect=lambda _: sent.extend(hub.drain(1.0)))
    worker._run()

    messages = [json.loads(payload) for _, payload in sent]
    trips = [msg["d"] for msg in messages if msg["t"] == "trip"]
    self.assertEqual([(trip["id"], trip["state"], trip["takeovers"]) for trip in trips], [("b1-1", "active", 0)])
    assert trips[0]["distance_m"] == 0
    self.assertEqual([msg["d"]["v_ego"] for msg in messages if msg["t"] == "driving"], [] if invalid else [10.0])

  @parameterized.expand([False, True], names=["late_events"])
  def test_first_override_sample_is_not_a_transition(self, late_events: bool, mocker):
    device = telemetry.messaging.new_message("deviceState", valid=True)
    device.deviceState.started = True
    ss = telemetry.messaging.new_message("selfdriveState", valid=True)
    ss.selfdriveState.enabled = True
    ss.selfdriveState.state = "overriding" if late_events else "enabled"

    def mads(paused: bool):
      msg = telemetry.messaging.new_message("selfdriveStateSP", valid=True)
      msg.selfdriveStateSP.mads.available = True
      msg.selfdriveStateSP.mads.enabled = True
      msg.selfdriveStateSP.mads.state = "paused" if paused else "enabled"
      return msg.as_reader()

    def events(override: bool):
      msg = telemetry.messaging.new_message("onroadEvents", 1, valid=True)
      msg.onroadEvents[0].overrideLongitudinal = override
      return msg.as_reader()

    first = [device.as_reader(), ss.as_reader()]
    if late_events:
      first.append(mads(False))
    sample = events if late_events else mads
    polls = iter([first, [sample(True)], [sample(False)], [sample(True)]])
    hub = TelemetryHub()
    worker = telemetry.CerealTelemetryWorker(mocker.MagicMock(), hub)
    mocker.patch.object(telemetry.messaging.SubMaster, "update", lambda sm, _: sm.update_msgs(sm.frame * 0.1, next(polls)))
    mocker.patch.object(worker._stop, "is_set", side_effect=[False] * 4 + [True])
    counts: list[int] = []

    def record(_: float) -> None:
      trip = hub._latest["trip"]
      assert trip is not None
      counts.append(trip["overrides"])

    mocker.patch.object(worker._stop, "wait", side_effect=record)
    worker._run()
    self.assertEqual(counts, [0, 0, 0, 1])

  def test_driving_data_ends_with_the_drive(self, mocker):
    sm = mocker.patch.object(telemetry.messaging, "SubMaster").return_value
    states = {name: mocker.MagicMock() for name in ("deviceState", "carState", "selfdriveState", "selfdriveStateSP", "onroadEvents")}
    states["carState"].vEgo, states["carState"].aEgo, states["carState"].vCruise = 20.0, 0.0, 100.0
    sm.__getitem__.side_effect = states.__getitem__
    sm.recv_frame = {"carState": 0}
    sm.valid = {"deviceState": True, "carState": True, "selfdriveState": False, "gpsLocationExternal": False, "gpsLocation": False}
    hub = TelemetryHub()
    worker = telemetry.CerealTelemetryWorker(mocker.MagicMock(), hub)
    seen = []
    mocker.patch.object(telemetry, "WORKER_PERIOD", 0)

    def step(_):
      seen.append(hub._latest["driving"])
      states["deviceState"].started = False
      if len(seen) == 2:
        worker._stop.set()
    sm.update.side_effect = None
    states["deviceState"].started = True
    states["deviceState"].startedMonoTime = 1
    mocker.patch.object(worker._stop, "wait", side_effect=step)
    worker._run()
    assert seen[0]["v_ego"] == 20.0 and seen[1] is None
    assert hub._latest == {"trip": None, "driving": None}
