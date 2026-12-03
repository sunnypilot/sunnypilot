"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import asyncio
import base64
import hashlib
import hmac
import json
import os
import socket
import ssl
import struct
import subprocess
import tempfile
import threading
import time
from collections.abc import Callable

P2P_PORT = 8443
ALLOWED_TUNNEL_PORTS = frozenset({22})
WS_MAGIC = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11"


def generate_ephemeral_tls_cert() -> tuple[str, str, str]:
  tmp_dir = tempfile.mkdtemp(prefix="sunnylink-p2p-tls-")
  key_path = os.path.join(tmp_dir, "key.pem")
  cert_path = os.path.join(tmp_dir, "cert.pem")
  der_path = os.path.join(tmp_dir, "cert.der")
  subprocess.run(
    [
      "openssl", "req", "-x509", "-newkey", "ec",
      "-pkeyopt", "ec_paramgen_curve:prime256v1",
      "-keyout", key_path, "-out", cert_path,
      "-days", "1", "-nodes", "-subj", "/CN=sunnylink-p2p",
    ],
    check=True,
    stdout=subprocess.DEVNULL,
    stderr=subprocess.DEVNULL,
  )
  subprocess.run(
    ["openssl", "x509", "-in", cert_path, "-outform", "DER", "-out", der_path],
    check=True,
    stdout=subprocess.DEVNULL,
    stderr=subprocess.DEVNULL,
  )
  with open(der_path, "rb") as f:
    fingerprint = hashlib.sha256(f.read()).hexdigest()
  return cert_path, key_path, fingerprint


def _ws_frame(opcode: int, payload: bytes) -> bytes:
  header = bytearray([0x80 | (opcode & 0x0F)])
  length = len(payload)
  if length < 126:
    header.append(length)
  elif length < 65536:
    header.append(126)
    header.extend(struct.pack("!H", length))
  else:
    header.append(127)
    header.extend(struct.pack("!Q", length))
  return bytes(header) + payload


async def _read_ws_frame(reader: asyncio.StreamReader) -> tuple[int, bytes] | None:
  try:
    b1, b2 = await reader.readexactly(2)
  except (asyncio.IncompleteReadError, ConnectionError):
    return None
  opcode = b1 & 0x0F
  masked = (b2 & 0x80) != 0
  length = b2 & 0x7F
  if length == 126:
    length = struct.unpack("!H", await reader.readexactly(2))[0]
  elif length == 127:
    length = struct.unpack("!Q", await reader.readexactly(8))[0]
  if length > 1024 * 1024:
    return None
  mask_key = await reader.readexactly(4) if masked else b""
  payload = bytearray(await reader.readexactly(length))
  if masked:
    for i in range(length):
      payload[i] ^= mask_key[i % 4]
  return opcode, bytes(payload)


class P2pTlsServer:
  def __init__(
    self,
    bind_host: str,
    port: int,
    auth_token: str,
    bind_interface: str | None = None,
    rpc_handler: Callable[[bytes], dict | None] | None = None,
    telemetry_hub=None,
    on_activity: Callable[[], None] | None = None,
  ):
    self._bind_host = bind_host
    self._port = port
    self._auth_token = auth_token
    self._bind_interface = bind_interface
    self._rpc_handler = rpc_handler
    self._telemetry = telemetry_hub
    self._on_activity = on_activity
    self._cert_path, self._key_path, self.cert_sha256 = generate_ephemeral_tls_cert()
    self._loop: asyncio.AbstractEventLoop | None = None
    self._thread: threading.Thread | None = None
    self._server: asyncio.AbstractServer | None = None
    self._ready = threading.Event()
    self._error: Exception | None = None

  def start(self) -> None:
    self._ready.clear()
    self._error = None
    self._thread = threading.Thread(target=self._run_loop, name="p2p-tls-server", daemon=True)
    self._thread.start()
    if not self._ready.wait(timeout=5.0):
      raise RuntimeError("P2P TLS server startup timed out")
    if self._error is not None:
      raise self._error

  def stop(self) -> None:
    loop = self._loop
    if loop is not None and loop.is_running():
      loop.call_soon_threadsafe(self._shutdown_in_loop)
    if self._thread is not None:
      self._thread.join(timeout=2.0)
      self._thread = None
    for path in (self._cert_path, self._key_path):
      try:
        os.unlink(path)
      except OSError:
        pass

  def _shutdown_in_loop(self) -> None:
    if self._server is not None:
      self._server.close()
    if self._loop is not None:
      self._loop.stop()

  def _run_loop(self) -> None:
    loop = asyncio.new_event_loop()
    asyncio.set_event_loop(loop)
    self._loop = loop
    try:
      loop.run_until_complete(self._start_server())
    except Exception as e:
      self._error = e
      self._ready.set()
      return
    self._ready.set()
    try:
      loop.run_forever()
    finally:
      loop.close()

  async def _start_server(self) -> None:
    ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    ctx.minimum_version = ssl.TLSVersion.TLSv1_2
    ctx.load_cert_chain(self._cert_path, self._key_path)

    host_clean = self._bind_host.split("%")[0]
    family = socket.AF_INET6 if ":" in host_clean else socket.AF_INET
    sock = socket.socket(family, socket.SOCK_STREAM)
    sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
    if self._bind_interface:
      try:
        sock.setsockopt(socket.SOL_SOCKET, socket.SO_BINDTODEVICE, self._bind_interface.encode())
      except OSError:
        pass
    sock.bind((host_clean, self._port))
    sock.listen(32)
    sock.setblocking(False)
    self._server = await asyncio.start_server(self._handle_client, sock=sock, ssl=ctx)

  def _authorized(self, headers: dict[str, str]) -> bool:
    auth = headers.get("authorization", "")
    if not auth.startswith("Bearer "):
      return False
    return hmac.compare_digest(auth[7:].strip(), self._auth_token)

  async def _handle_client(self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter) -> None:
    try:
      first = True
      while True:
        try:
          head = await asyncio.wait_for(reader.readuntil(b"\r\n\r\n"), timeout=10.0 if first else 60.0)
        except Exception:
          break
        first = False

        lines = head.decode("latin1").split("\r\n")
        parts = lines[0].split(" ")
        if len(parts) < 2:
          break
        method, target = parts[0].upper(), parts[1]
        headers: dict[str, str] = {}
        for line in lines[1:]:
          if ":" in line:
            k, v = line.split(":", 1)
            headers[k.strip().lower()] = v.strip()

        if not self._authorized(headers):
          await self._send_json(writer, 401, {"error": "unauthorized"})
          break

        if self._on_activity is not None:
          self._on_activity()

        keep_alive = headers.get("connection", "").lower() != "close"

        try:
          if method == "GET" and target == "/v1/ping":
            await self._send_json(writer, 200, {"ok": True}, keep_alive=keep_alive)
          elif method == "POST" and target == "/v1/rpc":
            await self._handle_rpc(reader, writer, headers, keep_alive=keep_alive)
          elif method == "GET" and target == "/v1/telemetry":
            await self._handle_telemetry_ws(reader, writer, headers)
            return
          elif method == "CONNECT" and target.startswith("/v1/tunnel/"):
            await self._handle_tunnel(reader, writer, target)
            return
          else:
            await self._send_json(writer, 404, {"error": "not found"}, keep_alive=keep_alive)
        except Exception:
          break

        if not keep_alive:
          break
    finally:
      if not writer.is_closing():
        writer.close()

  async def _send_json(self, writer: asyncio.StreamWriter, status: int, body: dict, keep_alive: bool = False) -> None:
    raw = json.dumps(body, separators=(",", ":")).encode("utf-8")
    reason = {200: "OK", 400: "Bad Request", 401: "Unauthorized", 403: "Forbidden",
              404: "Not Found", 502: "Bad Gateway", 503: "Service Unavailable"}.get(status, "Error")
    conn = "keep-alive" if keep_alive else "close"
    resp = (
      f"HTTP/1.1 {status} {reason}\r\n"
      f"Content-Type: application/json\r\n"
      f"Content-Length: {len(raw)}\r\n"
      f"Connection: {conn}\r\n\r\n"
    ).encode("latin1") + raw
    writer.write(resp)
    await writer.drain()

  async def _handle_rpc(self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter,
                        headers: dict[str, str], keep_alive: bool = False) -> None:
    if self._rpc_handler is None:
      await self._send_json(writer, 503, {"error": "rpc unavailable"}, keep_alive=keep_alive)
      return
    try:
      content_len = int(headers.get("content-length", "0"))
    except ValueError:
      await self._send_json(writer, 400, {"error": "invalid content-length"})
      return
    if content_len <= 0 or content_len > 256 * 1024:
      await self._send_json(writer, 400, {"error": "invalid body size"})
      return
    body = await asyncio.wait_for(reader.readexactly(content_len), timeout=10.0)
    resp = self._rpc_handler(body)
    if resp is None:
      await self._send_json(writer, 503, {"error": "async rpc unsupported over wifi"}, keep_alive=keep_alive)
      return
    await self._send_json(writer, 200, resp, keep_alive=keep_alive)

  async def _handle_telemetry_ws(self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter, headers: dict[str, str]) -> None:
    key = headers.get("sec-websocket-key")
    if self._telemetry is None or not key:
      await self._send_json(writer, 400, {"error": "websocket unavailable"})
      writer.close()
      return
    accept = base64.b64encode(hashlib.sha1((key + WS_MAGIC).encode("latin1")).digest()).decode("latin1")
    writer.write((
      "HTTP/1.1 101 Switching Protocols\r\n"
      "Upgrade: websocket\r\n"
      "Connection: Upgrade\r\n"
      f"Sec-WebSocket-Accept: {accept}\r\n\r\n"
    ).encode("latin1"))
    await writer.drain()

    dev_id = f"wifi-{id(writer)}"
    stop = asyncio.Event()

    async def recv_loop() -> None:
      while not stop.is_set():
        frame = await _read_ws_frame(reader)
        if frame is None:
          break
        opcode, payload = frame
        if opcode == 0x8:  # close
          break
        if opcode == 0x9:  # ping
          writer.write(_ws_frame(0xA, payload))
          await writer.drain()
          continue
        if opcode == 0x1:  # text
          try:
            msg = json.loads(payload.decode("utf-8"))
            if isinstance(msg.get("subscribe"), dict):
              self._telemetry.subscribe(dev_id, msg["subscribe"], time.monotonic())
            if isinstance(msg.get("unsubscribe"), list):
              self._telemetry.unsubscribe(dev_id, msg["unsubscribe"])
          except Exception:
            pass
      stop.set()

    async def send_loop() -> None:
      while not stop.is_set():
        frames = self._telemetry.drain(time.monotonic())
        for target_dev, payload in frames:
          if target_dev == dev_id:
            writer.write(_ws_frame(0x1, payload))
        if frames:
          await writer.drain()
        if self._on_activity is not None:
          self._on_activity()
        await asyncio.sleep(0.1)

    try:
      await asyncio.gather(recv_loop(), send_loop())
    except Exception:
      pass
    finally:
      stop.set()
      self._telemetry.remove_device(dev_id)
      if not writer.is_closing():
        writer.close()

  async def _handle_tunnel(self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter, target: str) -> None:
    try:
      port = int(target.rsplit("/", 1)[-1])
    except ValueError:
      await self._send_json(writer, 400, {"error": "invalid port"})
      writer.close()
      return
    if port not in ALLOWED_TUNNEL_PORTS:
      await self._send_json(writer, 403, {"error": "port forbidden"})
      writer.close()
      return

    try:
      up_r, up_w = await asyncio.open_connection("127.0.0.1", port)
    except OSError:
      await self._send_json(writer, 502, {"error": "upstream unavailable"})
      writer.close()
      return

    writer.write(b"HTTP/1.1 200 Connection Established\r\n\r\n")
    await writer.drain()

    async def pipe(src: asyncio.StreamReader, dst: asyncio.StreamWriter) -> None:
      try:
        while True:
          chunk = await src.read(65536)
          if not chunk:
            break
          if self._on_activity is not None:
            self._on_activity()
          dst.write(chunk)
          await dst.drain()
      except Exception:
        pass
      finally:
        if not dst.is_closing():
          dst.close()

    await asyncio.gather(pipe(reader, up_w), pipe(up_r, writer))
