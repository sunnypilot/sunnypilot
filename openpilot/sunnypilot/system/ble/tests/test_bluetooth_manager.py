"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import signal
from collections import deque
from itertools import count
from typing import cast
from unittest.mock import MagicMock

from jeepney import DBusAddress, HeaderFields, MessageType, new_error, new_method_call, new_method_return

from openpilot.common.test import Mocker, OpenpilotTestCase
from openpilot.sunnypilot.system.ble import bluetooth_manager as bm
from openpilot.sunnypilot.system.ble import connect_phone as cp

ADAPTER = "/org/bluez/hci0"
DEVICE = ADAPTER + "/dev_4A_3B_2C_1D_0E_0F"
SETUP = ["GetManagedObjects", "UnregisterAdvertisement", "UnregisterApplication", "Pairable", "Alias", "Powered",
         "DiscoverableTimeout", "Discoverable", "RegisterApplication", "RegisterAdvertisement"]
TEARDOWN = ["UnregisterAdvertisement", "UnregisterApplication", "Discoverable", "Powered"]


def variant(value) -> tuple:
  return "b" if isinstance(value, bool) else "s" if isinstance(value, str) else "u", value


class FakeBus:
  """Stands in for the system bus: records what is sent and answers method calls the way BlueZ does."""

  def __init__(self, failing: tuple[str, ...] = (), adapter: bool = True):
    self.outgoing_serial = count(1)
    self.sent: list = []
    self.inbox: deque = deque()
    self.failing = failing  # method names, or property names for Set
    self.adapter = adapter
    self.owner = 5  # bluetoothd is ":1.<owner>" on the bus
    self.registered: set[str] = set()  # object paths registered with the running bluetoothd
    self.props = {"Powered": False, "Pairable": True, "Alias": "comma-0a1b2c3d", "Discoverable": False}
    self.devices: dict[str, dict[str, bool]] = {}
    self.closed = False
    self.params: FakeParams | None = None

  def restart_bluetoothd(self):
    # a killed bluetoothd comes back under a new name without its registrations; the kernel keeps the adapter powered
    self.owner += 1
    self.registered.clear()

  def objects(self) -> dict:
    if not self.adapter:
      return {}
    adapter = {
      bm.ADAPTER_IFACE: {name: variant(value) for name, value in self.props.items()},
      bm.GATT_MANAGER_IFACE: {},
      bm.ADVERTISING_MANAGER_IFACE: {"ActiveInstances": ("y", int(bm.ADVERTISEMENT_PATH in self.registered))},
    }
    return {ADAPTER: adapter} | {path: {bm.DEVICE_IFACE: {name: variant(value) for name, value in props.items()}}
                                 for path, props in self.devices.items()}

  def send(self, msg, serial=None):
    msg.header.serial = next(self.outgoing_serial) if serial is None else serial
    msg.serialise()  # raises when a body does not match its signature  # codespell:ignore serialise
    self.sent.append(msg)
    if msg.header.message_type != MessageType.method_call:
      return

    member = msg.header.fields[HeaderFields.member]
    if (msg.body[1] if member == "Set" else member) in self.failing:
      reply = new_error(msg, "org.bluez.Error.Failed")
    elif not self.adapter and msg.header.fields[HeaderFields.path].startswith(ADAPTER):
      reply = new_error(msg, "org.freedesktop.DBus.Error.UnknownObject")
    elif member == "RemoveDevice" and not self.props["Powered"]:
      reply = new_error(msg, "org.bluez.Error.NotReady")
    elif member == "GetManagedObjects":
      reply = new_method_return(msg, "a{oa{sa{sv}}}", (self.objects(),))
    else:
      if member == "Set":
        self.props[msg.body[1]] = msg.body[2][1]
      elif member.startswith("Register"):
        self.registered.add(msg.body[0])
      elif member.startswith("Unregister"):
        self.registered.discard(msg.body[0])
      elif member == "RemoveDevice":
        del self.devices[msg.body[0]]
      reply = new_method_return(msg)
    reply.header.fields[HeaderFields.sender] = f":1.{self.owner}"
    self.inbox.append(reply)

  def receive(self, timeout: float = 0.0):
    if not self.inbox:
      raise TimeoutError
    return self.inbox.popleft()

  def close(self):
    self.closed = True

  def calls(self) -> list[str]:
    return [m.body[1] if (member := m.header.fields[HeaderFields.member]) == "Set" else member
            for m in self.sent if m.header.message_type == MessageType.method_call]


class FakeParams:
  def __init__(self, values: dict | None = None, bus: FakeBus | None = None):
    self.bus = bus
    self.data = values or {}
    self.puts: list[str] = []
    self.blocking: list[str] = []

  def get(self, key):
    return self.data.get(key)

  def get_bool(self, key):
    return bool(self.data.get(key))

  def put(self, key, value, block=False):
    self.data[key] = value
    if block:
      self.blocking.append(key)
    self.puts.append(key)
    if self.bus is not None and key == "BluetoothEnabled" and not value:
      self.bus.adapter = False  # AGNOS stops the UART attach, and BlueZ drops the adapter

  put_bool = put

  def remove(self, key):
    self.data.pop(key, None)


def make(mocker: Mocker, **bus_kwargs) -> tuple[bm.BluetoothManager, FakeBus]:
  bus = FakeBus(**bus_kwargs)
  bus.params = FakeParams(bus=bus)
  mocker.patch.object(bm, "Params", return_value=bus.params)
  mocker.patch.object(bm, "CALL_TIMEOUT", 0.01)
  manager = bm.BluetoothManager(mocker.MagicMock(), mocker.MagicMock(), mocker.MagicMock())
  manager._conn = bus
  return manager, bus


def make_ready(mocker: Mocker) -> tuple[bm.BluetoothManager, FakeBus]:
  manager, bus = make(mocker)
  manager.set_enabled(True)
  manager._reconcile()
  assert manager.ready
  bus.sent.clear()
  return manager, bus


def incoming(path: str, iface: str, member: str, signature: str | None = None, body: tuple = ()):
  msg = new_method_call(DBusAddress(path, ":1.42", iface), member, signature, body)
  msg.header.serial = 1000
  msg.header.fields[HeaderFields.sender] = ":1.5"
  return msg


def from_bluez(manager: bm.BluetoothManager, bus: FakeBus, *call):
  """Deliver a method call from BlueZ and return the reply."""
  bus.sent.clear()
  manager._dispatch(incoming(*call))
  return bus.sent[-1]


def write(manager: bm.BluetoothManager, bus: FakeBus, value: bytes, **options):
  options = {"device": ("o", DEVICE), "mtu": ("q", 247), "link": ("s", "LE")} | options
  return from_bluez(manager, bus, bm.RX_PATH, bm.GATT_CHARACTERISTIC_IFACE, "WriteValue", "aya{sv}", (value, options))


def disconnects(bus: FakeBus) -> list[str]:
  return [m.header.fields[HeaderFields.path] for m in bus.sent if m.header.fields.get(HeaderFields.member) == "Disconnect"]


class TestGatt(OpenpilotTestCase):
  def test_never_asks_for_pairing_or_advertises_a_name(self, mocker):
    manager, bus = make(mocker)
    tree = from_bluez(manager, bus, bm.APP_PATH, bm.OBJECT_MANAGER_IFACE, "GetManagedObjects").body[0]
    assert set(tree) == {bm.SERVICE_PATH, bm.RX_PATH, bm.TX_PATH}
    flags = [f for path in (bm.RX_PATH, bm.TX_PATH) for f in tree[path][bm.GATT_CHARACTERISTIC_IFACE]["Flags"][1]]
    assert sorted(flags) == ["notify", "write", "write-without-response"]

    reply = from_bluez(manager, bus, bm.ADVERTISEMENT_PATH, bm.PROPERTIES_IFACE, "GetAll", "s", (bm.ADVERTISEMENT_IFACE,))
    assert reply.body[0] == {"Type": ("s", "peripheral"), "ServiceUUIDs": ("as", [bm.SERVICE_UUID])}

  def test_write(self, mocker):
    manager, bus = make(mocker)
    on_write = manager._on_write = MagicMock()
    reply = write(manager, bus, b"\x01\x02")
    on_write.assert_called_once_with(DEVICE, b"\x01\x02", 247)
    assert reply.header.message_type == MessageType.method_return and disconnects(bus) == []

    write(manager, bus, b"\x01", offset=("q", 20))
    write(manager, bus, bytes(245))
    on_write.assert_called_once()
    assert disconnects(bus) == [DEVICE]


class TestReconcile(OpenpilotTestCase):
  def test_setup(self, mocker):
    manager, bus = make(mocker)
    manager.set_enabled(True)
    manager._reconcile()
    assert manager.ready
    assert bus.calls() == SETUP
    assert bus.props == {"Powered": True, "Pairable": False, "Alias": "comma", "DiscoverableTimeout": 0, "Discoverable": True}

  def test_never_advertises_while_bondable(self, mocker):
    manager, bus = make(mocker, failing=("Pairable",))
    manager.set_enabled(True)
    manager._reconcile()
    assert not manager.ready
    assert "Powered" not in bus.calls() and "RegisterAdvertisement" not in bus.calls()

  def test_recovers_after_bluetoothd_restart(self, mocker):
    manager, bus = make_ready(mocker)
    bus.restart_bluetoothd()
    manager._reconcile()
    assert manager.ready and bus.registered == {bm.APP_PATH, bm.ADVERTISEMENT_PATH}

  def test_recovers_after_bluetoothd_restart_with_a_phone_connected(self, mocker):
    manager, bus = make_ready(mocker)
    bus.devices[DEVICE] = {"Connected": True}
    bus.restart_bluetoothd()
    manager._reconcile()
    assert manager.ready and bus.registered == {bm.APP_PATH, bm.ADVERTISEMENT_PATH}

  def test_known_devices_are_removed_before_advertising(self, mocker):
    for paired in (True, False):
      manager, bus = make_ready(mocker)
      bus.props["Pairable"] = True
      bus.devices[DEVICE] = {"Connected": False, "Paired": paired}
      manager._reconcile()
      calls = bus.calls()
      assert manager.ready and bus.devices == {}
      assert calls.index("Powered") < calls.index("RemoveDevice") < calls.index("RegisterApplication")

  def test_device_is_removed_once_it_disconnects(self, mocker):
    manager, bus = make_ready(mocker)
    bus.devices[DEVICE] = {"Connected": True, "Paired": False}
    manager._reconcile()
    assert "RemoveDevice" not in bus.calls()
    bus.devices[DEVICE]["Connected"] = False
    manager._reconcile()
    assert manager.ready and bus.devices == {}
    assert bus.calls() == ["GetManagedObjects", "GetManagedObjects", "RemoveDevice"]

  def test_disable_powers_off_before_the_param_clears(self, mocker):
    manager, bus = make_ready(mocker)
    manager.set_enabled(False)
    assert bus.params is not None and bus.params.data["BluetoothEnabled"] is True
    manager._reconcile()
    assert bus.calls() == TEARDOWN
    assert not bus.props["Powered"] and bus.params.data["BluetoothEnabled"] is False

  def test_disable_keeps_the_firmware_loaded_while_allowed(self, mocker):
    manager, bus = make_ready(mocker)
    assert bus.params is not None
    bus.params.data["BluetoothAllowed"] = True
    manager.set_enabled(False)
    manager._reconcile()
    assert bus.calls() == TEARDOWN
    assert not bus.props["Powered"] and bus.params.data["BluetoothEnabled"] is True

  def test_stop_powers_off_and_closes(self, mocker):
    manager, bus = make(mocker)
    manager._conn = None
    mocker.patch.object(bm, "open_dbus_connection", return_value=bus)
    mocker.patch.object(bm, "RECONCILE_PERIOD", 0)
    manager.set_enabled(True)
    tick = manager._on_tick = MagicMock()
    tick.side_effect = lambda: tick.call_count > 1 and manager.stop()
    manager.run()
    assert bus.calls()[:len(SETUP)] == SETUP and bus.calls()[-len(TEARDOWN):] == TEARDOWN
    assert not bus.props["Powered"] and bus.closed and not manager.ready


def make_daemon(mocker: Mocker, **values):
  mocker.patch.object(cp, "qr_text", return_value="SLC1:qr")
  mocker.patch.object(bm, "grant_count", return_value=0)
  params = FakeParams({"BluetoothAllowed": True} | values)
  bt = mocker.patch.object(bm, "BluetoothManager").return_value
  bt.ready = False
  return bm.Daemon(params, cp.ConnectPhoneWindow()), params, bt


def request(params: FakeParams, action: str, seq: int):
  params.data[cp.REQUEST_KEY] = {"seq": seq, "action": action}


class TestDaemon(OpenpilotTestCase):
  def test_open_then_ready(self, mocker):
    daemon, params, bt = make_daemon(mocker)
    request(params, "open", 7)
    daemon.step(100.0)
    window = params.data[cp.WINDOW_KEY]
    assert (window["seq"], window["state"], window["qr"]) == (7, "starting", "SLC1:qr")
    bt.set_enabled.assert_called_with(True)
    bt.ready = True
    daemon.step(101.0)
    assert params.data[cp.WINDOW_KEY]["state"] == "open"

  def test_window_is_written_before_the_request_is_dropped(self, mocker):
    daemon, params, _ = make_daemon(mocker)
    request(params, "open", 7)
    seen = []
    remove = params.remove
    mocker.patch.object(params, "remove", side_effect=lambda key: (seen.append(params.data.get(cp.WINDOW_KEY, {}).get("seq")), remove(key)))
    daemon.step(100.0)
    assert seen == [7]

  def test_shutdown_keeps_the_adapter_while_allowed(self, mocker):
    daemon, params, _ = make_daemon(mocker, BluetoothEnabled=True)
    daemon.step(100.0)
    daemon.shutdown()
    assert params.data["BluetoothEnabled"] is True

  def test_shutdown_closes_the_window_and_releases_the_adapter(self, mocker):
    daemon, params, _ = make_daemon(mocker, BluetoothEnabled=True)
    request(params, "open", 7)
    daemon.step(100.0)
    params.data["BluetoothAllowed"] = False
    daemon.shutdown()
    assert params.data[cp.WINDOW_KEY] == {"seq": 7, "state": "closed", "reason": "bluetooth_off"}
    assert params.data["BluetoothEnabled"] is False and {cp.WINDOW_KEY, "BluetoothEnabled"} <= set(params.blocking)

  def test_turning_bluetooth_off_closes_the_window(self, mocker):
    daemon, params, bt = make_daemon(mocker)
    request(params, "open", 7)
    daemon.step(100.0)
    params.data["BluetoothAllowed"] = False
    daemon.step(101.0)
    assert params.data[cp.WINDOW_KEY]["reason"] == "bluetooth_off"
    bt.set_enabled.assert_called_with(False)

  def test_turning_bluetooth_off_ends_sessions(self, mocker):
    daemon, params, bt = make_daemon(mocker)
    daemon.on_write(DEVICE, b"\x01\x00\x01\x01", 247)
    assert daemon._engine.has_links()
    params.data["BluetoothAllowed"] = False
    daemon.step(100.0)
    bt.disconnect.assert_called_once_with(DEVICE)
    daemon.on_write(DEVICE, b"\x01\x00\x01\x01", 247)
    assert not daemon._engine.has_links()

  def test_remove_then_bluetooth_off(self, mocker):
    daemon, params, _ = make_daemon(mocker, SunnylinkLocalBleGrants=[{"spki": "a"}, {"spki": "b"}])
    params.data[cp.REQUEST_KEY] = {"seq": 1, "action": "remove", "phone": "a"}
    params.data["BluetoothAllowed"] = False
    daemon.step(100.0)
    assert params.data["SunnylinkLocalBleGrants"] == [{"spki": "b"}]

  def test_a_request_written_during_a_step_is_kept(self, mocker):
    daemon, params, _ = make_daemon(mocker)
    request(params, "cancel", 1)
    mocker.patch.object(daemon._engine, "tick", side_effect=lambda now: request(params, "open", 2) or [])
    daemon.step(100.0)
    assert params.data[cp.REQUEST_KEY]["seq"] == 2

  def test_a_grant_keeps_bluetooth_on_without_a_window(self, mocker):
    daemon, _, bt = make_daemon(mocker)
    mocker.patch.object(bm, "grant_count", return_value=1)
    daemon.step(100.0)
    bt.set_enabled.assert_called_with(True)

  def test_idle_rule_counts_phones_still_pairing(self, mocker):
    daemon, _, _ = make_daemon(mocker)
    assert cast(MagicMock, bm.BluetoothManager).call_args.kwargs["has_active_session"] == daemon._engine.has_links

  def test_telemetry_runs_only_with_subscribers(self, mocker):
    daemon, _, _ = make_daemon(mocker)
    start = mocker.patch.object(daemon._telemetry_worker, "start")
    stop = mocker.patch.object(daemon._telemetry_worker, "stop")
    daemon.step(100.0)
    start.assert_not_called()
    daemon._telemetry.subscribe(DEVICE, {"trip": {}})
    daemon.step(101.0)
    start.assert_called_once_with()
    daemon._telemetry.remove_device(DEVICE)
    daemon.step(102.0)
    assert stop.call_count == 2

  def test_main_replaces_a_failed_manager(self, mocker):
    handlers = mocker.patch.object(bm.signal, "signal")
    mocker.patch.object(bm, "Params", return_value=FakeParams({"BluetoothAllowed": False, "BluetoothEnabled": True}))
    mocker.patch.object(bm, "RESTART_BACKOFF", 0.03)
    mocker.patch.object(bm, "RECONCILE_PERIOD", 0.01)
    mocker.patch.object(bm, "grant_count", return_value=0)
    manager = mocker.patch.object(bm, "BluetoothManager")
    runs = [ConnectionResetError(), ValueError(), "signal"]

    def run(*_):
      outcome = runs.pop(0)
      if isinstance(outcome, BaseException):
        raise outcome
      handlers.call_args.args[1](signal.SIGTERM, None)
    manager.return_value.run.side_effect = run
    bm.main()

    assert manager.call_count == 3
    manager.return_value.stop.assert_called_once_with()
    params = cast(MagicMock, bm.Params).return_value
    assert params.data["BluetoothEnabled"] is False and "BluetoothEnabled" in params.blocking


class TestGate(OpenpilotTestCase):
  def test_runs_only_when_allowed_and_needed(self):
    from opendbc.car.structs import car
    from openpilot.common.params import Params
    from openpilot.system.manager.process_config import bluetooth_ready
    cases = [
      ({"BluetoothAllowed": False, "SunnylinkLocalBleGrants": [{"spki": "x"}]}, False),
      ({"BluetoothAllowed": False, "BluetoothEnabled": True}, True),
      ({"BluetoothAllowed": True}, False),
      ({"BluetoothAllowed": True, "BluetoothEnabled": True}, False),
      ({"BluetoothAllowed": True, cp.WINDOW_KEY: {"state": "closed"}}, False),
      ({"BluetoothAllowed": True, cp.REQUEST_KEY: {"seq": 1, "action": "open"}}, True),
      ({"BluetoothAllowed": True, cp.WINDOW_KEY: {"state": "starting"}}, True),
      ({"BluetoothAllowed": True, "SunnylinkLocalBleGrants": [{"spki": "x"}]}, True),
    ]
    for values, expected in cases:
      assert bluetooth_ready(False, cast(Params, FakeParams(values)), cast(car.CarParams, None)) == expected, values

  def test_stays_up_while_the_daemon_moves_on(self):
    from opendbc.car.structs import car
    from openpilot.common.params import Params
    from openpilot.system.manager.process_config import bluetooth_ready
    before = {cp.REQUEST_KEY: {"seq": 1, "action": "open"}}
    window = {cp.WINDOW_KEY: {"state": "open"}}
    granted = {cp.WINDOW_KEY: {"state": "closed"}, "SunnylinkLocalBleGrants": [{"spki": "x"}]}

    for old, new in ((before, window), (window, granted)):
      for reads in range(4):
        params = FakeParams({"BluetoothAllowed": True} | old)
        get, left = params.get, [reads]

        def racing_get(key, params=params, get=get, left=left, new=new):
          if left[0] == 0:
            params.data = {"BluetoothAllowed": True} | new
          left[0] -= 1
          return get(key)
        params.get = racing_get  # type: ignore[method-assign]
        assert bluetooth_ready(False, cast(Params, params), cast(car.CarParams, None)), (new, reads)
