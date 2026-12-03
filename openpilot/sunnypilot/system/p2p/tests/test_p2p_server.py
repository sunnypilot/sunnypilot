"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import hashlib
import json
import socket
import ssl
import time
import urllib.error
import urllib.request

from openpilot.sunnypilot.system.p2p.server import P2pTlsServer


class _FakeHub:
  def subscribe(self, *args): pass
  def unsubscribe(self, *args): pass
  def drain(self, *args): return []
  def remove_device(self, *args): pass
  def close(self): pass


def _free_port() -> int:
  with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
    s.bind(("127.0.0.1", 0))
    return s.getsockname()[1]


def test_p2p_server_ping_rpc_and_tunnel():
  port = _free_port()
  echo_srv = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
  echo_srv.bind(("127.0.0.1", 0))
  echo_srv.listen(1)

  activity_calls = []
  hub = _FakeHub()

  def rpc_handler(body: bytes) -> dict:
    req = json.loads(body)
    return {"jsonrpc": "2.0", "id": req["id"], "result": {"echo": req["method"]}}

  srv = P2pTlsServer(
    bind_host="127.0.0.1",
    port=port,
    auth_token="secret-token",
    rpc_handler=rpc_handler,
    telemetry_hub=hub,
    on_activity=lambda: activity_calls.append(1),
  )
  srv.start()
  try:
    ctx = ssl._create_unverified_context()
    req = urllib.request.Request(
      f"https://127.0.0.1:{port}/v1/ping",
      headers={"Authorization": "Bearer secret-token"},
    )
    with ctx.wrap_socket(socket.create_connection(("127.0.0.1", port), timeout=3)) as s:
      assert hashlib.sha256(s.getpeercert(binary_form=True)).hexdigest() == srv.cert_sha256
    with urllib.request.urlopen(req, context=ctx, timeout=3) as resp:
      assert resp.status == 200
      assert json.loads(resp.read()) == {"ok": True}

    rpc_req = urllib.request.Request(
      f"https://127.0.0.1:{port}/v1/rpc",
      data=json.dumps({"jsonrpc": "2.0", "id": 7, "method": "status.get", "params": {}}).encode(),
      headers={"Authorization": "Bearer secret-token", "Content-Type": "application/json"},
      method="POST",
    )
    with urllib.request.urlopen(rpc_req, context=ctx, timeout=3) as resp:
      assert resp.status == 200
      assert json.loads(resp.read()) == {"jsonrpc": "2.0", "id": 7, "result": {"echo": "status.get"}}

    bad_req = urllib.request.Request(
      f"https://127.0.0.1:{port}/v1/ping",
      headers={"Authorization": "Bearer wrong"},
    )
    try:
      urllib.request.urlopen(bad_req, context=ctx, timeout=3)
      raise AssertionError("expected 401")
    except urllib.error.HTTPError as e:
      assert e.code == 401

    assert len(activity_calls) >= 2
  finally:
    srv.stop()
    hub.close()
    echo_srv.close()
