"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import base64
import hashlib
import json

from cryptography.hazmat.primitives import serialization
from cryptography.hazmat.primitives.asymmetric import ec

from openpilot.common.test import Mocker, OpenpilotTestCase
from openpilot.sunnypilot.system.ble import connect_phone as cp



class FakeParams:
  """Stores JSON text like the real JSON params, so values that cannot be stored fail here too."""

  def __init__(self):
    self.data: dict[str, str] = {}

  def get(self, key, block=False, return_default=False):
    return json.loads(self.data[key]) if key in self.data else None

  def put(self, key, value, block=False):
    self.data[key] = json.dumps(value)

  def remove(self, key):
    self.data.pop(key, None)

  def get_bool(self, key):
    return bool(self.get(key))


def use_key(mocker: Mocker) -> ec.EllipticCurvePrivateKey:
  key = ec.generate_private_key(ec.SECP256R1())
  pem = key.private_bytes(serialization.Encoding.PEM, serialization.PrivateFormat.TraditionalOpenSSL, serialization.NoEncryption()).decode()
  mocker.patch.object(cp.BaseApi, "get_key_pair", return_value=("ES256", pem, "unused"))
  return key


def spki_hash(key: ec.EllipticCurvePrivateKey) -> bytes:
  return hashlib.sha256(key.public_key().public_bytes(serialization.Encoding.DER, serialization.PublicFormat.SubjectPublicKeyInfo)).digest()


class TestCode(OpenpilotTestCase):
  def test_refused_codes_are_redrawn(self, mocker):
    mocker.patch.object(cp.secrets, "randbelow", side_effect=[11111110, 88888887, 12345677, 87654320, 0])
    assert cp.generate_code() == 1

  def test_qr_payload(self, mocker):
    key = use_key(mocker)
    text = cp.qr_text(1234, b"\xaa" * 8)
    assert text.startswith("SLC1:") and len(text) == 64
    assert base64.urlsafe_b64decode(text[5:] + "=") == (1234).to_bytes(4, "big") + spki_hash(key) + b"\xaa" * 8


class TestWindow(OpenpilotTestCase):
  def test_open_ready_then_timeout(self, mocker):
    use_key(mocker)
    mocker.patch.object(cp, "generate_code", return_value=42)
    window = cp.ConnectPhoneWindow()
    assert window.open(1000.0, seq=7) == "ok"
    assert window.state()["state"] == "starting" and window.state()["code"] == "00000042"
    window.tick(1002.0)
    assert window.state()["state"] == "open"
    window.tick(1002.0 + cp.WINDOW_SECONDS)
    assert window.state() == {"seq": 7, "state": "closed", "reason": "timeout"}

  def test_held_window_does_not_time_out(self, mocker):
    use_key(mocker)
    window = cp.ConnectPhoneWindow()
    window.open(1000.0)
    window.tick(1000.0)
    window.hold()
    window.tick(1000.0 + cp.WINDOW_SECONDS + 60)
    assert window.active

  def test_secret_only_while_open(self, mocker):
    use_key(mocker)
    window = cp.ConnectPhoneWindow()
    assert window.secret() is None
    window.open(1000.0)
    secret = window.secret()
    assert secret is not None
    digits, nonce = secret
    assert len(digits) == 8 and digits.isdigit() and len(nonce) == 8
    window.cancel()
    assert window.secret() is None

  def test_request(self):
    params = FakeParams()
    first = cp.write_request(params, "open")
    second = cp.write_request(params, "remove", phone="abc")
    assert second > first
    assert params.get(cp.REQUEST_KEY) == {"seq": second, "action": "remove", "phone": "abc"}
    with self.assertRaises(ValueError):
      cp.write_request(params, "bogus")

  def test_remove_phone(self):
    params = FakeParams()
    params.put("SunnylinkLocalBleGrants", [{"spki": "a"}, {"spki": "b"}])
    params.put("BluetoothAllowed", True)
    cp.remove_phone(params, "a")
    assert params.get(cp.REQUEST_KEY)["phone"] == "a"
    params.put("BluetoothAllowed", False)
    cp.remove_phone(params, "a")
    assert params.get("SunnylinkLocalBleGrants") == [{"spki": "b"}]
