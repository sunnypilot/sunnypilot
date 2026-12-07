#!/usr/bin/env python3
"""Generate the mici robotic voice: formant-synthesised syllables, four variants per event.

Run after changing any event plan or voice parameter:
  python3 openpilot/sunnypilot/selfdrive/assets/sounds/robotic/generate_robotic_sounds.py
"""
import random
import wave
from pathlib import Path

import numpy as np

SAMPLE_RATE = 48000
N_VARIANTS = 4
PEAK = 0.891  # -1 dBFS
MAX_DURATION_S = 0.7
OUT_DIR = Path(__file__).resolve().parent

# (base name, syllables) — syllable: (vowel, duration, f0 start, f0 end, vibrato Hz, vibrato depth)
EVENTS: list[tuple[str, list[tuple[str, float, float, float, float, float]]]] = [
  ("engage", [("e", 0.085, 560, 720, 0.0, 0.0), ("i", 0.075, 720, 900, 0.0, 0.0),
              ("i", 0.160, 900, 1180, 24.0, 0.030)]),
  ("disengage", [("o", 0.110, 820, 620, 0.0, 0.0), ("u", 0.200, 600, 400, 14.0, 0.020)]),
  ("refuse", [("u", 0.100, 430, 330, 0.0, 0.0), ("u", 0.160, 360, 250, 0.0, 0.0)]),
  ("prompt", [("e", 0.100, 700, 920, 0.0, 0.0), ("a", 0.130, 920, 720, 18.0, 0.020)]),
  ("prompt_repeat", [("e", 0.085, 760, 980, 0.0, 0.0), ("a", 0.100, 980, 820, 0.0, 0.0),
                     ("a", 0.120, 900, 740, 16.0, 0.020)]),
  ("prompt_distracted", [("i", 0.090, 860, 1060, 0.0, 0.0), ("e", 0.130, 1060, 880, 12.0, 0.015)]),
  ("pre_alert", [("o", 0.170, 640, 900, 20.0, 0.020)]),
  ("warning_soft", [("a", 0.085, 900, 1120, 0.0, 0.0), ("a", 0.085, 900, 1120, 0.0, 0.0),
                    ("o", 0.140, 1080, 800, 14.0, 0.020)]),
  ("warning_immediate_system", [("a", 0.075, 1050, 1240, 0.0, 0.0), ("a", 0.075, 1050, 1240, 0.0, 0.0),
                                ("e", 0.150, 1240, 1520, 22.0, 0.025)]),
  ("warning_immediate_user", [("a", 0.070, 1120, 1320, 0.0, 0.0), ("a", 0.070, 1120, 1320, 0.0, 0.0),
                              ("a", 0.070, 1120, 1320, 0.0, 0.0), ("i", 0.140, 1350, 1600, 26.0, 0.030)]),
  ("chirp_bookmark", [("i", 0.070, 940, 1220, 0.0, 0.0), ("i", 0.070, 1180, 1520, 0.0, 0.0),
                      ("e", 0.110, 1520, 1280, 18.0, 0.020)]),
]

# (F, bandwidth, amplitude) — classic sung-vowel formant tables
VOWELS = {
  "a": ((800.0, 90.0, 1.00), (1200.0, 100.0, 0.70), (2500.0, 140.0, 0.35), (3500.0, 200.0, 0.15)),
  "e": ((500.0, 80.0, 1.00), (1900.0, 100.0, 0.65), (2500.0, 130.0, 0.35), (3500.0, 200.0, 0.15)),
  "i": ((300.0, 60.0, 1.00), (2300.0, 110.0, 0.55), (3000.0, 140.0, 0.30), (3600.0, 200.0, 0.12)),
  "o": ((500.0, 80.0, 1.00), (900.0, 90.0, 0.75), (2400.0, 140.0, 0.25), (3400.0, 200.0, 0.10)),
  "u": ((320.0, 60.0, 1.00), (800.0, 80.0, 0.60), (2300.0, 140.0, 0.18), (3400.0, 200.0, 0.08)),
}


def _formant_gain(freqs: np.ndarray, vowel: str, scale: float) -> np.ndarray:
  gain = np.zeros_like(freqs)
  for center, bandwidth, amp in VOWELS[vowel]:
    gain += amp / (1.0 + ((freqs - center * scale) / (bandwidth * 0.5)) ** 2)
  return gain


def _noise_burst(n: int, gen: np.random.Generator, gain: float) -> np.ndarray:
  noise = gen.standard_normal(n)
  spec = np.fft.rfft(noise)
  freqs = np.fft.rfftfreq(n, 1.0 / SAMPLE_RATE)
  spec *= ((freqs > 1500.0) & (freqs < 6500.0)) * 0.35
  shaped = np.fft.irfft(spec, n)
  return shaped * np.exp(-np.arange(n) / (0.006 * SAMPLE_RATE)) * gain


def _envelope(n: int) -> np.ndarray:
  attack = max(1, int(0.008 * SAMPLE_RATE))
  release = max(1, int(0.25 * n))
  env = np.ones(n, dtype=np.float64)
  env[:attack] = np.linspace(0.0, 1.0, attack) ** 1.5
  env[-release:] *= np.linspace(1.0, 0.0, release) ** 1.2
  return env


def render_syllable(vowel: str, duration: float, f0_start: float, f0_end: float,
                    vibrato_hz: float, vibrato_depth: float, rng: random.Random) -> np.ndarray:
  n = max(8, int(duration * SAMPLE_RATE))
  gen = np.random.default_rng(rng.randrange(1 << 30))
  t = np.arange(n) / SAMPLE_RATE
  progress = t / duration
  glide = progress * progress * (3.0 - 2.0 * progress)
  f0 = f0_start + (f0_end - f0_start) * glide
  if vibrato_hz > 0.0:
    f0 = f0 * (1.0 + vibrato_depth * np.sin(2.0 * np.pi * vibrato_hz * t))
  jitter = np.convolve(gen.standard_normal(n), np.ones(32) / 32.0, mode="same")
  f0 = f0 * (1.0 + 0.004 * jitter)

  phase = 2.0 * np.pi * np.cumsum(f0) / SAMPLE_RATE
  n_harmonics = int(min(40, max(3, (SAMPLE_RATE * 0.42) / max(60.0, f0_start, f0_end))))
  harmonic = np.arange(1, n_harmonics + 1)[:, None]
  freqs = f0[None, :] * harmonic
  amps = _formant_gain(freqs, vowel, 1.0 + rng.uniform(-0.04, 0.04))
  amps *= 1.0 / harmonic ** 0.85
  voice = np.sum(amps * np.sin(harmonic * phase[None, :]), axis=0)

  peak = float(np.max(np.abs(voice))) + 1e-9
  voice = voice / peak
  voice += _noise_burst(n, gen, 0.06)
  return (voice * _envelope(n)).astype(np.float64)


def render_event(base: str, syllables, variant: int) -> np.ndarray:
  rng = random.Random(f"{base}:{variant}")
  semitones = [-2.0, -1.0, 1.0, 2.0][variant % 4]
  pitch_scale = 2.0 ** (semitones / 12.0)
  parts: list[np.ndarray] = []
  for vowel, duration, f0a, f0b, vib_hz, vib_depth in syllables:
    dur = duration * (1.0 + rng.uniform(-0.06, 0.06))
    vib = vib_hz * (1.0 + rng.uniform(-0.15, 0.15)) if vib_hz > 0.0 else 0.0
    parts.append(render_syllable(vowel, dur, f0a * pitch_scale, f0b * pitch_scale, vib, vib_depth, rng))
    parts.append(np.zeros(int(rng.uniform(0.012, 0.028) * SAMPLE_RATE)))
  out = np.concatenate(parts[:-1])
  return out[:int(MAX_DURATION_S * SAMPLE_RATE)]


def write_wav(path: Path, samples: np.ndarray) -> None:
  audio = np.asarray(samples, dtype=np.float64)
  fade_in = max(1, int(0.003 * SAMPLE_RATE))
  fade_out = min(len(audio) // 2, max(1, int(0.012 * SAMPLE_RATE)))
  audio[:fade_in] *= np.linspace(0.0, 1.0, fade_in)
  audio[-fade_out:] *= np.linspace(1.0, 0.0, fade_out)
  peak = float(np.max(np.abs(audio))) + 1e-9
  audio = np.clip(audio / peak * PEAK, -1.0, 1.0)
  pcm = (audio * 32767.0).astype(np.int16)
  with wave.open(str(path), "wb") as wf:
    wf.setnchannels(1)
    wf.setsampwidth(2)
    wf.setframerate(SAMPLE_RATE)
    wf.writeframes(pcm.tobytes())


def build_all_sounds() -> None:
  existing = {p.name for p in OUT_DIR.glob("*.wav")}
  written: set[str] = set()
  for base, syllables in EVENTS:
    for variant in range(1, N_VARIANTS + 1):
      name = f"{base}_{variant}.wav"
      write_wav(OUT_DIR / name, render_event(base, syllables, variant - 1))
      written.add(name)
  for stale in existing - written:
    (OUT_DIR / stale).unlink()
  print(f"Generated {len(written)} robotic WAV files in {OUT_DIR}")


if __name__ == "__main__":
  build_all_sounds()
