"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import base64
import datetime
import gzip
import json

from openpilot.common.hardware import HARDWARE
from openpilot.common.params import ParamKeyType
from openpilot.common.version import get_version
from openpilot.sunnypilot.sunnylink.athena.params_guard import BLOCKED_PARAMS, is_local_param
from openpilot.sunnypilot.models.model_name import DEFAULT_BIG_MODEL, DEFAULT_MODEL
from openpilot.sunnypilot.sunnylink.capabilities import CAPABILITY_LABELS, CAR_CAPABILITY_FIELDS, generate_capabilities
from openpilot.sunnypilot.sunnylink.tools.generate_settings_schema import generate_schema
from openpilot.sunnypilot.system.ble.telemetry import AVAILABLE_TOPICS

# what sunnylink's getParams reports for a key that was never set and has no default
UNSET_VALUES = {ParamKeyType.BOOL: False, ParamKeyType.INT: 0, ParamKeyType.FLOAT: 0.0, ParamKeyType.STRING: "", ParamKeyType.JSON: {}}

METHOD_NOT_FOUND = -32601
INVALID_REQUEST = -32600
REFUSED = -32001
MAX_PARAM_KEYS = 32
HOTSPOT_WAIT = 30.0  # seconds for the hotspot to come up after hotspot.start


class RpcError(Exception):
  def __init__(self, code: int, message: str):
    super().__init__(message)
    self.code = code


def _refused(message: str) -> RpcError:
  return RpcError(REFUSED, message)


def _wifi_status() -> dict:
  # wpa_supplicant answers at once; a fresh WifiManager reports no SSID until its own thread catches up
  try:
    from openpilot.common.hardware.comma.hardware import wpa_supplicant_cmd
    status = wpa_supplicant_cmd("STATUS")
  except (OSError, ImportError):
    return {"wifi_ssid": None, "hotspot": False}
  hotspot = status.get("mode") == "AP"
  connected = status.get("wpa_state") == "COMPLETED" and not hotspot
  return {"wifi_ssid": (status.get("ssid") or None) if connected else None, "hotspot": hotspot}


def _default_wifi():
  from openpilot.system.ui.lib.wifi_manager import WifiManager
  wifi = WifiManager()
  wifi.set_active(False)  # only tethering is used here: no network scans
  return wifi


class Rpc:
  def __init__(self, params, wifi=None, telemetry=None):
    self._params = params
    self._wifi_factory = wifi or _default_wifi
    self._wifi_obj = None
    self._sm = None
    self._telemetry = telemetry
    self._pending: list[tuple[str, int, float]] = []  # hotspot.start waiting for the hotspot

  def handle(self, token: str, body: bytes, grants: list[dict], this: str | None, now: float) -> tuple[dict | None, str | None]:
    # returns (response, after): response None means answered later by poll(); after "forget" drops the link
    try:
      request = json.loads(body)
      rid, method = request["id"], request["method"]
      args = request.get("params") or {}
      if not isinstance(rid, int) or not isinstance(method, str) or not isinstance(args, dict):
        raise TypeError("id, method and params")
    except (ValueError, KeyError, TypeError, AttributeError):
      return _envelope(None, error=(INVALID_REQUEST, "invalid request")), None
    try:
      return self._dispatch(token, rid, method, args, grants, this, now)
    except RpcError as e:
      return _envelope(rid, error=(e.code, str(e))), None

  def poll(self, now: float) -> list[tuple[str, dict]]:
    done, waiting = [], []
    for token, rid, deadline in self._pending:
      wifi = self._wifi()
      if wifi.is_tethering_active():
        done.append((token, _envelope(rid, result=self._credentials(wifi))))
      elif now >= deadline:
        done.append((token, _envelope(rid, error=(REFUSED, "hotspot did not start"))))
      else:
        waiting.append((token, rid, deadline))
    self._pending = waiting
    return done

  def _dispatch(self, token, rid, method, args, grants, this, now):
    if method == "status.get":
      return _envelope(rid, result=self._status(grants)), None
    if method == "params.get":
      return _envelope(rid, result=self._get(args)), None
    if method == "params.set":
      return _envelope(rid, result=self._set(args)), None
    if method == "params.metadata":
      return _envelope(rid, result=self._params_metadata()), None
    if method == "hotspot.start":
      wifi = self._wifi()
      if wifi.is_tethering_active():
        return _envelope(rid, result=self._credentials(wifi)), None
      wifi.set_tethering_active(True)
      self._pending.append((token, rid, now + HOTSPOT_WAIT))
      return None, None
    if method == "hotspot.stop":
      self._wifi().set_tethering_active(False)
      return _envelope(rid, result={}), None
    if method == "hotspot.credentials":
      wifi = self._wifi()
      if not wifi.is_tethering_active():
        raise _refused("hotspot is off")
      return _envelope(rid, result=self._credentials(wifi)), None
    if method == "phones.list":
      return _envelope(rid, result=[{"name": g["name"], "added": g["added"], "last_seen": g["last_seen"],
                                     "this": g["spki"] == this} for g in grants]), None
    if method == "phones.forgetSelf":
      return _envelope(rid, result={}), "forget"
    if method == "telemetry.subscribe":
      if self._telemetry is None:
        raise RpcError(METHOD_NOT_FOUND, f"unknown method {method}")
      topics = args.get("topics")
      if not isinstance(topics, dict):
        raise _refused("topics must be an object")
      subscribed = self._telemetry.subscribe(token, topics)
      return _envelope(rid, result={"subscribed": subscribed, "available": list(AVAILABLE_TOPICS)}), None
    if method == "telemetry.unsubscribe":
      if self._telemetry is None:
        raise RpcError(METHOD_NOT_FOUND, f"unknown method {method}")
      topics = args.get("topics")
      if topics is not None and (not isinstance(topics, list) or not all(isinstance(t, str) for t in topics)):
        raise _refused("topics must be a list of names")
      self._telemetry.unsubscribe(token, topics)
      return _envelope(rid, result={"ok": True}), None
    raise RpcError(METHOD_NOT_FOUND, f"unknown method {method}")

  def _wifi(self):
    if self._wifi_obj is None:
      try:
        self._wifi_obj = self._wifi_factory()
      except Exception as e:
        raise _refused("wifi unavailable") from e
    return self._wifi_obj

  def _credentials(self, wifi) -> dict:
    return {"ssid": wifi.tethering_ssid, "password": wifi.tethering_password}

  def _update_sm(self):
    if self._sm is None:
      from openpilot.cereal import messaging
      self._sm = messaging.SubMaster(["peripheralState", "deviceState"])
    self._sm.update(0)
    return self._sm

  def _battery_voltage(self) -> float | None:
    try:
      sm = self._update_sm()
      if not sm.seen["peripheralState"]:
        return None
      voltage = sm["peripheralState"].voltage / 1000.0  # mV on the wire
      return voltage if voltage > 0 else None
    except Exception:
      return None

  def _device_state(self) -> dict:
    try:
      sm = self._update_sm()
      if not sm.seen["deviceState"]:
        return {}
      ds = sm["deviceState"]
      return {
        "free_space_percent": float(ds.freeSpacePercent),
        "thermal_status": str(ds.thermalStatus),
        "max_temp_c": float(ds.maxTempC),
      }
    except Exception:
      return {}

  def _status(self, grants: list[dict]) -> dict:
    caps = ["ssh"]
    if self._telemetry is not None:
      caps.append("telemetry")
    status = {"version": get_version(), "agnos": HARDWARE.get_os_version(), "dongle_id": self._params.get("DongleId"),
              "device_type": HARDWARE.get_device_type(),
              "onroad": not self._params.get_bool("IsOffroad"), "engaged": self._params.get_bool("IsEngaged"),
              "network": _wifi_status(), "phones": len(grants), "capabilities": caps}
    status.update(self._device_state())
    battery_voltage = self._battery_voltage()
    if battery_voltage is not None:
      status["battery_voltage"] = battery_voltage
    return status

  def _known(self) -> set[str]:
    return {key.decode() for key in self._params.all_keys()}

  def _check_keys(self, keys: list[str]):
    for key in keys:
      if key in BLOCKED_PARAMS or is_local_param(key):
        raise _refused(f"{key} is not available")

  def _check_known(self, keys: list[str]):
    known = self._known()
    for key in keys:
      if key not in known:
        raise _refused(f"unknown param {key}")

  def _get(self, args: dict) -> dict:
    keys = args.get("keys")
    if not isinstance(keys, list) or len(keys) > MAX_PARAM_KEYS or not all(isinstance(k, str) for k in keys):
      raise _refused("keys must be a list of at most 32 names")
    if any(is_local_param(k) for k in keys):
      raise _refused("local params are not available")
    known = self._known()
    values = {}
    for key in keys:
      value = self._params.get(key, return_default=True) if key in known else None
      if value is None and key in known:
        value = UNSET_VALUES.get(self._params.get_type(key))
      if isinstance(value, bytes):
        value = base64.b64encode(value).decode("ascii")
      elif isinstance(value, datetime.datetime):
        value = value.isoformat()
      values[key] = value
    return {"values": values}

  def _set(self, args: dict) -> dict:
    values = args.get("values")
    if not isinstance(values, dict):
      raise _refused("values must be an object")
    self._check_keys(list(values))
    self._check_known(list(values))
    for key, value in values.items():
      try:
        self._params.python2cpp(type(value), self._params.get_type(key), value, key)
      except (TypeError, ValueError) as e:
        raise _refused(f"bad value for {key}") from e
    for key, value in values.items():
      self._params.put(key, value, block=True)
    return {"ok": list(values)}

  def _params_metadata(self) -> dict:
    try:
      schema = generate_schema()
      schema["capabilities"] = generate_capabilities(self._params)
      schema["capability_labels"] = CAPABILITY_LABELS
      schema["car_capability_fields"] = CAR_CAPABILITY_FIELDS
      schema["default_model"] = DEFAULT_MODEL
      schema["default_big_model"] = DEFAULT_BIG_MODEL
      schema["chestnut_active"] = self._params.get_bool("ChestnutActive")
      raw = json.dumps(schema, separators=(",", ":")).encode("utf-8")
      encoded = base64.b64encode(gzip.compress(raw)).decode("utf-8")
      return {"params_metadata": encoded}
    except Exception as e:
      raise _refused("params metadata unavailable") from e


def _envelope(rid, result=None, error=None) -> dict:
  if error is not None:
    return {"jsonrpc": "2.0", "id": rid, "error": {"code": error[0], "message": error[1]}}
  return {"jsonrpc": "2.0", "id": rid, "result": result}
