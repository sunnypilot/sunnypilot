"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import datetime
import json
import selectors
import socket

from cryptography.hazmat.primitives import serialization
from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.hazmat.primitives.asymmetric.x25519 import X25519PrivateKey

from openpilot.common.params import ParamKeyType
from openpilot.common.test import Mocker, OpenpilotTestCase
from openpilot.sunnypilot.system.ble import connect_phone as cp
from openpilot.sunnypilot.system.ble import cpace, grants, link, noise, session as s

DEVICE = "/org/bluez/hci0/dev_A"
WALL = 1_700_000_000


class MemParams:
  def __init__(self, values: dict | None = None, known: set[str] | None = None):
    self.data = dict(values or {})
    self.known = known if known is not None else set(self.data)
    self.types: dict[str, ParamKeyType] = {}
    self.defaults: dict = {}

  def get(self, key, block=False, return_default=False):
    return self.data.get(key, self.defaults.get(key) if return_default else None)

  def get_type(self, key):
    return self.types.get(key, ParamKeyType.BYTES)

  def get_bool(self, key):
    return bool(self.data.get(key))

  def put(self, key, value, block=False):
    self.data[key] = value

  def put_bool(self, key, value, block=False):
    self.data[key] = value

  def remove(self, key):
    self.data.pop(key, None)

  def python2cpp(self, proposed_type, expected_type, value, key):
    if expected_type == ParamKeyType.BOOL and proposed_type is not bool:
      raise TypeError(key)

  def all_keys(self):
    return [k.encode() for k in self.known]


def spki_of(key) -> bytes:
  return key.public_key().public_bytes(serialization.Encoding.DER, serialization.PublicFormat.SubjectPublicKeyInfo)


class Phone:
  """An initiator built from the protocol core: CPace party A, Noise KK initiator, one link id."""

  def __init__(self, h: "Harness", device: str, lid: int, name: str = "test phone"):
    self.h, self.device, self.lid, self.name = h, device, lid, name
    self.mtu = 23
    self.connected = True
    self.inbox: list[bytes] = []
    self.reasm = link.Reassembler(lid)
    self.broken = False
    self.static = X25519PrivateKey.generate()
    self.key = ec.generate_private_key(ec.SECP256R1())
    self.records: link.Records | None = None
    self.th = b""
    self.cp = None
    self.ya = self.yb = self.isk = b""
    self.sid = b""

  def receive(self, frame: bytes):
    if int.from_bytes(frame[1:3], "big") != self.lid:
      return
    try:
      msg = self.reasm.feed(frame)
    except link.LinkError:
      self.broken = True
      return
    if msg is not None:
      self.inbox.append(msg)

  def pop(self, typ: int) -> bytes:
    msg = self.inbox.pop(0)
    assert msg[0] == typ, (msg[0], typ)
    return msg[1:]

  def pop_record(self, typ: int) -> bytes:
    assert self.records is not None
    inner = self.records.open(self.inbox.pop(0))
    assert inner[0] == typ, (inner[0], typ)
    return inner[1:]

  def pop_error(self) -> int:
    return self.pop(s.ERROR)[0]

  def start(self, now: float):
    return self.h.send(self, bytes([s.CONNECT_START, s.PROTO]), now)

  def pake(self, prs: bytes, now: float):
    self.wbody = self.pop(s.CONNECT_WINDOW)
    self.sid = self.wbody[2:26]
    self.cp = cpace.Cpace(True, prs, self.sid, bytes([s.PROTO]), self.wbody)
    self.ya = self.cp.public
    self.h.send(self, bytes([s.PAKE_A]) + self.ya, now)
    if self.broken or not self.inbox:
      return
    self.yb = self.pop(s.PAKE_B)
    self.isk = self.cp.isk(self.yb)
    self.ta = self.cp.tag(self.isk)
    self.h.send(self, bytes([s.CONFIRM_A]) + self.ta, now)

  def confirm(self):
    tb = self.pop(s.CONFIRM_B)
    assert self.cp is not None and self.cp.check(self.isk, self.yb, tb)
    self.th = link.transcript(bytes([s.PROTO]), self.wbody, self.ya, self.yb, self.ta, tb)
    p2c, c2p, self.check = link.session_keys(self.isk, self.sid)
    self.records = link.Records(p2c, c2p, self.lid)
    self.reasm.cap = link.SESSION_CAP

  def ceremony(self, prs: bytes, now: float):
    self.start(now)
    self.pake(prs, now)
    if self.inbox and self.inbox[0][0] == s.CONFIRM_B:
      self.confirm()

  def phone_keys(self, now: float):
    dev = self.pop_record(s.DEVICE_KEYS)
    doc = json.loads(dev)
    spki, static, sig = (grants.unb64(doc[k]) for k in ("spki", "static", "sig"))
    assert spki == self.h.identity_spki
    assert link.verify(doc["alg"], spki, link.signed_bytes("D", self.th, spki, static), sig)
    own_spki = spki_of(self.key)
    own_static = self.static.public_key().public_bytes_raw()
    alg, own_sig = link.sign(self.key, link.signed_bytes("P", self.th, own_spki, own_static))
    doc = {"v": 1, "spki": grants.b64(own_spki), "alg": alg, "static": grants.b64(own_static),
           "id": {"name": self.name}, "sig": grants.b64(own_sig)}
    self.h.send_record(self, s.PHONE_KEYS, json.dumps(doc).encode(), now)

  def resume_start(self, comma_static: bytes, now: float):
    hs = noise.KKHandshake(True, self.static, comma_static)
    self.resume_msg = bytes([s.RESUME_1]) + hs.write(bytes([s.PROTO]))
    self.h.send(self, self.resume_msg, now)
    if self.broken or not self.inbox or self.inbox[0][0] == s.ERROR:
      return
    body = self.pop(s.RESUME_2)
    assert hs.read(body) == bytes([1])
    send, recv = hs.split()
    self.records = link.Records(send, recv, self.lid)
    self.reasm.cap = link.SESSION_CAP

  def rpc(self, method: str, now: float, params=None, rid: int = 1) -> dict:
    body = json.dumps({"jsonrpc": "2.0", "id": rid, "method": method, "params": params or {}}).encode()
    self.h.send_record(self, s.RPC, body, now)
    return json.loads(self.pop_record(s.RPC))


class Harness:
  def __init__(self, mocker: Mocker, values=None, known=None):
    self.identity = ec.generate_private_key(ec.SECP256R1())
    self.identity_spki = spki_of(self.identity)
    pem = self.identity.private_bytes(serialization.Encoding.PEM, serialization.PrivateFormat.TraditionalOpenSSL,
                                      serialization.NoEncryption()).decode()
    mocker.patch.object(cp.BaseApi, "get_key_pair", return_value=("ES256", pem, "unused"))
    self.clock = {"wall": WALL}
    self.params = MemParams({"DongleId": "dongle", "HardwareSerial": "serial"} | (values or {}), known=known)
    self.window = cp.ConnectPhoneWindow()
    self.engine = s.Engine(self.params, self.window, wifi=lambda: self.wifi, wall=lambda: self.clock["wall"])
    self.wifi = FakeWifi()
    self.phones: dict[str, Phone] = {}

  def new_phone(self, lid: int = 0x1234, device: str = DEVICE, name: str = "test phone") -> Phone:
    phone = self.phones[device] = Phone(self, device, lid, name)
    return phone

  def open_window(self, now: float = 0.0):
    assert self.window.open(now, 1) == "ok"

  def send(self, phone: Phone, message: bytes, now: float):
    for frame in link.frames(message, phone.lid, phone.mtu - 3):
      if not phone.connected:
        return
      self.route(self.engine.on_write(phone.device, frame, phone.mtu, now))

  def send_record(self, phone: Phone, typ: int, body: bytes, now: float):
    assert phone.records is not None
    self.send(phone, phone.records.seal(bytes([typ]) + body), now)

  def route(self, actions):
    for kind, data in actions:
      if kind == "notify":
        for phone in self.phones.values():
          if phone.connected:
            phone.receive(data)
      else:
        self.engine.on_disconnect(data)
        self.phones[data].connected = False

  def tick(self, now: float):
    self.route(self.engine.tick(now))

  def allow(self, now: float, allow: bool = True):
    self.route(self.engine.answer(allow, now))

  def code(self) -> bytes:
    secret = self.window.secret()
    assert secret is not None
    return secret[0]

  def grant_list(self) -> list[dict]:
    return grants.load(self.params)


class FakeWifi:
  def __init__(self):
    self.active = False  # what the radio reports
    self.requested: bool | None = None  # last set_tethering_active call
    self.connected_ssid = "home"
    self.tethering_ssid = "weedle-test"
    self.tethering_password = "pw-test"

  def is_tethering_active(self):
    return self.active

  def set_tethering_active(self, active: bool):
    self.requested = active


def full_ceremony(h: Harness, phone: Phone, now: float = 0.0) -> int:
  prs = h.code()
  phone.ceremony(prs, now)
  h.allow(now)
  phone.pop_record(s.DECISION)
  phone.phone_keys(now)
  return phone.pop_record(s.GRANT_RESULT)[0]


class TestCeremony(OpenpilotTestCase):
  def test_full_ceremony(self, mocker):
    h = Harness(mocker)
    h.open_window()
    phone = h.new_phone()
    phone.ceremony(h.code(), 0.0)
    assert h.engine.has_links() and h.engine.connected() == 0
    assert h.engine.prompt() == {"step": "allow", "check": phone.check[:3] + " " + phone.check[3:], "until": 30.0}
    h.allow(0.0)
    assert phone.pop_record(s.DECISION) == bytes([s.ALLOW])
    phone.phone_keys(0.0)
    assert phone.pop_record(s.GRANT_RESULT) == bytes([s.GRANT_ADDED])
    assert [(g["name"], g["added"]) for g in h.grant_list()] == [("test phone", WALL)]
    assert not h.window.active and h.engine.connected() == 1

  def test_deny_or_no_answer_adds_no_grant(self, mocker):
    for answer in (s.DENY, s.NO_ANSWER):
      h = Harness(mocker)
      h.open_window()
      phone = h.new_phone()
      phone.ceremony(h.code(), 0.0)
      if answer == s.DENY:
        h.allow(1.0, allow=False)
      else:
        h.tick(30.0)
      assert phone.pop_record(s.DECISION) == bytes([answer])
      assert not phone.connected and not h.window.active and h.grant_list() == []

  def test_wrong_code_five_times_closes_the_window(self, mocker):
    h = Harness(mocker)
    h.open_window()
    for attempt in range(5):
      phone = h.new_phone(lid=0x100 + attempt, device=f"/dev/{attempt}")
      phone.ceremony(b"00000001" if attempt % 2 else b"00000002", 0.0)
      assert phone.pop_error() == (s.ERR_WINDOW_CLOSED if attempt == 4 else s.ERR_WRONG_CODE)
      assert not phone.connected
    assert h.window.state()["reason"] == "wrong_codes"

  def test_connect_without_a_window_is_refused(self, mocker):
    h = Harness(mocker)
    phone = h.new_phone()
    phone.start(0.0)
    assert phone.pop_error() == s.ERR_NO_WINDOW and not phone.connected

  def test_unauthenticated_link_times_out(self, mocker):
    h = Harness(mocker)
    h.open_window()
    phone = h.new_phone()
    phone.start(0.0)
    phone.pop(s.CONNECT_WINDOW)
    h.tick(10.0)
    assert phone.pop_error() == s.ERR_TIMEOUT and not phone.connected

  def test_bad_phone_signature_adds_no_grant(self, mocker):
    h = Harness(mocker)
    h.open_window()
    phone = h.new_phone()
    phone.ceremony(h.code(), 0.0)
    h.allow(0.0)
    phone.pop_record(s.DECISION)
    phone.pop_record(s.DEVICE_KEYS)
    bad = {"v": 1, "spki": grants.b64(spki_of(phone.key)), "alg": "ES256", "static": grants.b64(b"\x01" * 32),
           "id": {"name": "x"}, "sig": grants.b64(b"\x00" * 70)}
    h.send_record(phone, s.PHONE_KEYS, json.dumps(bad).encode(), 0.0)
    assert not phone.connected and h.grant_list() == []

  def test_phone_keys_that_are_not_an_object_drop_the_link(self, mocker):
    h = Harness(mocker)
    h.open_window()
    phone = h.new_phone()
    phone.ceremony(h.code(), 0.0)
    h.allow(0.0)
    phone.pop_record(s.DECISION)
    phone.pop_record(s.DEVICE_KEYS)
    h.send_record(phone, s.PHONE_KEYS, b"[]", 0.0)
    assert not phone.connected and h.grant_list() == []

  def test_limit_of_eight_phones(self, mocker):
    values = {"SunnylinkLocalBleGrants": [{"spki": f"x{i}", "static": grants.b64(b"\x02" * 32), "name": "p", "added": 1,
                                           "last_seen": 1} for i in range(grants.MAX_PHONES)]}
    h = Harness(mocker, values)
    h.open_window()
    assert full_ceremony(h, h.new_phone()) == s.GRANT_REFUSED
    assert len(h.grant_list()) == grants.MAX_PHONES

  def test_oversized_message_before_session_is_dropped(self, mocker):
    h = Harness(mocker)
    h.open_window()
    phone = h.new_phone()
    phone.start(0.0)
    phone.pop(s.CONNECT_WINDOW)
    phone.mtu = 247
    h.send(phone, bytes([s.PAKE_A]) + b"\x00" * 1100, 0.0)
    assert not phone.connected


class TestReconnect(OpenpilotTestCase):
  def resume(self, mocker) -> tuple[Harness, Phone]:
    h = Harness(mocker)
    h.open_window()
    phone = h.new_phone()
    assert full_ceremony(h, phone) == s.GRANT_ADDED
    h.engine.on_disconnect(phone.device)
    again = h.new_phone(lid=0x4321, device="/again")
    again.static = phone.static
    return h, again

  def comma_static(self, h: Harness) -> bytes:
    return grants.static_private(h.params).public_key().public_bytes_raw()

  def test_resume_with_a_known_phone(self, mocker):
    h, phone = self.resume(mocker)
    h.clock["wall"] = WALL + 500
    phone.resume_start(self.comma_static(h), 10.0)
    assert h.grant_list()[0]["last_seen"] == WALL
    assert len(phone.rpc("phones.list", 10.0)["result"]) == 1
    assert phone.connected and h.grant_list()[0]["last_seen"] == WALL + 500

  def test_replayed_resume_does_not_take_the_session(self, mocker):
    h, phone = self.resume(mocker)
    phone.resume_start(self.comma_static(h), 10.0)
    phone.rpc("phones.list", 10.0)
    replay = h.new_phone(lid=0x5555, device="/replay")
    h.send(replay, phone.resume_msg, 11.0)
    assert phone.connected and h.engine.connected() == 1
    h.tick(11.0 + s.IDLE_SECONDS)
    assert not replay.connected and phone.connected

  def test_removed_phone_is_refused(self, mocker):
    h, phone = self.resume(mocker)
    h.route(h.engine.remove(h.grant_list()[0]["spki"]))
    phone.resume_start(self.comma_static(h), 10.0)
    assert phone.pop_error() == s.ERR_UNKNOWN_PHONE and h.grant_list() == []

  def test_remove_drops_a_live_link(self, mocker):
    h, phone = self.resume(mocker)
    phone.resume_start(self.comma_static(h), 10.0)
    h.route(h.engine.remove(h.grant_list()[0]["spki"]))
    assert not phone.connected


class TestRpcOverSession(OpenpilotTestCase):
  def session(self, mocker) -> tuple[Harness, Phone]:
    known = {"DongleId", "CarParamsSP", "SunnylinkTempFault", "BluetoothAllowed", "BluetoothEnabled", "SunnylinkLocalBleGrants"}
    h = Harness(mocker, {"SunnylinkEnabled": True}, known)
    h.open_window()
    phone = h.new_phone()
    assert full_ceremony(h, phone) == s.GRANT_ADDED
    return h, phone

  def test_status_get(self, mocker):
    _, phone = self.session(mocker)
    mocker.patch("openpilot.sunnypilot.system.ble.rpc.get_version", return_value="0.9.0")
    mocker.patch("openpilot.sunnypilot.system.ble.rpc.HARDWARE.get_os_version", return_value="19.9")
    mocker.patch("openpilot.common.hardware.comma.hardware.wpa_supplicant_cmd",
                 return_value={"mode": "station", "wpa_state": "COMPLETED", "ssid": "home"})
    result = phone.rpc("status.get", 0.0, rid=5)
    assert result["id"] == 5
    assert result["result"]["network"] == {"wifi_ssid": "home", "hotspot": False}
    assert result["result"]["dongle_id"] == "dongle"
    assert phone.rpc("nope", 0.0)["error"]["code"] == -32601

  def test_params(self, mocker):
    h, phone = self.session(mocker)
    assert phone.rpc("params.set", 0.0, {"values": {"CarParamsSP": "x"}})["result"] == {"ok": ["CarParamsSP"]}
    got = phone.rpc("params.get", 0.0, {"keys": ["CarParamsSP", "SunnylinkTempFault"]})
    assert got["result"] == {"values": {"CarParamsSP": "x", "SunnylinkTempFault": None}}
    refused = phone.rpc("params.set", 0.0, {"values": {"CarParamsSP": "y", "BluetoothAllowed": False}})
    assert refused["error"]["code"] == -32001 and h.params.data["CarParamsSP"] == "x"

  def test_params_get_refuses_local_keys(self, mocker):
    _, phone = self.session(mocker)
    refused = phone.rpc("params.get", 0.0, {"keys": ["DongleId", "SunnylinkLocalBleGrants"]})
    assert refused["error"]["code"] == -32001

  def test_params_get_time(self, mocker):
    h, phone = self.session(mocker)
    h.params.known.add("InstallDate")
    h.params.data["InstallDate"] = datetime.datetime(2026, 1, 2)
    assert phone.rpc("params.get", 0.0, {"keys": ["InstallDate"]})["result"] == {"values": {"InstallDate": "2026-01-02T00:00:00"}}

  def test_params_set_writes_nothing_on_a_bad_value(self, mocker):
    h, phone = self.session(mocker)
    h.params.known.add("IsMetric")
    h.params.types["IsMetric"] = ParamKeyType.BOOL
    refused = phone.rpc("params.set", 0.0, {"values": {"CarParamsSP": "y", "IsMetric": "yes"}})
    assert refused["error"]["code"] == -32001 and "CarParamsSP" not in h.params.data

  def test_non_object_bodies(self, mocker):
    h, phone = self.session(mocker)
    body = json.dumps({"jsonrpc": "2.0", "id": 2, "method": "params.get", "params": ["DongleId"]}).encode()
    h.send_record(phone, s.RPC, body, 0.0)
    assert json.loads(phone.pop_record(s.RPC))["error"]["code"] == -32600

  def test_hotspot_start(self, mocker):
    h, phone = self.session(mocker)
    h.send_record(phone, s.RPC, json.dumps({"jsonrpc": "2.0", "id": 4, "method": "hotspot.start"}).encode(), 0.0)
    assert phone.inbox == [] and h.wifi.requested is True
    h.wifi.active = True
    h.tick(1.0)
    assert json.loads(phone.pop_record(s.RPC))["result"] == {"ssid": "weedle-test", "password": "pw-test"}

  def test_forget_self(self, mocker):
    h, phone = self.session(mocker)
    assert phone.rpc("phones.forgetSelf", 0.0)["result"] == {}
    assert h.grant_list() == [] and not phone.connected

  def test_stream_rejects_disallowed_port(self, mocker):
    from openpilot.sunnypilot.system.ble import stream as st
    h, phone = self.session(mocker)
    open_req = (1).to_bytes(2, "big") + bytes([st.STREAM_OPEN]) + (80).to_bytes(2, "big") + (16384).to_bytes(4, "big")
    h.send_record(phone, s.STREAM, open_req, 0.0)
    assert phone.pop_record(s.STREAM)[2:4] == bytes([st.STREAM_ERROR, st.ERR_UNSUPPORTED_PORT])

  def test_stream_waits_for_credit_before_reading(self, mocker):
    from openpilot.sunnypilot.system.ble import stream as st
    with socket.create_server(("127.0.0.1", 0)) as srv:
      port = srv.getsockname()[1]
      mocker.patch.object(st, "ALLOWED_PORTS", (port,))
      h, phone = self.session(mocker)
      open_req = (7).to_bytes(2, "big") + bytes([st.STREAM_OPEN]) + port.to_bytes(2, "big") + (0).to_bytes(4, "big")
      h.send_record(phone, s.STREAM, open_req, 0.0)
      conn, _ = srv.accept()
      with conn:
        for fd, events in h.engine.stream_selector_entries():
          h.route(h.engine.on_stream_ready(fd, False, bool(events & selectors.EVENT_WRITE)))
        assert phone.pop_record(s.STREAM)[:3] == (7).to_bytes(2, "big") + bytes([st.STREAM_OPEN_OK])
        conn.sendall(b"SSH-2.0-OpenSSH\r\n")
        assert h.engine.stream_selector_entries() == []
