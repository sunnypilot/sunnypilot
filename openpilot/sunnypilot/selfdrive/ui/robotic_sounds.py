"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import os
import random
import time
import wave

import numpy as np

from openpilot.cereal import log
from openpilot.common.basedir import BASEDIR
from openpilot.common.swaglog import cloudlog

AudibleAlert = log.SelfdriveState.AudibleAlert

ROBOTIC_SOUNDS_DIR = os.path.join(BASEDIR, "openpilot/sunnypilot/selfdrive/assets/sounds/robotic")
VARIANTS_PER_SOUND = 4

# Custom reactive robotic chirp (non-overlapping with AudibleAlert / AudibleAlertSP enums)
CHIRP_BOOKMARK = 1005
REACTIVE_CHIRP_IDS = {CHIRP_BOOKMARK}

SET_SPEED_NA = 255
CHIRP_COOLDOWN = 0.6

ROBOTIC_SOUND_BASES: dict[int, str] = {
  AudibleAlert.engage: "engage",
  AudibleAlert.disengage: "disengage",
  AudibleAlert.refuse: "refuse",
  AudibleAlert.prompt: "prompt",
  AudibleAlert.promptRepeat: "prompt_repeat",
  AudibleAlert.promptDistracted: "prompt_distracted",
  AudibleAlert.preAlert: "pre_alert",
  AudibleAlert.warningSoft: "warning_soft",
  AudibleAlert.warningImmediateSystem: "warning_immediate_system",
  AudibleAlert.warningImmediateUser: "warning_immediate_user",
  CHIRP_BOOKMARK: "chirp_bookmark",
}

ROBOTIC_SOUND_FILES: dict[int, tuple[str, ...]] = {
  alert_id: tuple(f"{base}_{i}.wav" for i in range(1, VARIANTS_PER_SOUND + 1))
  for alert_id, base in ROBOTIC_SOUND_BASES.items()
}

SEVERITY: dict[int, str] = {
  AudibleAlert.engage: "happy",
  AudibleAlert.disengage: "sad",
  AudibleAlert.refuse: "deny",
  AudibleAlert.prompt: "alert",
  AudibleAlert.promptRepeat: "alert",
  AudibleAlert.promptDistracted: "alert",
  AudibleAlert.preAlert: "alert",
  AudibleAlert.warningSoft: "critical",
  AudibleAlert.warningImmediateSystem: "critical",
  AudibleAlert.warningImmediateUser: "critical",
  CHIRP_BOOKMARK: "happy",
}

# Fallback contours per severity, used only when a WAV cannot be loaded
FALLBACK_CONTOURS = {
  "happy": ((620.0, 980.0, 0.09), (900.0, 1350.0, 0.13)),
  "sad": ((900.0, 600.0, 0.12), (620.0, 420.0, 0.18)),
  "deny": ((420.0, 300.0, 0.12), (380.0, 260.0, 0.15)),
  "alert": ((780.0, 1050.0, 0.10), (1050.0, 820.0, 0.14)),
  "critical": ((1300.0, 1500.0, 0.08), (1300.0, 1500.0, 0.08), (1500.0, 1250.0, 0.12)),
}


def build_fallback(samples_per_note: float, severity: str, sr: int) -> np.ndarray:
  contour = FALLBACK_CONTOURS[severity]
  parts: list[np.ndarray] = []
  for f_start, f_end, duration in contour:
    n = max(1, int(duration * sr))
    t = np.arange(n, dtype=np.float32) / sr
    glide = t / duration
    freq = f_start + (f_end - f_start) * (glide * glide * (3.0 - 2.0 * glide))
    phase = 2.0 * np.pi * np.cumsum(freq) / sr
    note = 0.7 * np.sin(phase) + 0.22 * np.sin(2.0 * phase) + 0.08 * np.sin(3.0 * phase)
    attack = max(1, int(0.008 * sr))
    release = max(1, int(min(0.030, duration * 0.35) * sr))
    env = np.ones(n, dtype=np.float32)
    env[:attack] = np.linspace(0.0, 1.0, attack)
    env[-release:] = np.linspace(1.0, 0.0, release)
    parts.append(np.tanh(note * env * 1.2).astype(np.float32))
    parts.append(np.zeros(int(0.018 * sr), dtype=np.float32))
  return np.concatenate(parts[:-1]) * samples_per_note


class RoboticSoundPack:
  """Loads the robotic voice variant sets and hands Soundd one buffer per alert start."""

  def __init__(self, params, sample_rate: int = 48000):
    self._params = params
    self._sample_rate = sample_rate
    self._rng = random.Random()
    self.enabled: bool = self._params.get_bool("MiciRoboticUI")
    self.sounds: dict[int, np.ndarray] = {}
    self._variants: dict[int, list[np.ndarray]] = {}
    self._last_index: dict[int, int] = {}
    self._current_id: int = AudibleAlert.none
    self._current_buffer: np.ndarray | None = None
    self._fallbacks = {severity: build_fallback(0.9, severity, sample_rate) for severity in FALLBACK_CONTOURS}
    self._last_chirp_time: float = 0.0

  def _read_wav(self, path: str) -> np.ndarray | None:
    try:
      with wave.open(path, "r") as wavefile:
        if (
          wavefile.getnchannels() != 1
          or wavefile.getsampwidth() != 2
          or wavefile.getframerate() != self._sample_rate
        ):
          return None
        length = wavefile.getnframes()
        if length <= 0:
          return None
        return np.frombuffer(wavefile.readframes(length), dtype=np.int16).astype(np.float32) / (2**16 / 2)
    except Exception:
      return None

  def load(self) -> None:
    self._variants = {}
    self.sounds = {}
    self._last_index = {}
    for alert_id, filenames in ROBOTIC_SOUND_FILES.items():
      loaded: list[np.ndarray] = []
      missing = 0
      for filename in filenames:
        buffer = self._read_wav(os.path.join(ROBOTIC_SOUNDS_DIR, filename))
        if buffer is None:
          missing += 1
        else:
          loaded.append(buffer)
      if missing:
        cloudlog.warning(f"Robotic sound unavailable ({missing}/{len(filenames)} variants of {ROBOTIC_SOUND_BASES[alert_id]}), using procedural fallback")
      if not loaded:
        loaded = [self._fallbacks[SEVERITY[alert_id]]]
      self._variants[alert_id] = loaded
      self.sounds[alert_id] = loaded[0]

  def refresh_param(self) -> bool:
    """Refresh MiciRoboticUI param; returns True if the enabled state changed."""
    new_val = self._params.get_bool("MiciRoboticUI")
    changed = new_val != self.enabled
    self.enabled = new_val
    if changed:
      cloudlog.info(f"RoboticSoundPack enabled={self.enabled}")
    return changed

  def _pitch_vary(self, buffer: np.ndarray) -> np.ndarray:
    ratio = 1.0 + self._rng.uniform(-0.015, 0.015)
    n = max(1, int(len(buffer) / ratio))
    return np.interp(np.linspace(0.0, len(buffer) - 1.0, n), np.arange(len(buffer)), buffer).astype(np.float32)

  def start_alert(self, alert_id: int) -> None:
    """Pick a fresh variant for a newly started alert so repeats never sound identical."""
    self._current_id = alert_id
    self._current_buffer = None
    if alert_id == AudibleAlert.none or not self.enabled:
      return
    variants = self._variants.get(alert_id)
    if not variants:
      return
    index = self._rng.randrange(len(variants))
    if len(variants) > 1 and index == self._last_index.get(alert_id, -1):
      index = (index + 1) % len(variants)
    self._last_index[alert_id] = index
    self._current_buffer = self._pitch_vary(variants[index])

  def get_buffer(self, alert_id: int, default_sounds: dict[int, np.ndarray]) -> np.ndarray | None:
    fallback = default_sounds.get(alert_id)
    if not self.enabled:
      return fallback
    if alert_id == self._current_id and self._current_buffer is not None:
      return self._current_buffer
    return self.sounds.get(alert_id, fallback)

  def detect_reactive_chirp(self, sm, now: float | None = None) -> int | None:
    """Fire the pet chirp on a bookmark, and nothing for routine driving events."""
    if not self.enabled:
      return None

    t = time.monotonic() if now is None else now
    if t - self._last_chirp_time < CHIRP_COOLDOWN:
      return None

    if sm.updated.get("userBookmark") or sm.updated.get("bookmarkButton"):
      self._last_chirp_time = t
      return CHIRP_BOOKMARK
    return None
