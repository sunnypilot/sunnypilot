"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import base64
import secrets
import subprocess
import time
from dataclasses import dataclass

from openpilot.sunnypilot.system.p2p.nan_client import NanClient

P2P_DIRECT_IP = "192.168.49.1"
SOFTAP_GATEWAY_IP = "192.168.43.1"


@dataclass
class ActiveTransport:
  kind: str
  bind_host: str
  bind_interface: str | None
  peer_host: str
  service_name: str | None = None
  pmk_b64: str | None = None
  ssid: str | None = None
  passphrase: str | None = None


class WifiAwareTransport:
  def __init__(self, nan_client: NanClient | None = None):
    self._nan = nan_client or NanClient()

  def is_ready(self) -> bool:
    resp = self._nan.probe()
    return bool(resp.get("ok") and resp.get("nan_ready"))

  def start(self, session_id: str) -> ActiveTransport:
    service_name = f"sunnylink-p2p-{session_id[:8]}"
    pmk_b64 = base64.urlsafe_b64encode(secrets.token_bytes(32)).decode("ascii").rstrip("=")
    resp = self._nan.start_publish(service_name, pmk_b64)
    if not resp.get("ok") or not resp.get("ipv6"):
      raise RuntimeError(resp.get("error") or "Wi-Fi Aware publish failed")
    ndi = resp.get("ndi", "nan_data0")
    ipv6 = resp["ipv6"]
    return ActiveTransport(
      kind="wifi_aware",
      bind_host=f"{ipv6}%{ndi}",
      bind_interface=ndi,
      peer_host=ipv6,
      service_name=service_name,
      pmk_b64=pmk_b64,
    )

  def stop(self) -> None:
    self._nan.stop_publish()


class WifiDirectTransport:
  def __init__(self):
    self._iface: str | None = None
    self._dnsmasq: subprocess.Popen | None = None

  def _wpa(self, *args: str) -> str:
    proc = subprocess.run(["wpa_cli", "-i", "wlan0", *args], capture_output=True, text=True, timeout=5, check=False)
    return proc.stdout.strip()

  def is_ready(self) -> bool:
    try:
      out = self._wpa("PING")
      return "PONG" in out
    except (OSError, subprocess.SubprocessError):
      return False

  def start(self, session_id: str) -> ActiveTransport:
    self.stop()
    self._wpa("p2p_group_add")
    iface = None
    for _ in range(25):
      out = subprocess.run(["ip", "-o", "link", "show"], capture_output=True, text=True, timeout=3, check=False).stdout
      for line in out.splitlines():
        parts = line.split(": ")
        if len(parts) >= 2 and parts[1].startswith("p2p-wlan0-"):
          iface = parts[1].split("@")[0]
          break
      if iface:
        break
      time.sleep(0.15)
    if not iface:
      raise RuntimeError("Wi-Fi Direct GO interface did not appear")

    self._iface = iface
    status_out = subprocess.run(["wpa_cli", "-i", iface, "STATUS"], capture_output=True, text=True, timeout=5, check=False).stdout
    kv = dict(line.split("=", 1) for line in status_out.splitlines() if "=" in line)
    ssid = kv.get("ssid", f"DIRECT-{session_id[:6]}")
    passphrase = subprocess.run(["wpa_cli", "-i", iface, "p2p_get_passphrase"], capture_output=True, text=True, timeout=5, check=False).stdout.strip()
    if not passphrase or passphrase == "FAIL":
      passphrase = secrets.token_urlsafe(12)
      subprocess.run(["wpa_cli", "-i", iface, "set_network", "0", "psk", f'"{passphrase}"'], capture_output=True, text=True, timeout=5, check=False)

    subprocess.run(["sudo", "ip", "addr", "replace", f"{P2P_DIRECT_IP}/24", "dev", iface], check=False, timeout=5)
    subprocess.run(["sudo", "ip", "link", "set", iface, "up"], check=False, timeout=5)
    self._dnsmasq = subprocess.Popen(
      [
        "sudo", "dnsmasq", "--no-daemon", "--bind-interfaces",
        f"--interface={iface}", "--port=0",
        "--dhcp-range=192.168.49.10,192.168.49.50,12h",
      ],
      stdout=subprocess.DEVNULL,
      stderr=subprocess.DEVNULL,
    )
    return ActiveTransport(
      kind="wifi_direct",
      bind_host=P2P_DIRECT_IP,
      bind_interface=iface,
      peer_host=P2P_DIRECT_IP,
      ssid=ssid,
      passphrase=passphrase,
    )

  def stop(self) -> None:
    if self._dnsmasq is not None:
      self._dnsmasq.terminate()
      try:
        self._dnsmasq.wait(timeout=2)
      except subprocess.TimeoutExpired:
        self._dnsmasq.kill()
      self._dnsmasq = None
    if self._iface:
      self._wpa("p2p_group_remove", self._iface)
      self._iface = None


class SoftApTransport:
  def __init__(self, wifi_factory):
    self._wifi_factory = wifi_factory
    self._started_by_us = False

  def start(self, session_id: str) -> ActiveTransport:
    wifi = self._wifi_factory()
    if not wifi.is_tethering_active():
      wifi.set_tethering_active(True)
      self._started_by_us = True
      deadline = time.monotonic() + 20.0
      while not wifi.is_tethering_active() and time.monotonic() < deadline:
        time.sleep(0.25)
      if not wifi.is_tethering_active():
        raise RuntimeError("SoftAP hotspot did not start")
    return ActiveTransport(
      kind="softap",
      bind_host="0.0.0.0",
      bind_interface=None,
      peer_host=SOFTAP_GATEWAY_IP,
      ssid=wifi.tethering_ssid,
      passphrase=wifi.tethering_password,
    )

  def stop(self) -> None:
    if self._started_by_us:
      try:
        self._wifi_factory().set_tethering_active(False)
      except Exception:
        pass
      self._started_by_us = False
