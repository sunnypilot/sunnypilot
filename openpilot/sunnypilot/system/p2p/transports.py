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


def get_wlan0_raw_ipv4() -> str | None:
  try:
    out = subprocess.run(
      ["ip", "-4", "-o", "addr", "show", "dev", "wlan0"],
      capture_output=True, text=True, timeout=3, check=False,
    ).stdout
    m = re.search(r"\binet\s+(\d+\.\d+\.\d+\.\d+)/", out)
    return m.group(1) if m else None
  except (OSError, subprocess.SubprocessError):
    return None


def get_wlan0_ipv4() -> str | None:
  ip = get_wlan0_raw_ipv4()
  if ip is None or ip == SOFTAP_GATEWAY_IP:
    return None
  return ip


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
    self._conn_name: str | None = None

  def is_ready(self) -> bool:
    try:
      proc = subprocess.run(["nmcli", "-t", "-f", "DEVICE", "dev", "status"], capture_output=True, text=True, timeout=3, check=False)
      return "wlan0" in proc.stdout
    except (OSError, subprocess.SubprocessError):
      return False

  def start(self, session_id: str, ssid: str | None = None, passphrase: str | None = None) -> ActiveTransport:
    self.stop()
    if not ssid or not passphrase:
      raise RuntimeError("Wi-Fi Direct requires phone GO ssid and passphrase")

    self._conn_name = f"sunnylink-p2p-{session_id[:6]}"
    subprocess.run(["nmcli", "con", "delete", self._conn_name], capture_output=True, timeout=5, check=False)

    # Create a connection profile with wifi.hidden=yes so wpa_supplicant actively probe-requests
    # the brand-new P2P GO SSID instead of failing on NetworkManager's stale scan cache.
    add_proc = subprocess.run(
      [
        "nmcli", "con", "add",
        "type", "wifi",
        "ifname", "wlan0",
        "con-name", self._conn_name,
        "ssid", ssid,
        "wifi.hidden", "yes",
        "wifi-sec.key-mgmt", "wpa-psk",
        "wifi-sec.psk", passphrase,
        "autoconnect", "no",
      ],
      capture_output=True, text=True, timeout=8, check=False,
    )
    if add_proc.returncode != 0:
      err = (add_proc.stderr or add_proc.stdout).strip()
      self.stop()
      raise RuntimeError(f"Wi-Fi Direct profile creation failed: {err}")

    last_err = ""
    for _ in range(2):
      proc = subprocess.run(
        ["nmcli", "con", "up", self._conn_name, "ifname", "wlan0"],
        capture_output=True, text=True, timeout=15, check=False,
      )
      if proc.returncode == 0:
        break
      last_err = (proc.stderr or proc.stdout).strip()
      time.sleep(0.5)
    else:
      self.stop()
      raise RuntimeError(f"Wi-Fi Direct join failed: {last_err}")

    ip = None
    for _ in range(20):
      ip = get_wlan0_ipv4()
      if ip and ip.startswith("192.168.49."):
        break
      time.sleep(0.25)
    if not ip:
      self.stop()
      raise RuntimeError("Wi-Fi Direct DHCP did not assign an IP")

    return ActiveTransport(
      kind="wifi_direct",
      bind_host=ip,
      bind_interface=None,
      peer_host=ip,
      ssid=ssid,
      passphrase=passphrase,
    )

  def stop(self) -> None:
    if self._conn_name:
      subprocess.run(["nmcli", "con", "delete", self._conn_name], capture_output=True, timeout=5, check=False)
      self._conn_name = None


class SoftApTransport:
  def __init__(self, wifi_factory):
    self._wifi_factory = wifi_factory
    self._started_by_us = False
    self._proc: subprocess.Popen | None = None

  @staticmethod
  def is_ap_ready(wifi) -> bool:
    return get_wlan0_raw_ipv4() == SOFTAP_GATEWAY_IP

  @staticmethod
  def _read_creds(wifi) -> tuple[str, str]:
    proc_ssid = subprocess.run(
      ["nmcli", "-g", "802-11-wireless.ssid", "con", "show", "Hotspot"],
      capture_output=True, text=True, timeout=3, check=False,
    )
    ssid = proc_ssid.stdout.strip() or getattr(wifi, "tethering_ssid", "") or ""
    proc_psk = subprocess.run(
      ["nmcli", "-s", "-g", "802-11-wireless-security.psk", "con", "show", "Hotspot"],
      capture_output=True, text=True, timeout=3, check=False,
    )
    psk = proc_psk.stdout.strip() or getattr(wifi, "tethering_password", "") or ""
    return ssid, psk

  def begin_start(self) -> tuple[object, bool]:
    wifi = None
    if self.is_ap_ready(wifi):
      return wifi, True
    if self._proc is None or self._proc.poll() is not None:
      self._proc = subprocess.Popen(
        ["nmcli", "con", "up", "Hotspot", "ifname", "wlan0"],
        stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
      )
      self._started_by_us = True
    return wifi, False

  def finish_start(self, wifi) -> ActiveTransport:
    ssid, psk = self._read_creds(wifi)
    return ActiveTransport(
      kind="softap",
      bind_host="0.0.0.0",
      bind_interface=None,
      peer_host=SOFTAP_GATEWAY_IP,
      ssid=ssid,
      passphrase=psk,
    )

  def start(self, session_id: str) -> ActiveTransport:
    wifi, ready = self.begin_start()
    if not ready:
      deadline = time.monotonic() + 20.0
      while not self.is_ap_ready(wifi) and time.monotonic() < deadline:
        time.sleep(0.25)
      if not self.is_ap_ready(wifi):
        raise RuntimeError("SoftAP hotspot did not start")
    return self.finish_start(wifi)

  def stop(self) -> None:
    if self._proc is not None and self._proc.poll() is None:
      self._proc.terminate()
    self._proc = None
    if self._started_by_us:
      self._started_by_us = False
      subprocess.run(["nmcli", "con", "down", "Hotspot"], capture_output=True, timeout=5, check=False)
