"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import os
import re
import secrets
import subprocess
import time
from dataclasses import dataclass

P2P_DIRECT_IP = "192.168.49.1"
SOFTAP_GATEWAY_IP = "192.168.43.1"
DNSMASQ_PID_FILE = "/tmp/sunnylink-p2p-dnsmasq.pid"


@dataclass
class ActiveTransport:
  kind: str
  bind_host: str
  bind_interface: str | None
  peer_host: str
  ssid: str | None = None
  passphrase: str | None = None


def get_wlan0_ipv4() -> str | None:
  try:
    from openpilot.common.hardware.comma.hardware import wpa_supplicant_cmd
    status = wpa_supplicant_cmd("STATUS")
    if status.get("wpa_state") != "COMPLETED" or status.get("mode") == "AP":
      return None
  except (OSError, ImportError):
    return None

  try:
    out = subprocess.run(
      ["ip", "-4", "-o", "addr", "show", "dev", "wlan0"],
      capture_output=True, text=True, timeout=3, check=False,
    ).stdout
    m = re.search(r"\binet\s+(\d+\.\d+\.\d+\.\d+)/", out)
    return m.group(1) if m else None
  except (OSError, subprocess.SubprocessError):
    return None


def _list_p2p_go_interfaces() -> list[str]:
  try:
    out = subprocess.run(["ip", "-o", "link", "show"], capture_output=True, text=True, timeout=3, check=False).stdout
  except (OSError, subprocess.SubprocessError):
    return []
  ifaces = []
  for line in out.splitlines():
    parts = line.split(": ")
    if len(parts) >= 2 and parts[1].startswith("p2p-wlan0-"):
      ifaces.append(parts[1].split("@")[0])
  return ifaces


def _cleanup_p2p_interface(iface: str) -> None:
  subprocess.run(["sudo", "wpa_cli", "-i", iface, "p2p_group_remove", iface], capture_output=True, timeout=5, check=False)
  subprocess.run(["sudo", "iw", "dev", iface, "del"], capture_output=True, timeout=5, check=False)


class LanWifiTransport:
  def is_ready(self) -> bool:
    return get_wlan0_ipv4() is not None

  def start(self, session_id: str) -> ActiveTransport:
    ip = get_wlan0_ipv4()
    if not ip:
      raise RuntimeError("wlan0 has no active LAN IPv4 address")
    return ActiveTransport(
      kind="lan_wifi",
      bind_host=ip,
      bind_interface=None,
      peer_host=ip,
    )

  def stop(self) -> None:
    pass


class WifiDirectTransport:
  def __init__(self):
    self._iface: str | None = None
    self._dnsmasq: subprocess.Popen | None = None

  def _wpa(self, *args: str) -> str:
    proc = subprocess.run(["wpa_cli", "-i", "wlan0", *args], capture_output=True, text=True, timeout=5, check=False)
    return proc.stdout.strip()

  def is_ready(self) -> bool:
    try:
      return "PONG" in self._wpa("PING")
    except (OSError, subprocess.SubprocessError):
      return False

  def start(self, session_id: str) -> ActiveTransport:
    self.stop()
    for stale in _list_p2p_go_interfaces():
      _cleanup_p2p_interface(stale)

    self._wpa("p2p_group_add")
    iface = None
    for _ in range(25):
      found = _list_p2p_go_interfaces()
      if found:
        iface = found[0]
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
        f"--interface={iface}", "--port=0", "--no-resolv", "--no-hosts",
        f"--pid-file={DNSMASQ_PID_FILE}",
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
    if os.path.exists(DNSMASQ_PID_FILE):
      try:
        with open(DNSMASQ_PID_FILE) as f:
          pid = f.read().strip()
        if pid:
          subprocess.run(["sudo", "kill", pid], capture_output=True, timeout=3, check=False)
      except OSError:
        pass
    if self._dnsmasq is not None:
      try:
        self._dnsmasq.wait(timeout=1)
      except subprocess.TimeoutExpired:
        pass
      self._dnsmasq = None
    if self._iface:
      _cleanup_p2p_interface(self._iface)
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
