import base64
import json
import os
import shutil
import subprocess
import threading
import time
from openpilot.common.swaglog import cloudlog

# --- USER CONFIGURATION ---
HOTSPOT_SSID = "iPhone"          # Exact Wi-Fi name of your iPhone Personal Hotspot
ARTEON_MIN_VOLTAGE = 12.1           # Safe 12V shutdown threshold for VW Arteon (volts)
STORAGE_WARN_PERCENT = 85           # Trigger temp cleanup if /data exceeds this %
# --------------------------

PROFILES_DIR = "/data/car_profiles"
LAST_CAR_PATH = "/data/last_car_fingerprint.txt"

# Binary params saved/restored per car (instant calibration & learned torque)
BINARY_KEYS = [
  "CalibrationParams",
  "LiveTorqueParameters",
]

# Text/toggle params saved/restored per car (excludes OnroadUploads)
PROFILE_KEYS = [
  # Steering, MADS & Blinker Pause
  "Mads",
  "EnforceTorqueControl",
  "CustomTorqueLateral",
  "TorqueLateralAccelFactor",
  "TorqueFriction",
  "LiveTorqueParams",
  "NNLC",
  "CameraOffset",
  "PathOffset",
  "AutoLaneChangeBSMDelay",
  "PauseLateralOnBlinker",
  "BlinkerMinLateralControlSpeed",
  "PostBlinkerDelay",
  # Cruise, ICBM & Speed Limit Assist
  "AlphaLongitudinalEnabled",
  "ExperimentalMode",
  "SpeedLimitControlPolicy",
  "SpeedLimitMode",
  "SpeedLimitOffsetType",
  "SpeedLimitValueOffset",
  "SmartCruiseControlMap",
  "SmartCruiseControlVision",
  "IntelligentCruiseButtonManagement",
  # Model, Display, Audio & Power
  "DrivingModel",
  "LongitudinalPersonality",
  "QuietDrive",
  "MaxTimeOffroad",
  "BrightnessControl",
]


def _connect_hotspot_worker():
  """Waits for CarPlay + iPhone Shortcut to enable hotspot, skipping if on home Wi-Fi."""
  for _ in range(6):
    time.sleep(10)
    try:
      status = subprocess.check_output(
        ["nmcli", "-t", "-f", "TYPE,STATE", "device"], text=True
      )
      if "wifi:connected" in status:
        return
      subprocess.run(
        ["nmcli", "device", "wifi", "rescan"],
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
      )
      time.sleep(2)
      res = subprocess.run(
        ["nmcli", "connection", "up", HOTSPOT_SSID],
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
      )
      if res.returncode == 0:
        cloudlog.info(f"car_swap: connected to hotspot {HOTSPOT_SSID}")
        return
    except Exception:
      pass


def _storage_guard_worker():
  """Cleans stale temp files if /data storage exceeds STORAGE_WARN_PERCENT."""
  try:
    usage = shutil.disk_usage("/data")
    pct = (usage.used / usage.total) * 100
    if pct >= STORAGE_WARN_PERCENT:
      cloudlog.warning(f"car_swap: /data storage at {pct:.1f}%, cleaning temp caches")
      for tmp_dir in ("/data/tmp", "/data/media/0/realdata/boot"):
        if os.path.isdir(tmp_dir):
          for fname in os.listdir(tmp_dir):
            fpath = os.path.join(tmp_dir, fname)
            try:
              if os.path.isfile(fpath) and (time.time() - os.path.getmtime(fpath)) > 7 * 86400:
                os.remove(fpath)
            except OSError:
              pass
  except Exception:
    pass


def _arteon_battery_guard_worker(params, fingerprint):
  """Protects VW Arteon 12V battery by shutting down early if voltage dips while offroad."""
  if "VOLKSWAGEN" not in fingerprint.upper() and "ARTEON" not in fingerprint.upper():
    return
  while True:
    time.sleep(120)
    try:
      # Only act when parked/offroad
      if params.get_bool("IsOnroad"):
        continue
      voltage_str = params.get("LastBatteryVoltage", encoding="utf8")
      if voltage_str:
        voltage = float(voltage_str)
        if 5.0 < voltage < ARTEON_MIN_VOLTAGE:
          cloudlog.warning(f"car_swap: Arteon 12V low ({voltage:.2f}V), shutting down to protect battery")
          params.put_bool("DoShutdown", True)
          return
    except Exception:
      pass


def _save_profile(params, car_name):
  """Backs up existing profile (.bak) and saves current car settings + calibration."""
  os.makedirs(PROFILES_DIR, exist_ok=True)
  profile_path = os.path.join(PROFILES_DIR, f"{car_name}.json")

  if os.path.exists(profile_path):
    try:
      shutil.copy2(profile_path, f"{profile_path}.bak")
    except OSError:
      pass

  data = {"text": {}, "binary": {}}
  for key in PROFILE_KEYS:
    try:
      val = params.get(key, encoding="utf8")
      if val is not None:
        data["text"][key] = val
    except Exception:
      pass

  for key in BINARY_KEYS:
    try:
      raw = params.get(key)
      if raw is not None:
        data["binary"][key] = base64.b64encode(raw).decode("ascii")
    except Exception:
      pass

  try:
    with open(profile_path, "w") as f:
      json.dump(data, f, indent=2)
  except OSError:
    pass


def _restore_profile(params, car_name):
  """Restores saved settings + calibration for the new car, or resets calibration if first time."""
  profile_path = os.path.join(PROFILES_DIR, f"{car_name}.json")
  if not os.path.exists(profile_path):
    # First time ever seeing this car: reset calibration so it calibrates fresh
    for key in BINARY_KEYS:
      try:
        params.remove(key)
      except Exception:
        pass
    return

  try:
    with open(profile_path, "r") as f:
      data = json.load(f)

    for key, val in data.get("text", {}).items():
      try:
        params.put(key, val)
      except Exception:
        pass

    restored_cal = False
    for key, b64_val in data.get("binary", {}).items():
      try:
        params.put(key, base64.b64decode(b64_val))
        if key == "CalibrationParams":
          restored_cal = True
      except Exception:
        pass

    if not restored_cal:
      params.remove("CalibrationParams")
  except Exception:
    pass


def run_car_swap_hook(params, fingerprint):
  """Main entry point called once from selfdrive/car/card.py after fingerprinting."""
  # Start background helpers (non-blocking)
  threading.Thread(target=_connect_hotspot_worker, daemon=True).start()
  threading.Thread(target=_storage_guard_worker, daemon=True).start()

  if not fingerprint or fingerprint == "mock":
    return

  threading.Thread(
    target=_arteon_battery_guard_worker, args=(params, fingerprint), daemon=True
  ).start()

  last_car = ""
  if os.path.exists(LAST_CAR_PATH):
    try:
      with open(LAST_CAR_PATH, "r") as f:
        last_car = f.read().strip()
    except OSError:
      pass

  swapped = False
  if last_car and last_car != fingerprint:
    cloudlog.warning(f"car_swap: detected {last_car} -> {fingerprint}, swapping profiles & rebooting")
    _save_profile(params, last_car)
    _restore_profile(params, fingerprint)
    swapped = True

  if last_car != fingerprint:
    try:
      with open(LAST_CAR_PATH, "w") as f:
        f.write(fingerprint)
      if swapped:
        params.put_bool("DoReboot", True)
    except OSError:
      pass
