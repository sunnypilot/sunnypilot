import os
import shutil
import subprocess
import time
import raylib_nb as rl
from openpilot.common.params import Params


class WelcomeOverlay:
  def __init__(self, duration: float = 6.0):
    self.duration = duration
    self.start_time = time.monotonic()
    self.dismissed = False
    self.data = self._collect_health_report()

  def _collect_health_report(self) -> dict:
    """Runs once at boot so it never slows down the 60fps UI loop."""
    params = Params()

    # 1. Friendly car name from your car_swap.py fingerprint file
    raw_car = ""
    if os.path.exists("/data/last_car_fingerprint.txt"):
      try:
        with open("/data/last_car_fingerprint.txt", "r") as f:
          raw_car = f.read().strip()
      except OSError:
        pass

    upper = raw_car.upper()
    if "ARTEON" in upper or "VOLKSWAGEN" in upper:
      car_label = "2019 VW Arteon"
      accent = rl.Color(56, 189, 248, 255)   # Sky Blue
    elif "EV9" in upper or "KIA" in upper:
      car_label = "2025 Kia EV9"
      accent = rl.Color(52, 211, 153, 255)   # Emerald Green
    else:
      car_label = raw_car if raw_car else "Detecting Vehicle..."
      accent = rl.Color(168, 85, 247, 255)   # Purple

    # 2. 12V Battery Voltage
    volt_text = "Reading..."
    volt_color = rl.Color(156, 163, 175, 255)
    try:
      v_str = params.get("LastBatteryVoltage", encoding="utf8")
      if v_str:
        v = float(v_str)
        if v >= 12.4:
          volt_text = f"{v:.2f}V  (Healthy)"
          volt_color = rl.Color(74, 222, 128, 255)
        elif v >= 12.1:
          volt_text = f"{v:.2f}V  (Fair)"
          volt_color = rl.Color(250, 204, 21, 255)
        else:
          volt_text = f"{v:.2f}V  (Low)"
          volt_color = rl.Color(248, 113, 113, 255)
    except Exception:
      pass

    # 3. Calibration Status
    cal_text = "Ready (Saved Profile)" if params.get("CalibrationParams") else "Needs Calibration"
    cal_color = rl.Color(74, 222, 128, 255) if params.get("CalibrationParams") else rl.Color(250, 204, 21, 255)

    # 4. Storage Usage
    storage_text = "OK"
    try:
      usage = shutil.disk_usage("/data")
      pct = (usage.used / usage.total) * 100
      storage_text = f"{pct:.0f}% Used ({usage.free / (1024**3):.0f} GB free)"
    except Exception:
      pass

    # 5. Active Wi-Fi / Hotspot
    wifi_text = "Connecting..."
    try:
      out = subprocess.check_output(["nmcli", "-t", "-f", "ACTIVE,SSID", "dev", "wifi"], text=True, timeout=1)
      active = [line.split(":", 1)[1] for line in out.splitlines() if line.startswith("yes:")]
      if active:
        wifi_text = active[0]
    except Exception:
      pass

    return {
      "car": car_label,
      "accent": accent,
      "voltage": (volt_text, volt_color),
      "calibration": (cal_text, cal_color),
      "storage": storage_text,
      "wifi": wifi_text,
    }

  def render(self, rect: rl.Rectangle) -> None:
    if self.dismissed:
      return
      
  try:
    elapsed = time.monotonic() - self.start_time
    if elapsed >= self.duration or rl.is_mouse_button_pressed(rl.MouseButton.MOUSE_BUTTON_LEFT):
      self.dismissed = True
      return

    
      x, y, w, h = int(rect.x), int(rect.y), int(rect.width), int(rect.height)

      # Full-screen dark background
      rl.draw_rectangle(x, y, w, h, rl.Color(12, 14, 18, 245))

      # Top accent bar & car title
      accent = self.data["accent"]
      rl.draw_rectangle(x, y, w, 6, accent)
      rl.draw_text("WELCOME BACK", x + 28, y + 24, 18, rl.Color(156, 163, 175, 255))
      rl.draw_text(self.data["car"], x + 28, y + 48, 34, rl.WHITE)

      # Health report rows
      row_y = y + 102
      line_h = 30
      volt_text, volt_color = self.data["voltage"]
      cal_text, cal_color = self.data["calibration"]

      rows = [
        ("12V Battery:", volt_text, volt_color),
        ("Calibration:", cal_text, cal_color),
        ("Storage:", self.data["storage"], rl.Color(229, 231, 235, 255)),
        ("Network:", self.data["wifi"], rl.Color(229, 231, 235, 255)),
      ]

      for label, val, color in rows:
        rl.draw_text(label, x + 28, row_y, 20, rl.Color(156, 163, 175, 255))
        rl.draw_text(val, x + 175, row_y, 20, color)
        row_y += line_h

      # Bottom 6-second countdown progress bar
      remaining_ratio = max(0.0, 1.0 - (elapsed / self.duration))
      bar_h = 6
      rl.draw_rectangle(x, y + h - bar_h, w, bar_h, rl.Color(38, 42, 52, 255))
      rl.draw_rectangle(x, y + h - bar_h, int(w * remaining_ratio), bar_h, accent)
    except Exception:
      # Never block or crash the main UI if anything fails
      self.dismissed = True
