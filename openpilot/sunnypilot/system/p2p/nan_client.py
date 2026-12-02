"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import json
import socket

NAN_HELPER_SOCK = "/run/sunnylink-p2p/nan.sock"


class NanClient:
  def __init__(self, sock_path: str = NAN_HELPER_SOCK, timeout: float = 5.0):
    self._sock_path = sock_path
    self._timeout = timeout

  def _call(self, payload: dict) -> dict:
    with socket.socket(socket.AF_UNIX, socket.SOCK_STREAM) as s:
      s.settimeout(self._timeout)
      s.connect(self._sock_path)
      s.sendall((json.dumps(payload, separators=(",", ":")) + "\n").encode("utf-8"))
      chunks = []
      while True:
        data = s.recv(4096)
        if not data:
          break
        chunks.append(data)
        if b"\n" in data:
          break
    if not chunks:
      return {"ok": False, "error": "empty response"}
    return json.loads(b"".join(chunks).decode("utf-8").splitlines()[0])

  def probe(self) -> dict:
    try:
      return self._call({"cmd": "probe"})
    except (OSError, ValueError) as e:
      return {"ok": False, "nan_ready": False, "error": str(e)}

  def start_publish(self, service_name: str, pmk_b64: str) -> dict:
    return self._call({"cmd": "start_publish", "service_name": service_name, "pmk_b64": pmk_b64})

  def stop_publish(self) -> dict:
    try:
      return self._call({"cmd": "stop_publish"})
    except (OSError, ValueError) as e:
      return {"ok": False, "error": str(e)}

  def status(self) -> dict:
    try:
      return self._call({"cmd": "status"})
    except (OSError, ValueError) as e:
      return {"ok": False, "publishing": False, "error": str(e)}
