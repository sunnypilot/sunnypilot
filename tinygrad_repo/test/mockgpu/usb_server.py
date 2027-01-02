# Serve test/mockgpu's usb gpu to a program that runs its real usb path (DEV=USB+AMD) through libusb_mock.c. 
import os, sys, socket, struct, subprocess, tempfile, threading, time, traceback, pathlib
from typing import Callable
if sys.platform == "darwin":
  from tinygrad.runtime.autogen import libc
  def _memfd_create(name, flags):
    fd, path = tempfile.mkstemp()
    os.unlink(path)
    return fd
  libc.memfd_create = _memfd_create
from test.mockgpu.am.amdriver import AMUSBDriver
from test.mockgpu.usb import MockUSB3

CTRL_OUT, CTRL_IN, BULK_OUT, BULK_IN, PROGRESS = range(1, 6)
LIBUSB_ERROR_IO = -1
CHUNK_FENCE = 0xA800 # usb.py's usb_fence in the controller's memory
STUCK_GPU_SECONDS = 600

class ThreadedDriver(AMUSBDriver): # a copy kernel can spin on a chunk the host has yet to send, so the gpu can't run inside the host's call
  def __init__(self):
    super().__init__()
    self.kick, self.running, self.failed = threading.Event(), False, False
    threading.Thread(target=self._run, daemon=True).start()
  @property
  def busy(self) -> bool: return (self.kick.is_set() or self.running) and not self.failed
  def _emulate_execute(self): self.kick.set()
  def _run(self):
    while not self.failed and self.kick.wait():
      self.running = True
      self.kick.clear()
      try: super()._emulate_execute()
      except Exception:
        traceback.print_exc()
        self.failed = True
      self.running = False

class ThreadedUSB3(MockUSB3): # the host gives up on a gpu that is slow to answer: a read waits for the emulator instead
  sent_chunks = 0
  def _wait_while_busy(self, unfinished:Callable[[], bool]=lambda: True):
    deadline = time.monotonic() + STUCK_GPU_SECONDS
    while self.state.driver.busy and unfinished():
      if time.monotonic() > deadline: raise RuntimeError("the emulated gpu is stuck")
      time.sleep(0.0001)
    if self.state.driver.failed: raise RuntimeError("the emulated gpu failed")
  def _wait_chunks(self):
    self._wait_while_busy(lambda: self.state._xram_read(CHUNK_FENCE, 1)[0] != self.sent_chunks & 0xFF)
  def control_write(self, request:int, value:int=0, index:int=0, data:bytes=b'', timeout:int=1000):
    if request == 0xE5 and value == CHUNK_FENCE: self.sent_chunks = 0
    if request == 0xF0 and index != 1 and not value & 0x40: self._wait_while_busy()
    super().control_write(request, value, index, data, timeout)
  def control_read(self, request:int, length:int, value:int=0, index:int=0, timeout:int=1000) -> memoryview:
    if request == 0xE4 and value == CHUNK_FENCE: self._wait_chunks()
    return super().control_read(request, length, value, index, timeout)
  def bulk_write(self, data:bytes, timeout:int=1000):
    if self._bulk_write_op is not None and self._bulk_write_op[0] == "sram_write" and data[-1] == 0x51: # usb_sentinel
      self.sent_chunks = int.from_bytes(data[-4:-1], "little") + 1
    super().bulk_write(data, timeout)
  def bulk_read(self, length:int, timeout:int=1000) -> memoryview:
    if self._bulk_read_op is not None and self._bulk_read_op[0] == "sram_read":
      self.sent_chunks += 1
      self._wait_chunks()
    return super().bulk_read(length, timeout)

def build(out:pathlib.Path) -> pathlib.Path:
  lib = out / ("libusb_mock.dylib" if sys.platform == "darwin" else "libusb_mock.so")
  subprocess.check_call([os.getenv("CC", "cc"), "-shared", "-fPIC", "-O2", "-o", str(lib), str(pathlib.Path(__file__).with_name("libusb_mock.c"))])
  return lib

def recv(conn:socket.socket, n:int) -> bytes|None:
  buf = bytearray()
  while len(buf) < n:
    if not (b:=conn.recv(n - len(buf))): return None
    buf += b
  return bytes(buf)

def serve(conn:socket.socket, driver:ThreadedDriver, usb:ThreadedUSB3):
  while (hdr:=recv(conn, 10)) is not None:
    op, req, value, index, n = struct.unpack("<BBHHI", hdr)
    data, out = (recv(conn, n) or b"") if op in (CTRL_OUT, BULK_OUT) else b"", b""
    try:
      if driver.failed: raise RuntimeError("the emulated gpu failed")
      if op in (CTRL_IN, BULK_IN, PROGRESS): driver.progress()
      if op == CTRL_OUT: usb.control_write(req, value, index, data)
      elif op == CTRL_IN: out = bytes(usb.control_read(req, n, value, index))
      elif op == BULK_OUT: usb.bulk_write(data)
      elif op == BULK_IN: out = bytes(usb.bulk_read(n))
      elif op != PROGRESS: raise ValueError(f"unknown op {op}")
      rc = len(out) if op in (CTRL_IN, BULK_IN) else n
    except Exception:
      traceback.print_exc()
      out, rc = b"", LIBUSB_ERROR_IO
    conn.sendall(struct.pack("<i", rc) + out)

def main(cmd:list[str]) -> int:
  with tempfile.TemporaryDirectory() as tmp:
    lib, path = build(pathlib.Path(tmp)), os.path.join(tmp, "usb.sock")
    driver, usb = ThreadedDriver(), ThreadedUSB3()
    srv = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
    srv.bind(path)
    srv.listen(1)
    srv.settimeout(0.5)
    env = {k: v for k, v in os.environ.items() if k != "PYTHONPATH"} | {"LIBUSB_PATH": str(lib), "MOCKUSB_SOCKET": path}
    child = subprocess.Popen(cmd, env=env)
    while child.poll() is None:
      try: conn, _ = srv.accept()
      except socket.timeout: continue
      conn.settimeout(None)
      with conn: serve(conn, driver, usb)
    return child.wait() or int(driver.failed)

if __name__ == "__main__":
  if len(sys.argv) < 2: sys.exit("usage: usb_server.py COMMAND...")
  sys.exit(main(sys.argv[1:]))
