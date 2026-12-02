"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from collections import deque
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
import math
import os
import threading
import time

import numpy as np

from openpilot.common.swaglog import cloudlog

DEFAULT_SAMPLE_RATE = 16000
FRAME_RATE = 20.0
FFT_SIZE = 1024
NUM_BANDS = 12

MODEL_PATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), "models", "yamnet.onnx")
MODEL_SAMPLES = 15600  # YAMNet's 0.975 s patch
MODEL_CLASSES = 521
MUSIC_ID, SINGING_ID = 132, 24  # YAMNet's AudioSet ontology indices
HOP_S = 0.5
INPUT_RMS = 0.1
MAX_INPUT_GAIN = 8.0

ENTER_SCORE = 0.22
EXIT_SCORE = 0.10
ENTER_WINDOWS = 3
EXIT_WINDOWS = 6
SCORE_ALPHA = 0.5
COOLDOWN_S = 5.0

MIN_ACTIVE_RMS = 0.0025
AUDIO_TIMEOUT_S = 1.5


@dataclass
class MusicState:
  is_music: bool = False
  confidence: float = 0.0
  beat_pulse: float = 0.0
  groove_phase: float = 0.0
  bpm: float = 100.0
  energy: float = 0.0
  bands: tuple[float, ...] = field(default_factory=lambda: (0.0,) * NUM_BANDS)


class MusicAnalyzer:
  """Classifies cabin audio as music or speech with YAMNet, plus a light beat/EQ layer for the visuals."""

  def __init__(self, sample_rate: int = DEFAULT_SAMPLE_RATE, synchronous: bool = False):
    self._sample_rate = sample_rate
    self._synchronous = synchronous

    self._window = np.hanning(FFT_SIZE).astype(np.float32)
    self._ring = np.zeros(MODEL_SAMPLES, dtype=np.float32)
    self._pending = 0
    self._audio_lock = threading.Lock()
    self._state_lock = threading.Lock()
    self._executor: ThreadPoolExecutor | None = None
    self._inferring = False
    self._session = None
    self._session_failed = False
    self._input_name = ""
    self._closed = False
    self._rate_warned = False
    self._clock = time.monotonic
    self._last_audio_mono = 0.0

    self._t = 0.0
    self._suppress_until = 0.0
    self._holdoff_until = 0.0
    self._score = 0.0
    self._above = 0
    self._below = 0
    self._is_music = False

    self._beat_pulse = 0.0
    self._groove_phase = 0.0
    self._bpm = 100.0
    self._energy = 0.0
    self._bands = np.zeros(NUM_BANDS, dtype=np.float32)

    self._freqs = np.fft.rfftfreq(FFT_SIZE, 1.0 / sample_rate)
    self._band_slices = self._build_band_slices()
    self._flux_band = (self._freqs >= 40.0) & (self._freqs <= 4000.0)
    self._prev_mag: np.ndarray | None = None
    self._flux_hist: deque[float] = deque(maxlen=int(FRAME_RATE * 2))

  def _build_band_slices(self) -> list[tuple[int, int]]:
    edges = np.geomspace(60.0, min(7200.0, self._sample_rate * 0.47), NUM_BANDS + 1)
    slices = []
    for i in range(NUM_BANDS):
      lo = int(np.searchsorted(self._freqs, edges[i]))
      hi = max(lo + 1, int(np.searchsorted(self._freqs, edges[i + 1])))
      slices.append((lo, min(hi, len(self._freqs))))
    return slices

  @property
  def state(self) -> MusicState:
    with self._state_lock:
      return MusicState(
        is_music=self._is_music,
        confidence=self._score,
        beat_pulse=self._beat_pulse,
        groove_phase=self._groove_phase,
        bpm=self._bpm,
        energy=self._energy,
        bands=tuple(float(b) for b in self._bands),
      )

  def suppress(self, seconds: float) -> None:
    """Ignore input for a while because the device itself is playing a sound."""
    self._suppress_until = max(self._suppress_until, self._t + max(0.0, seconds))

  def close(self) -> None:
    self._closed = True
    if self._executor is not None:
      self._executor.shutdown(wait=False, cancel_futures=True)
      self._executor = None

  def step_visual_decay(self, dt: float) -> MusicState:
    """Advance the groove one full sway per beat and decay beat pulses between audio chunks."""
    with self._state_lock:
      if self._clock() - self._last_audio_mono > AUDIO_TIMEOUT_S:
        # the mic stream stalled: stop dancing instead of latching on stale evidence
        self._score *= math.exp(-dt * 4.0)
        self._above = 0
        if self._is_music and self._score < EXIT_SCORE:
          self._is_music = False
          self._holdoff_until = self._t + COOLDOWN_S
          cloudlog.info("cabin music ended (microphone silent)")
      if self._is_music:
        self._groove_phase = (self._groove_phase + (self._bpm / 60.0) * math.tau * dt) % math.tau
      self._beat_pulse *= math.exp(-dt * 7.5)
      if not self._is_music:
        self._bands *= math.exp(-dt * 6.0)
    return self.state

  def process_audio_bytes(self, data: bytes, sample_rate: int = DEFAULT_SAMPLE_RATE) -> MusicState:
    """Process a rawAudioData int16 PCM buffer from micd."""
    if not data:
      return self.state
    if sample_rate not in (0, self._sample_rate):
      if not self._rate_warned:
        cloudlog.error(f"music analyzer expects {self._sample_rate} Hz, got {sample_rate}; detection disabled")
        self._rate_warned = True
      return self.state
    samples = np.frombuffer(data, dtype=np.int16).astype(np.float32) / 32768.0
    return self.process_samples(samples)

  def process_samples(self, samples: np.ndarray) -> MusicState:
    """Analyze one normalized float32 mono chunk (~50 ms)."""
    n = len(samples)
    if n == 0:
      return self.state

    self._t += n / self._sample_rate
    self._last_audio_mono = self._clock()
    if self._t < self._suppress_until:
      return self.state

    samples = samples.astype(np.float32, copy=False)
    rms = float(np.sqrt(np.mean(samples * samples)))
    self._energy = float(np.clip(rms / 0.35, 0.0, 1.0))

    due = self._push(samples)
    self._update_visual()

    if due:
      if rms < MIN_ACTIVE_RMS:
        self._decide(0.0)
      else:
        self._schedule_inference()

    return self.state

  def _push(self, samples: np.ndarray) -> bool:
    n = samples.size
    with self._audio_lock:
      if n >= MODEL_SAMPLES:
        self._ring[:] = samples[-MODEL_SAMPLES:]
      else:
        self._ring[:-n] = self._ring[n:]
        self._ring[-n:] = samples
      self._pending += n
      if self._pending < HOP_S * self._sample_rate:
        return False
      self._pending = 0
      return True

  def _update_visual(self) -> None:
    with self._audio_lock:
      chunk = self._ring[-FFT_SIZE:].copy()
    mag = np.abs(np.fft.rfft(chunk * self._window)) / (FFT_SIZE * 0.5)

    for i, (lo, hi) in enumerate(self._band_slices):
      band_mag = float(np.sqrt(np.mean(mag[lo:hi] ** 2)))
      tilt = 1.0 + 0.16 * i
      norm = float(np.clip(math.log1p(band_mag * 95.0 * tilt) / 2.1, 0.0, 1.0))
      rate = 0.55 if norm > self._bands[i] else 0.22
      self._bands[i] = (1.0 - rate) * self._bands[i] + rate * norm

    flux = 0.0
    if self._prev_mag is not None:
      flux = float(np.sum(np.maximum(0.0, mag - self._prev_mag)[self._flux_band]))
    self._prev_mag = mag

    self._flux_hist.append(flux)
    if len(self._flux_hist) >= 10:
      arr = np.asarray(self._flux_hist, dtype=np.float32)
      if flux > float(arr.mean() + 0.9 * arr.std()) and flux > 1e-3:
        self._on_onset()

  def _on_onset(self) -> None:
    self._beat_pulse = max(self._beat_pulse, 0.55)

  def _schedule_inference(self) -> None:
    if self._closed:
      return
    if self._synchronous:
      self._infer()
      return
    if self._executor is None:
      self._executor = ThreadPoolExecutor(max_workers=1, thread_name_prefix="music")
    with self._state_lock:
      if self._inferring:
        return
      self._inferring = True
    self._executor.submit(self._infer_task)

  def _infer_task(self) -> None:
    try:
      self._infer()
    finally:
      with self._state_lock:
        self._inferring = False

  def _infer(self) -> None:
    session = self._get_session()
    if session is None:
      return

    with self._audio_lock:
      wav = self._ring.copy()
    rms = float(np.sqrt(np.mean(wav * wav)))
    gain = min(MAX_INPUT_GAIN, INPUT_RMS / max(rms, 1e-6))
    wav = np.clip(wav * gain, -1.0, 1.0).astype(np.float32)

    try:
      out = session.run(None, {self._input_name: wav})[0]
    except Exception:
      cloudlog.exception("music model inference failed")
      return

    if self._t < self._suppress_until:
      return  # discard windows that straddle a self-audio suppression

    probs = np.asarray(out, dtype=np.float32).reshape(-1, MODEL_CLASSES).mean(axis=0)
    self._decide(float(np.clip(probs[MUSIC_ID] + 0.5 * probs[SINGING_ID], 0.0, 1.0)))

  def _get_session(self):
    if self._session is not None or self._session_failed:
      return self._session
    try:
      import onnxruntime as ort
      if not os.path.isfile(MODEL_PATH) or os.path.getsize(MODEL_PATH) < 1_000_000:
        raise FileNotFoundError(f"{MODEL_PATH} is missing or an LFS pointer")
      options = ort.SessionOptions()
      options.intra_op_num_threads = 2
      options.inter_op_num_threads = 1
      options.graph_optimization_level = ort.GraphOptimizationLevel.ORT_ENABLE_ALL
      self._session = ort.InferenceSession(MODEL_PATH, sess_options=options, providers=["CPUExecutionProvider"])
      self._input_name = self._session.get_inputs()[0].name
      cloudlog.info(f"music model loaded: {MODEL_PATH}")
    except Exception:
      cloudlog.exception("music model unavailable, cabin music detection disabled")
      self._session_failed = True
      self._session = None
    return self._session

  def _decide(self, score: float) -> None:
    with self._state_lock:
      self._score = (1.0 - SCORE_ALPHA) * self._score + SCORE_ALPHA * score
      if self._is_music:
        self._below = self._below + 1 if self._score < EXIT_SCORE else 0
        if self._below >= EXIT_WINDOWS:
          self._is_music = False
          self._below = 0
          self._holdoff_until = self._t + COOLDOWN_S
          cloudlog.info("cabin music ended")
      elif self._t >= self._holdoff_until:
        self._above = self._above + 1 if self._score >= ENTER_SCORE else 0
        if self._above >= ENTER_WINDOWS:
          self._is_music = True
          self._above = 0
          cloudlog.info(f"cabin music detected (score={self._score:.2f})")
