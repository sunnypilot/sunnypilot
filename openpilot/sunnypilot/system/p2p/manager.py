"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import json
import secrets
import time
import urllib.request
from dataclasses import dataclass

from openpilot.sunnypilot.system.p2p.server import P2P_PORT, WEBRTC_LOCAL_URL, P2pTlsServer
from openpilot.sunnypilot.system.p2p.transports import (
  ActiveTransport,
  SoftApTransport,
  WifiAwareTransport,
  WifiDirectTransport,
)

DEFAULT_TTL_SEC = 60.0
MIN_TTL_SEC = 15.0
MAX_TTL_SEC = 180.0


@dataclass
class _P2pSession:
  session_id: str
  transport: ActiveTransport
  auth_token: str
  server: P2pTlsServer
  expires_at: float


class P2pManager:
  def __init__(self, wifi_factory, aware=None, direct=None, softap=None):
    self._aware = aware or WifiAwareTransport()
    self._direct = direct or WifiDirectTransport()
    self._softap = softap or SoftApTransport(wifi_factory)
    self._active: _P2pSession | None = None

  def capabilities(self) -> dict:
    nan_ready = self._aware.is_ready()
    direct_ready = self._direct.is_ready()
    transports = []
    if nan_ready:
      transports.append("wifi_aware")
    if direct_ready:
      transports.append("wifi_direct")
    transports.append("softap")
    return {
      "version": 1,
      "transports": transports,
      "nan_ready": nan_ready,
      "wifi_aware_nan4": False,
      "active_session_id": self._active.session_id if self._active else None,
    }

  def start(self, transport: str | None, ttl_sec: float | None, now: float) -> dict:
    ttl = max(MIN_TTL_SEC, min(MAX_TTL_SEC, float(ttl_sec or DEFAULT_TTL_SEC)))
    requested = transport or "wifi_aware"

    if self._active is not None and self._active.transport.kind == requested:
      self._active.expires_at = now + ttl
      return self._session_payload(self._active)

    self.stop(None)
    session_id = secrets.token_hex(12)
    auth_token = secrets.token_urlsafe(32)

    if requested == "wifi_aware":
      active_transport = self._aware.start(session_id)
    elif requested == "wifi_direct":
      active_transport = self._direct.start(session_id)
    elif requested == "softap":
      active_transport = self._softap.start(session_id)
    else:
      raise ValueError(f"unsupported transport {requested}")

    server = P2pTlsServer(
      bind_host=active_transport.bind_host,
      port=P2P_PORT,
      auth_token=auth_token,
      bind_interface=active_transport.bind_interface,
    )
    try:
      server.start()
    except Exception:
      self._stop_transport(active_transport.kind)
      raise

    self._active = _P2pSession(
      session_id=session_id,
      transport=active_transport,
      auth_token=auth_token,
      server=server,
      expires_at=now + ttl,
    )
    return self._session_payload(self._active)

  def keepalive(self, session_id: str | None, ttl_sec: float | None, now: float) -> dict:
    if self._active is None or (session_id and self._active.session_id != session_id):
      raise ValueError("no active p2p session")
    ttl = max(MIN_TTL_SEC, min(MAX_TTL_SEC, float(ttl_sec or DEFAULT_TTL_SEC)))
    self._active.expires_at = now + ttl
    return {"ok": True, "expires_at": int(time.time() + ttl)}

  def stop(self, session_id: str | None) -> dict:
    sess = self._active
    if sess is None:
      return {"ok": True}
    if session_id and sess.session_id != session_id:
      return {"ok": True}
    self._active = None
    try:
      sess.server.stop()
    finally:
      self._stop_transport(sess.transport.kind)
    return {"ok": True}

  def poll(self, now: float) -> None:
    sess = self._active
    if sess is None:
      return
    if sess.server.active_connections > 0:
      return
    if now >= sess.expires_at:
      self.stop(sess.session_id)

  def webrtc_start_stream(self, args: dict) -> dict:
    payload = json.dumps({
      "sdp": args.get("sdp", ""),
      "cameras": args.get("cameras", ["wideRoad"]),
      "bridge_services_in": args.get("bridge_services_in", []),
      "bridge_services_out": args.get("bridge_services_out", []),
    }).encode("utf-8")
    req = urllib.request.Request(WEBRTC_LOCAL_URL, data=payload, headers={"Content-Type": "application/json"}, method="POST")
    with urllib.request.urlopen(req, timeout=10.0) as resp:
      return json.loads(resp.read().decode("utf-8"))

  def _stop_transport(self, kind: str) -> None:
    if kind == "wifi_aware":
      self._aware.stop()
    elif kind == "wifi_direct":
      self._direct.stop()
    elif kind == "softap":
      self._softap.stop()

  def _session_payload(self, sess: _P2pSession) -> dict:
    t = sess.transport
    out = {
      "session_id": sess.session_id,
      "transport": t.kind,
      "peer_host": t.peer_host,
      "peer_port": P2P_PORT,
      "auth_token": sess.auth_token,
      "tls_cert_sha256": sess.server.cert_sha256,
      "expires_at": int(time.time() + DEFAULT_TTL_SEC),
    }
    if t.service_name:
      out["service_name"] = t.service_name
    if t.pmk_b64:
      out["pmk_b64"] = t.pmk_b64
    if t.ssid:
      out["ssid"] = t.ssid
    if t.passphrase:
      out["passphrase"] = t.passphrase
    return out
