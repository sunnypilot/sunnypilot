"""Synthetic-fixture tests for the YAMNet cabin music detector."""
import math
import time

import numpy as np

from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic import music_analyzer
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.music_analyzer import (
  DEFAULT_SAMPLE_RATE,
  MusicAnalyzer,
  MusicState,
)

SR = DEFAULT_SAMPLE_RATE
CHUNK = 800
CHUNK_S = CHUNK / SR


def music_fixture(seconds=12.0):
  """Chords, kick, hats and a syllabic lead: timbres YAMNet has learned as music."""
  t = np.arange(int(seconds * SR), dtype=np.float32) / SR
  out = np.zeros_like(t)
  chords = [(261.63, 329.63, 392.0), (220.0, 261.63, 329.63), (174.61, 220.0, 261.63), (196.0, 246.94, 293.66)]
  bar = 2.0
  for i, chord in enumerate((chords * 8)[:int(np.ceil(seconds / bar))]):
    start = i * bar
    mask = (t >= start) & (t < start + bar)
    for f in chord:
      for h in range(1, 6):
        out[mask] += (0.13 / h) * np.sin(2 * np.pi * f * h * (t[mask] - start))
  beat = 60.0 / 104.0
  rng = np.random.default_rng(4)
  for k in np.arange(0.0, seconds - 0.12, beat):
    kick = (t >= k) & (t < k + 0.12)
    tt = t[kick] - k
    out[kick] += 0.45 * np.sin(2 * np.pi * (70.0 - 25.0 * tt / 0.12) * tt) * np.exp(-tt * 30.0)
    hat = (t >= k + beat / 2) & (t < k + beat / 2 + 0.05)
    ht = t[hat] - (k + beat / 2)
    out[hat] += 0.12 * rng.standard_normal(len(ht)) * np.exp(-ht * 60.0)
  mel = 330.0 * 2 ** (np.round(2.0 * np.sin(2 * np.pi * 0.13 * t)) / 12.0)
  amp = 0.5 + 0.5 * np.maximum(0.0, np.sin(2 * np.pi * 3.7 * t)) ** 2
  lead = sum((1.0 / h) * np.sin(2 * np.pi * np.cumsum(mel * h) / SR) for h in range(1, 7))
  out += 0.10 * amp * lead / np.max(np.abs(lead))
  return out.astype(np.float32)


def speech_fixture(seconds=12.0):
  rng = np.random.default_rng(11)
  n = int(seconds * SR)
  t = np.arange(n, dtype=np.float32) / SR
  out = np.zeros(n, dtype=np.float32)
  f0 = 118.0 + 18.0 * np.sin(2 * np.pi * 0.4 * t)
  voiced = sum((1.0 / h) * np.sin(2 * np.pi * np.cumsum(f0 * h) / SR) for h in range(1, 18))
  voiced = voiced / np.max(np.abs(voiced)) * 0.35
  period = 0.25
  for i in range(int(seconds / period)):
    start = i * period
    dur = 0.13 + 0.02 * rng.random()
    idx = (t >= start) & (t < start + dur)
    if not np.any(idx):
      continue
    seg_len = int(idx.sum())
    noise = rng.standard_normal(seg_len)
    spec = np.fft.rfft(noise)
    freqs = np.fft.rfftfreq(seg_len, 1.0 / SR)
    env = (0.03 * np.exp(-((freqs - 500.0) / 130.0) ** 2)
           + 0.05 * np.exp(-((freqs - 1500.0) / 200.0) ** 2)
           + 0.04 * np.exp(-((freqs - 2500.0) / 300.0) ** 2))
    formants = np.fft.irfft(spec * env, n=seg_len)
    formants = formants / (np.max(np.abs(formants)) + 1e-9) * 0.25
    attack = np.minimum(1.0, np.arange(seg_len) / (0.02 * SR))
    out[idx] += (voiced[idx] + formants) * attack
  return out + rng.normal(0.0, 0.004, n)


def road_noise_fixture(seconds=12.0):
  """Tyre/road rumble: low-frequency dominated, as measured in a cabin."""
  rng = np.random.default_rng(5)
  n = int(seconds * SR)
  spec = np.fft.rfft(rng.standard_normal(n))
  freqs = np.fft.rfftfreq(n, 1.0 / SR)
  shape = 1.0 / (1.0 + (freqs / 250.0) ** 2) / np.sqrt(1.0 + (freqs / 1200.0) ** 4)
  rumble = np.fft.irfft(spec * shape, n=n)
  rumble /= np.sqrt(np.mean(rumble ** 2))
  hiss = rng.standard_normal(n)
  hiss /= np.sqrt(np.mean(hiss ** 2))
  t = np.arange(n, dtype=np.float32) / SR
  tones = sum(a * np.sin(2 * np.pi * f * t) for f, a in ((42.0, 0.25), (84.0, 0.12)))
  return (rumble + 0.08 * hiss + tones).astype(np.float32)


def wind_noise_fixture(seconds=12.0):
  """Broadband wind and tyre hiss: must never be mistaken for music."""
  rng = np.random.default_rng(9)
  n = int(seconds * SR)
  spec = np.fft.rfft(rng.standard_normal(n))
  freqs = np.fft.rfftfreq(n, 1.0 / SR)
  noise = np.fft.irfft(spec / np.sqrt(freqs + 30.0), n=n)
  noise /= np.sqrt(np.mean(noise ** 2))
  return (0.06 * noise).astype(np.float32)


def cabin_mix(signal, noise, snr_db):
  """Speaker path (bass roll-off, cabin reverb) mixed with road noise at a given SNR."""
  spec = np.fft.rfft(signal)
  freqs = np.fft.rfftfreq(len(signal), 1.0 / SR)
  spec[freqs < 90.0] *= np.clip((freqs[freqs < 90.0] / 90.0) ** 2, 0.0, 1.0)
  dry = np.fft.irfft(spec, n=len(signal)).astype(np.float32)

  rng = np.random.default_rng(3)
  n = int(0.22 * SR)
  ir = rng.standard_normal(n) * np.exp(-np.arange(n) / (0.35 * n))
  ir /= np.sqrt(np.sum(ir ** 2))
  size = 1 << int(np.ceil(np.log2(len(dry) + n)))
  wet = np.fft.irfft(np.fft.rfft(dry, size) * np.fft.rfft(ir, size), size)[:len(dry)]
  y = 0.78 * dry + 0.22 * wet

  noise = noise[:len(y)] * np.sqrt(np.mean(y ** 2) / 10 ** (snr_db / 10.0) / np.mean(noise[:len(y)] ** 2))
  return (y + noise).astype(np.float32)


def _feed(analyzer, samples):
  states = []
  for i in range(0, len(samples) - CHUNK + 1, CHUNK):
    states.append(analyzer.process_samples(samples[i:i + CHUNK].astype(np.float32)))
  return states


def _first_entry(states):
  for idx, state in enumerate(states):
    if state.is_music:
      return (idx + 1) * CHUNK_S
  return None


class TestMusicAnalyzer(OpenpilotTestCase):
  def test_model_loads(self):
    analyzer = MusicAnalyzer(SR, synchronous=True)
    assert analyzer._get_session() is not None, f"missing or invalid model at {music_analyzer.MODEL_PATH}"

  def test_music_enters_and_pulses(self):
    analyzer = MusicAnalyzer(SR, synchronous=True)
    states = _feed(analyzer, music_fixture())

    entry = _first_entry(states)
    assert entry is not None, f"music never detected (score={states[-1].confidence:.3f})"
    assert entry <= 6.0, f"music detected only at {entry:.2f}s"
    assert states[-1].is_music
    assert states[-1].confidence > 0.5
    assert max(state.beat_pulse for state in states) > 0.4

  def test_cabin_music_survives_road_noise(self):
    analyzer = MusicAnalyzer(SR, synchronous=True)
    mixed = cabin_mix(music_fixture(16.0), road_noise_fixture(16.0), snr_db=6.0)
    states = _feed(analyzer, mixed)

    entry = _first_entry(states)
    assert entry is not None, f"music lost in cabin noise (score={states[-1].confidence:.3f})"
    assert entry <= 8.0, f"music detected only at {entry:.2f}s"

  def test_speech_is_rejected(self):
    analyzer = MusicAnalyzer(SR, synchronous=True)
    states = _feed(analyzer, speech_fixture())
    assert not any(state.is_music for state in states), f"speech triggered at {_first_entry(states):.2f}s"
    assert states[-1].confidence < 0.2

  def test_road_noise_is_rejected(self):
    analyzer = MusicAnalyzer(SR, synchronous=True)
    states = _feed(analyzer, road_noise_fixture())
    assert not any(state.is_music for state in states), f"road noise triggered at {_first_entry(states):.2f}s"
    assert states[-1].confidence < 0.2

  def test_broadband_wind_is_rejected(self):
    analyzer = MusicAnalyzer(SR, synchronous=True)
    states = _feed(analyzer, wind_noise_fixture())
    assert not any(state.is_music for state in states), f"wind triggered at {_first_entry(states):.2f}s"
    assert states[-1].confidence < 0.2

  def test_silence_is_rejected(self):
    analyzer = MusicAnalyzer(SR, synchronous=True)
    states = _feed(analyzer, np.zeros(int(12.0 * SR), dtype=np.float32))
    assert not any(state.is_music for state in states)
    assert states[-1].confidence == 0.0

  def test_suppress_blocks_evidence_and_holds_confidence(self):
    analyzer = MusicAnalyzer(SR, synchronous=True)
    _feed(analyzer, music_fixture(1.6))
    assert not analyzer.state.is_music
    held = analyzer.state.confidence
    assert held > 0.4

    analyzer.suppress(1.0)
    quiet = _feed(analyzer, np.zeros(int(0.9 * SR), dtype=np.float32))
    assert abs(quiet[0].confidence - held) < 0.02, "confidence must hold during suppression, not decay"
    assert abs(quiet[-1].confidence - held) < 0.02
    assert not any(state.is_music for state in quiet)

    fresh = MusicAnalyzer(SR, synchronous=True)
    fresh.suppress(3.0)
    blocked = _feed(fresh, music_fixture(2.8))
    assert not any(state.is_music for state in blocked)
    assert blocked[-1].confidence == 0.0, "suppressed frames must not feed the detector"

  def test_groove_phase_advances_one_sway_per_beat(self):
    analyzer = MusicAnalyzer(SR, synchronous=True)
    _feed(analyzer, music_fixture(6.0))
    assert analyzer.state.is_music

    before = analyzer.state
    advanced = analyzer.step_visual_decay(1.0)
    expected = (before.groove_phase + (before.bpm / 60.0) * math.tau) % math.tau
    assert abs(((advanced.groove_phase - expected + math.pi) % math.tau) - math.pi) < 1e-4

  def test_background_inference_updates_state(self):
    analyzer = MusicAnalyzer(SR)
    try:
      samples = music_fixture(6.0)
      for i in range(0, len(samples) - CHUNK + 1, CHUNK):
        analyzer.process_samples(samples[i:i + CHUNK].astype(np.float32))
      for _ in range(200):
        analyzer.process_samples(samples[-CHUNK:].copy())
        if analyzer.state.is_music:
          break
        time.sleep(0.05)
      assert analyzer.state.is_music, "worker thread never classified music"
    finally:
      analyzer.close()

  def test_stalled_microphone_exits_music(self):
    analyzer = MusicAnalyzer(SR, synchronous=True)
    _feed(analyzer, music_fixture(8.0))
    assert analyzer.state.is_music

    analyzer._clock = lambda: time.monotonic() + 10.0
    for _ in range(60):
      state = analyzer.step_visual_decay(0.05)
      if not state.is_music:
        break
    assert not state.is_music, "music latched after the microphone stream stopped"

  def test_audio_bytes_and_bands(self):
    analyzer = MusicAnalyzer(SR, synchronous=True)
    samples = music_fixture(4.0)
    pcm = (np.clip(samples, -1.0, 1.0) * 32767).astype(np.int16)
    state = MusicState()
    for i in range(0, len(pcm) - CHUNK + 1, CHUNK):
      state = analyzer.process_audio_bytes(pcm[i:i + CHUNK].tobytes(), SR)
    assert isinstance(state, MusicState)
    assert len(state.bands) == 12
    assert state.energy > 0.0
    assert max(state.bands) > 0.2

  def test_missing_model_disables_detection_without_crashing(self):
    original = music_analyzer.MODEL_PATH
    music_analyzer.MODEL_PATH = "/nonexistent/yamnet.onnx"
    try:
      analyzer = MusicAnalyzer(SR, synchronous=True)
      states = _feed(analyzer, music_fixture(4.0))
    finally:
      music_analyzer.MODEL_PATH = original
    assert not any(state.is_music for state in states)

  def test_cpu_budget(self):
    analyzer = MusicAnalyzer(SR, synchronous=True)
    _feed(analyzer, music_fixture(6.0))
    blocks = [music_fixture(1.0)[i:i + CHUNK] for i in range(0, CHUNK * 300, CHUNK)]

    start = time.perf_counter()
    for block in blocks:
      analyzer.process_samples(block)
    per_frame_ms = (time.perf_counter() - start) / len(blocks) * 1000.0
    print(f"\nmusic analyzer: {per_frame_ms:.3f} ms per 50 ms frame")
    assert per_frame_ms < 4.0, f"{per_frame_ms:.2f} ms per frame exceeds the budget"
