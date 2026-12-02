"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import asyncio
import hashlib
import hmac
import json
import os
import socket
import ssl
import subprocess
import tempfile
import threading
import urllib.parse
import urllib.request
from pathlib import Path

P2P_PORT = 8443
REALDATA_DIR = Path("/data/media/0/realdata")
ALLOWED_TUNNEL_PORTS = frozenset({22, 5001})
WEBRTC_LOCAL_URL = "http://127.0.0.1:5001/stream"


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


class P2pTlsServer:
  def __init__(self, bind_host: str, port: int, auth_token: str, bind_interface: str | None = None,
               realdata_dir: Path = REALDATA_DIR):
    self._bind_host = bind_host
    self._port = port
    self._auth_token = auth_token
    self._bind_interface = bind_interface
    self._realdata_dir = realdata_dir
    self._cert_path, self._key_path, self.cert_sha256 = generate_ephemeral_tls_cert()
    self._loop: asyncio.AbstractEventLoop | None = None
    self._server: asyncio.base_events.Server | None = None
    self._thread: threading.Thread | None = None
    self._active_conns = 0
    self._ready = threading.Event()
    self._error: Exception | None = None

  @property
  def active_connections(self) -> int:
    return self._active_conns

  def start(self) -> None:
    self._thread = threading.Thread(target=self._run, name="p2p-tls-server", daemon=True)
    self._thread.start()
    self._ready.wait(timeout=5.0)
    if self._error is not None:
      raise self._error

  def stop(self) -> None:
    loop = self._loop
    if loop is not None and not loop.is_closed():
      loop.call_soon_threadsafe(self._shutdown_in_loop)
    if self._thread is not None:
      self._thread.join(timeout=3.0)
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

  def _run(self) -> None:
    self._loop = asyncio.new_event_loop()
    asyncio.set_event_loop(self._loop)
    try:
      self._loop.run_until_complete(self._start_server())
    except Exception as e:
      self._error = e
      self._ready.set()
      return
    self._ready.set()
    try:
      self._loop.run_forever()
    finally:
      self._loop.close()

  async def _start_server(self) -> None:
    ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    ctx.minimum_version = ssl.TLSVersion.TLSv1_2
    ctx.load_cert_chain(self._cert_path, self._key_path)

    host_clean = self._bind_host.split("%")[0]
    family = socket.AF_INET6 if ":" in host_clean else socket.AF_INET
    sock = socket.socket(family, socket.SOCK_STREAM)
    sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    if self._bind_interface and hasattr(socket, "SO_BINDTODEVICE"):
      try:
        sock.setsockopt(socket.SOL_SOCKET, socket.SO_BINDTODEVICE, self._bind_interface.encode("utf-8") + b"\0")
      except OSError:
        pass
    if family == socket.AF_INET6:
      ipv6_freebind = getattr(socket, "IPV6_FREEBIND", 78)
      try:
        sock.setsockopt(socket.IPPROTO_IPV6, ipv6_freebind, 1)
      except OSError:
        pass
      scope_id = socket.if_nametoindex(self._bind_interface) if self._bind_interface else 0
      sock.bind((host_clean, self._port, 0, scope_id))
    else:
      sock.bind((host_clean, self._port))
    sock.listen(16)
    sock.setblocking(False)
    self._server = await asyncio.start_server(self._handle_client, sock=sock, ssl=ctx)

  async def _handle_client(self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter) -> None:
    self._active_conns += 1
    try:
      raw_head = await asyncio.wait_for(reader.readuntil(b"\r\n\r\n"), timeout=10.0)
      lines = raw_head.decode("iso-8859-1").split("\r\n")
      req_parts = lines[0].split(" ")
      if len(req_parts) < 2:
        await self._send_json(writer, 400, {"error": "bad request"})
        return
      method, target = req_parts[0], req_parts[1]
      headers = {}
      for line in lines[1:]:
        if ":" in line:
          k, v = line.split(":", 1)
          headers[k.strip().lower()] = v.strip()

      auth = headers.get("authorization", "")
      token = auth[7:] if auth.startswith("Bearer ") else ""
      if not hmac.compare_digest(token, self._auth_token):
        await self._send_json(writer, 401, {"error": "unauthorized"})
        return

      if method == "CONNECT" and target.startswith("/v1/tunnel/"):
        await self._handle_tunnel(target, reader, writer)
        return

      parsed = urllib.parse.urlsplit(target)
      path = parsed.path
      if method == "GET" and path == "/v1/health":
        await self._send_json(writer, 200, {"ok": True})
      elif method == "GET" and path == "/v1/routes":
        await self._handle_routes_list(writer)
      elif method == "GET" and path.startswith("/v1/routes/"):
        await self._handle_route_file(path, headers.get("range"), writer)
      elif method == "POST" and path == "/v1/webrtc/offer":
        length = int(headers.get("content-length", "0"))
        body = await reader.readexactly(length) if length > 0 else b"{}"
        await self._handle_webrtc_offer(body, writer)
      else:
        await self._send_json(writer, 404, {"error": "not found"})
    except (asyncio.TimeoutError, asyncio.IncompleteReadError, ConnectionError, OSError):
      pass
    finally:
      self._active_conns = max(0, self._active_conns - 1)
      try:
        writer.close()
        await writer.wait_closed()
      except Exception:
        pass

  async def _handle_tunnel(self, target: str, reader: asyncio.StreamReader, writer: asyncio.StreamWriter) -> None:
    try:
      port = int(target.rsplit("/", 1)[-1])
    except ValueError:
      await self._send_json(writer, 400, {"error": "invalid port"})
      return
    if port not in ALLOWED_TUNNEL_PORTS:
      await self._send_json(writer, 403, {"error": "port not allowed"})
      return
    try:
      up_reader, up_writer = await asyncio.open_connection("127.0.0.1", port)
    except OSError as e:
      await self._send_json(writer, 502, {"error": f"upstream connect failed: {e}"})
      return

    writer.write(b"HTTP/1.1 200 Connection Established\r\n\r\n")
    await writer.drain()

    async def pipe(src: asyncio.StreamReader, dst: asyncio.StreamWriter):
      try:
        while True:
          chunk = await src.read(65536)
          if not chunk:
            break
          dst.write(chunk)
          await dst.drain()
      except (ConnectionError, OSError):
        pass
      finally:
        try:
          dst.write_eof()
        except Exception:
          pass

    await asyncio.gather(pipe(reader, up_writer), pipe(up_reader, writer))
    up_writer.close()

  async def _handle_routes_list(self, writer: asyncio.StreamWriter) -> None:
    routes: dict[str, list[dict]] = {}
    if self._realdata_dir.is_dir():
      for entry in sorted(self._realdata_dir.iterdir()):
        if not entry.is_dir() or "--" not in entry.name:
          continue
        parts = entry.name.rsplit("--", 1)
        if len(parts) != 2 or not parts[1].isdigit():
          continue
        route_name, seg = parts[0], int(parts[1])
        files = {f.name: f.stat().st_size for f in entry.iterdir() if f.is_file()}
        routes.setdefault(route_name, []).append({"segment": seg, "files": files})
    payload = [{"route": r, "segments": sorted(segs, key=lambda x: x["segment"])} for r, segs in sorted(routes.items(), reverse=True)]
    await self._send_json(writer, 200, {"routes": payload})

  async def _handle_route_file(self, path: str, range_header: str | None, writer: asyncio.StreamWriter) -> None:
    # /v1/routes/{route}/{segment}/{filename}
    parts = [urllib.parse.unquote(p) for p in path.split("/")[3:]]
    if len(parts) != 3 or any(".." in p or "/" in p or "\\" in p for p in parts):
      await self._send_json(writer, 400, {"error": "invalid route path"})
      return
    route, segment, filename = parts
    target_path = (self._realdata_dir / f"{route}--{segment}" / filename).resolve()
    try:
      target_path.relative_to(self._realdata_dir.resolve())
    except ValueError:
      await self._send_json(writer, 403, {"error": "forbidden"})
      return
    if not target_path.is_file():
      await self._send_json(writer, 404, {"error": "file not found"})
      return

    total = target_path.stat().st_size
    start, end = 0, total - 1
    status = "200 OK"
    extra_headers = ""
    if range_header and range_header.startswith("bytes="):
      spec = range_header[6:].split(",", 1)[0]
      s_str, e_str = spec.split("-", 1)
      start = int(s_str) if s_str else 0
      end = int(e_str) if e_str else total - 1
      end = min(end, total - 1)
      if start > end or start >= total:
        writer.write(f"HTTP/1.1 416 Range Not Satisfiable\r\nContent-Range: bytes */{total}\r\nConnection: close\r\n\r\n".encode())
        await writer.drain()
        return
      status = "206 Partial Content"
      extra_headers = f"Content-Range: bytes {start}-{end}/{total}\r\n"

    length = (end - start + 1) if total > 0 else 0
    head = (
      f"HTTP/1.1 {status}\r\n"
      f"Content-Type: application/octet-stream\r\n"
      f"Accept-Ranges: bytes\r\n"
      f"Content-Length: {length}\r\n"
      f"{extra_headers}"
      f"Connection: close\r\n\r\n"
    ).encode()
    writer.write(head)
    await writer.drain()

    with open(target_path, "rb") as f:
      f.seek(start)
      remaining = length
      while remaining > 0:
        chunk = f.read(min(131072, remaining))
        if not chunk:
          break
        writer.write(chunk)
        await writer.drain()
        remaining -= len(chunk)

  async def _handle_webrtc_offer(self, body: bytes, writer: asyncio.StreamWriter) -> None:
    def _post():
      req = urllib.request.Request(WEBRTC_LOCAL_URL, data=body, headers={"Content-Type": "application/json"}, method="POST")
      with urllib.request.urlopen(req, timeout=10.0) as resp:
        return resp.status, resp.read()

    try:
      status, data = await asyncio.get_running_loop().run_in_executor(None, _post)
      head = f"HTTP/1.1 {status} OK\r\nContent-Type: application/json\r\nContent-Length: {len(data)}\r\nConnection: close\r\n\r\n".encode()
      writer.write(head + data)
      await writer.drain()
    except Exception as e:
      await self._send_json(writer, 502, {"error": f"webrtcd unavailable: {e}"})

  async def _send_json(self, writer: asyncio.StreamWriter, code: int, body: dict) -> None:
    data = json.dumps(body, separators=(",", ":")).encode("utf-8")
    head = f"HTTP/1.1 {code} OK\r\nContent-Type: application/json\r\nContent-Length: {len(data)}\r\nConnection: close\r\n\r\n".encode()
    writer.write(head + data)
    await writer.drain()
