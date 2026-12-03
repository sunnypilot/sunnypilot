"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import secrets
import time
from dataclasses import dataclass

from openpilot.sunnypilot.system.p2p.server import P2P_PORT, P2pTlsServer
from openpilot.sunnypilot.system.p2p.transports import (
  ActiveTransport,
  LanWifiTransport,
  SoftApTransport,
  WifiDirectTransport,
  get_wlan0_ipv4,
)

DEFAULT_TTL_SEC = 90.0
MIN_TTL_SEC = 15.0
MAX_TTL_SEC = 180.0


@dataclass
class _ActiveSession:
  session_id: str
  transport: ActiveTransport
  backend: object
  server: P2pTlsServer
  auth_token: str
  ttl_sec: float
  expires_at: float


class P2pManager:
  def __init__(self, wifi_factory, rpc_handler=None, telemetry_hub=None):
    self._lan = LanWifiTransport()
    self._direct = WifiDirectTransport()
    self._softap = SoftApTransport(wifi_factory)
    self._rpc_handler = rpc_handler
    self._telemetry = telemetry_hub
    self._active: _ActiveSession | None = None

  def capabilities(self) -> dict:
    transports = []
    wlan0_ip = get_wlan0_ipv4()
    if wlan0_ip is not None:
      transports.append("lan_wifi")
    if self._direct.is_ready():
      transports.append("wifi_direct")
    transports.append("softap")
    return {
      "transports": transports,
      "wlan0_ip": wlan0_ip,
    }

  def start_softap_nonblocking(self, ttl_sec: float = DEFAULT_TTL_SEC, now: float | None = None):
    """Begin SoftAP tethering without blocking; returns (result_dict, None) or (None, wifi_handle)."""
    self.stop()
    wifi, ready = self._softap.begin_start()
    if ready:
      return self._finish_softap(wifi, ttl_sec=ttl_sec, now=now), None
    return None, wifi

  def poll_softap_ready(self, wifi, ttl_sec: float = DEFAULT_TTL_SEC, now: float | None = None) -> dict | None:
    if not self._softap.is_ap_ready(wifi):
      return None
    return self._finish_softap(wifi, ttl_sec=ttl_sec, now=now)

  def _finish_softap(self, wifi, ttl_sec: float = DEFAULT_TTL_SEC, now: float | None = None) -> dict:
    now = time.monotonic() if now is None else now
    ttl = max(MIN_TTL_SEC, min(MAX_TTL_SEC, float(ttl_sec)))
    session_id = secrets.token_hex(12)
    auth_token = secrets.token_urlsafe(32)
    active = self._softap.finish_start(wifi)
    server = P2pTlsServer(
      bind_host=active.bind_host,
      port=P2P_PORT,
      auth_token=auth_token,
      bind_interface=active.bind_interface,
      rpc_handler=self._rpc_handler,
      telemetry_hub=self._telemetry,
      on_activity=self.touch,
    )
    try:
      server.start()
    except Exception:
      self._softap.stop()
      raise
    self._active = _ActiveSession(
      session_id=session_id,
      transport=active,
      backend=self._softap,
      server=server,
      auth_token=auth_token,
      ttl_sec=ttl,
      expires_at=now + ttl,
    )
    return {
      "session_id": session_id,
      "transport": active.kind,
      "peer_host": active.peer_host,
      "peer_port": P2P_PORT,
      "auth_token": auth_token,
      "tls_cert_sha256": server.cert_sha256,
      "ssid": active.ssid,
      "passphrase": active.passphrase,
      "ttl_sec": int(ttl),
    }

  def start(self, kind: str, ttl_sec: float = DEFAULT_TTL_SEC, now: float | None = None,
            ssid: str | None = None, passphrase: str | None = None) -> dict:
    now = time.monotonic() if now is None else now
    ttl = max(MIN_TTL_SEC, min(MAX_TTL_SEC, float(ttl_sec)))
    self.stop()

    backend = {"lan_wifi": self._lan, "wifi_direct": self._direct, "softap": self._softap}.get(kind)
    if backend is None:
      raise ValueError(f"unsupported transport {kind}")

    session_id = secrets.token_hex(12)
    auth_token = secrets.token_urlsafe(32)
    if kind == "wifi_direct":
      active = backend.start(session_id, ssid=ssid, passphrase=passphrase)
    else:
      active = backend.start(session_id)
    server = P2pTlsServer(
      bind_host=active.bind_host,
      port=P2P_PORT,
      auth_token=auth_token,
      bind_interface=active.bind_interface,
      rpc_handler=self._rpc_handler,
      telemetry_hub=self._telemetry,
      on_activity=self.touch,
    )
    try:
      server.start()
    except Exception:
      backend.stop()
      raise

    self._active = _ActiveSession(
      session_id=session_id,
      transport=active,
      backend=backend,
      server=server,
      auth_token=auth_token,
      ttl_sec=ttl,
      expires_at=now + ttl,
    )
    return {
      "session_id": session_id,
      "transport": active.kind,
      "peer_host": active.peer_host,
      "peer_port": P2P_PORT,
      "auth_token": auth_token,
      "tls_cert_sha256": server.cert_sha256,
      "ssid": active.ssid,
      "passphrase": active.passphrase,
      "ttl_sec": int(ttl),
    }

  def touch(self) -> None:
    if self._active is not None:
      self._active.expires_at = time.monotonic() + self._active.ttl_sec

  def keepalive(self, session_id: str, ttl_sec: float = DEFAULT_TTL_SEC, now: float | None = None) -> dict:
    now = time.monotonic() if now is None else now
    if self._active is None or self._active.session_id != session_id:
      raise KeyError("unknown p2p session")
    ttl = max(MIN_TTL_SEC, min(MAX_TTL_SEC, float(ttl_sec)))
    self._active.ttl_sec = ttl
    self._active.expires_at = now + ttl
    return {"session_id": session_id, "ttl_sec": int(ttl)}

  def stop(self, session_id: str | None = None) -> None:
    if self._active is None:
      return
    if session_id is not None and self._active.session_id != session_id:
      return
    sess = self._active
    self._active = None
    try:
      sess.server.stop()
    finally:
      sess.backend.stop()

  def poll(self, now: float | None = None) -> None:
    now = time.monotonic() if now is None else now
    if self._active is not None and now >= self._active.expires_at:
      self.stop()
