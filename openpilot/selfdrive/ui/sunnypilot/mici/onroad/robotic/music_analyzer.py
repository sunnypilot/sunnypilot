"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from collections import deque
from dataclasses import dataclass, field
import math

import numpy as np

DEFAULT_SAMPLE_RATE = 16000
FRAME_RATE = 20.0
FFT_SIZE = 1024            # ~64ms analysis window
NUM_BANDS = 12
HISTORY_FRAMES = 50        # 2.5 seconds of flux/energy history @ 20 Hz

MIC_TARGET_RMS = 0.12
MIC_MAX_GAIN = 6.0
SOFT_KNEE = 0.7

# Tempo autocorrelation lag bounds @ 20 Hz: 7..18 frames -> 67..171 BPM
MIN_TEMPO_LAG = 7
MAX_TEMPO_LAG = 18

ENTER_MUSIC_CONF = 0.44
EXIT_MUSIC_CONF = 0.26
ENTER_DWELL_S = 0.9
ENTER_DWELL_NO_BEAT_S = 2.0
EXIT_DWELL_S = 2.5
HOLDOFF_S = 3.0

BEAT_LOCK_PERIODS = 3
BEAT_PERIOD_CV_TOLERANCE = 0.25
BEAT_HISTORY = 32

SYLLABIC_LOW_HZ = 3.0
SYLLABIC_HIGH_HZ = 8.0
SYLLABIC_FRAMES = 40

MIN_ACTIVE_RMS = 0.0025    # pre-gain RMS (~ -52 dBFS)


def _soft_limit(x: np.ndarray, knee: float = SOFT_KNEE) -> np.ndarray:
  """Linear below `knee`, smoothly saturating above it. Unlike np.clip this adds no harmonics."""
  ax = np.abs(x)
  if not np.any(ax > knee):
    return x.astype(np.float32)
  out = x.astype(np.float32).copy()
  over = ax > knee
  span = 1.0 - knee
  out[over] = np.sign(x[over]) * (knee + span * np.tanh((ax[over] - knee) / span))
  return out


@dataclass
class MusicState:
  is_music: bool = False
  confidence: float = 0.0
  beat_pulse: float = 0.0       # 0..1 sharp onset with smooth decay
  groove_phase: float = 0.0
  bpm: float = 116.0
  energy: float = 0.0           # 0..1 normalized musical loudness
  bands: tuple[float, ...] = field(default_factory=lambda: (0.0,) * NUM_BANDS)
  beat_locked: bool = False


class MusicAnalyzer:
  """Low-CPU pure-NumPy cabin music detector, beat tracker, and 12-band equalizer analyzer.

  Tuned for real car cabins (road/wind/HVAC rumble + conversation):
    1. Adaptive mic gain + soft limiting (never hard-clips the analysis buffer)
    2. Per-bin adaptive spectral noise-floor subtraction
    3. Harmonic peak prominence & spectral tonality (rejects broadband road/wind noise)
    4. Musical bandwidth + spectral frame stability (rejects speech formants)
    5. Rhythmic tempo periodicity (spectral flux autocorrelation at 67-171 BPM)
    6. Syllabic 3-8 Hz envelope modulation as an explicit speech term
    7. Dwell + holdoff + beat lock before claiming "music"
  """

  def __init__(self, sample_rate: int = DEFAULT_SAMPLE_RATE):
    self._sample_rate = sample_rate
    self._window = np.hanning(FFT_SIZE).astype(np.float32)
    self._ring = np.zeros(FFT_SIZE, dtype=np.float32)
    self._prev_mag: np.ndarray | None = None
    self._prev_excess_norm: np.ndarray | None = None
    self._noise_spec: np.ndarray | None = None

    self._confidence: float = 0.0
    self._is_music: bool = False
    self._beat_pulse: float = 0.0
    self._groove_phase: float = 0.0
    self._bpm: float = 116.0
    self._energy: float = 0.0
    self._bands = np.zeros(NUM_BANDS, dtype=np.float32)

    self._flux_hist: deque[float] = deque(maxlen=HISTORY_FRAMES)
    self._active_hist: deque[float] = deque(maxlen=HISTORY_FRAMES)
    self._bass_flux_hist: deque[float] = deque(maxlen=20)
    self._stability_hist: deque[float] = deque(maxlen=20)
    self._speech_env: deque[float] = deque(maxlen=SYLLABIC_FRAMES)
    self._beat_onsets: deque[float] = deque(maxlen=BEAT_HISTORY)

    self._t: float = 0.0
    self._enter_timer: float = 0.0
    self._exit_timer: float = 0.0
    self._holdoff_until: float = 0.0
    self._beat_locked: bool = False

    self._build_frequency_masks(sample_rate)

  def _build_frequency_masks(self, sr: int) -> None:
    self._sample_rate = sr
    freqs = np.fft.rfftfreq(FFT_SIZE, d=1.0 / sr)
    self._freqs = freqs
    self._bass_mask = (freqs >= 55.0) & (freqs < 230.0)
    self._speech_mask = (freqs >= 300.0) & (freqs < 2400.0)
    self._treble_mask = (freqs >= 2600.0) & (freqs < min(7600.0, sr * 0.48))
    self._tonal_mask = (freqs >= 85.0) & (freqs < 4500.0)

    # 12 log-spaced equalizer bands (60 Hz .. 7200 Hz)
    edges = np.geomspace(60.0, min(7200.0, sr * 0.47), NUM_BANDS + 1)
    self._band_slices: list[tuple[int, int]] = []
    for i in range(NUM_BANDS):
      lo = int(np.searchsorted(freqs, edges[i]))
      hi = max(lo + 1, int(np.searchsorted(freqs, edges[i + 1])))
      self._band_slices.append((lo, min(hi, len(freqs))))

  @property
  def state(self) -> MusicState:
    return MusicState(
      is_music=self._is_music,
      confidence=self._confidence,
      beat_pulse=self._beat_pulse,
      groove_phase=self._groove_phase,
      bpm=self._bpm,
      energy=self._energy,
      bands=tuple(float(b) for b in self._bands),
      beat_locked=self._beat_locked,
    )

  def step_visual_decay(self, dt: float) -> MusicState:
    """Advance smooth 60 FPS groove phase and beat decay between 20 Hz audio chunks."""
    if self._is_music:
      rad_per_sec = (self._bpm / 60.0) * math.tau
      self._groove_phase = (self._groove_phase + rad_per_sec * dt) % math.tau
    decay = math.exp(-dt * 7.5)
    self._beat_pulse *= decay
    if not self._is_music:
      self._bands *= math.exp(-dt * 6.0)
    return self.state

  def process_audio_bytes(self, data: bytes, sample_rate: int = DEFAULT_SAMPLE_RATE) -> MusicState:
    """Process a rawAudioData int16 PCM byte buffer from micd."""
    if not data:
      return self.state
    if sample_rate > 0 and sample_rate != self._sample_rate:
      self._build_frequency_masks(sample_rate)
    samples = np.frombuffer(data, dtype=np.int16).astype(np.float32) / 32768.0
    return self.process_samples(samples)

  def process_samples(self, samples: np.ndarray) -> MusicState:
    """Analyze a normalized float32 [-1, 1] mono audio chunk (~50 ms)."""
    n = len(samples)
    if n == 0:
      return self.state

    dt = 1.0 / FRAME_RATE
    self._t += dt

    raw_rms = float(np.sqrt(np.mean(samples * samples)))

    if raw_rms > 1e-6:
      mic_gain = float(np.clip(MIC_TARGET_RMS / raw_rms, 1.0, MIC_MAX_GAIN))
    else:
      mic_gain = MIC_MAX_GAIN
    boosted = _soft_limit(samples * mic_gain)

    if n >= FFT_SIZE:
      self._ring[:] = boosted[-FFT_SIZE:]
    else:
      self._ring[:-n] = self._ring[n:]
      self._ring[-n:] = boosted

    rms = float(np.sqrt(np.mean(self._ring * self._ring)))

    # FFT magnitude & power spectrum
    spec = np.abs(np.fft.rfft(self._ring * self._window)) / (FFT_SIZE * 0.5)
    power = spec * spec + 1e-12

    # Per-bin slow stationary cabin noise floor (tracks down quickly, creeps up very slowly)
    if self._noise_spec is None or len(self._noise_spec) != len(power):
      self._noise_spec = power.copy()
    else:
      lower = power < self._noise_spec
      self._noise_spec = np.where(
        lower,
        0.92 * self._noise_spec + 0.08 * power,
        0.9985 * self._noise_spec + 0.0015 * power,
      )

    # Spectral subtraction removes steady highway/HVAC rumble while preserving harmonic music peaks
    excess_power = np.maximum(0.0, power - 1.25 * self._noise_spec)
    excess_mag = np.sqrt(excess_power + 1e-12)
    excess_total = float(np.sum(excess_power[self._tonal_mask]))

    above_floor = raw_rms >= MIN_ACTIVE_RMS and excess_total > 1e-6
    self._active_hist.append(1.0 if above_floor else 0.0)

    # 1. Harmonic peak prominence & tonality (rejects flat broadband road/wind noise)
    tonal_p = power[self._tonal_mask]
    median_p = float(np.median(tonal_p)) + 1e-12
    # Top 8% harmonic bins vs median: music has crisp harmonic peaks (>12x), road noise is ~2-4x
    p92 = float(np.percentile(tonal_p, 92))
    peak_ratio = p92 / median_p
    peak_score = float(np.clip((math.log10(max(1.0, peak_ratio)) - 0.72) / 0.85, 0.0, 1.0))

    geo_mean = float(np.exp(np.mean(np.log(tonal_p))))
    arith_mean = float(np.mean(tonal_p))
    flatness = geo_mean / max(arith_mean, 1e-12)
    flat_score = float(np.clip((0.56 - flatness) / 0.36, 0.0, 1.0))
    tonality_score = max(peak_score, flat_score * 0.85)

    # 2. Musical bandwidth balance (bass + treble vs pure narrowband human speech)
    total_p = float(np.sum(power[1:])) + 1e-12
    bass_ratio = float(np.sum(power[self._bass_mask])) / total_p
    speech_ratio = float(np.sum(power[self._speech_mask])) / total_p
    treble_ratio = float(np.sum(power[self._treble_mask])) / total_p
    non_speech_ratio = bass_ratio + treble_ratio
    bandwidth_score = float(np.clip(non_speech_ratio / 0.24, 0.0, 1.0))
    narrowband_speech = speech_ratio > 0.82 and bass_ratio < 0.09 and treble_ratio < 0.06
    if narrowband_speech:
      bandwidth_score *= 0.20

    # 3. Spectral harmonic stability (sustained musical chords/notes vs shifting speech formants)
    tonal_vec = excess_mag[self._tonal_mask]
    vec_norm = float(np.linalg.norm(tonal_vec)) + 1e-9
    norm_vec = tonal_vec / vec_norm
    if self._prev_excess_norm is not None and len(self._prev_excess_norm) == len(norm_vec):
      sim = float(np.dot(norm_vec, self._prev_excess_norm))
      self._stability_hist.append(sim)
    self._prev_excess_norm = norm_vec
    stability = float(np.mean(self._stability_hist)) if self._stability_hist else 0.0
    stability_score = float(np.clip((stability - 0.55) / 0.32, 0.0, 1.0))

    # 4. Spectral flux & tempo periodicity (67-171 BPM)
    if self._prev_mag is None:
      flux = 0.0
      bass_flux = 0.0
    else:
      diff = np.maximum(0.0, spec - self._prev_mag)
      flux = float(np.sum(diff))
      bass_flux = float(np.sum(diff[self._bass_mask]))
    self._prev_mag = spec

    self._flux_hist.append(flux)
    self._bass_flux_hist.append(bass_flux)

    rhythm_score = 0.0
    if len(self._flux_hist) >= MAX_TEMPO_LAG + 10:
      arr = np.array(self._flux_hist, dtype=np.float32)
      arr_centered = arr - np.mean(arr)
      denom = float(np.dot(arr_centered, arr_centered))
      if denom > 1e-9:
        best_corr = 0.0
        best_lag = 10
        for lag in range(MIN_TEMPO_LAG, MAX_TEMPO_LAG + 1):
          c = float(np.dot(arr_centered[:-lag], arr_centered[lag:])) / denom
          if c > best_corr:
            best_corr = c
            best_lag = lag
        rhythm_score = float(np.clip((best_corr - 0.12) / 0.30, 0.0, 1.0))
        if best_corr > 0.20:
          est_bpm = (60.0 * FRAME_RATE) / best_lag
          self._bpm = 0.88 * self._bpm + 0.12 * float(np.clip(est_bpm, 72.0, 172.0))

    beat_onset = False
    if len(self._bass_flux_hist) >= 6:
      bf_mean = float(np.mean(self._bass_flux_hist))
      bf_std = float(np.std(self._bass_flux_hist)) + 1e-6
      if bass_flux > bf_mean + 0.85 * bf_std and bass_flux > 0.008:
        beat_onset = True
        strength = float(np.clip((bass_flux - bf_mean) / (2.0 * bf_std), 0.45, 1.0))
        if self._is_music:
          self._beat_pulse = max(self._beat_pulse, strength)
        self._beat_onsets.append(self._t)

    self._beat_locked = False
    if len(self._beat_onsets) >= BEAT_LOCK_PERIODS:
      recent = np.array(list(self._beat_onsets)[-BEAT_LOCK_PERIODS:], dtype=np.float32)
      periods = np.diff(recent)
      if periods.size and float(periods.mean()) > 1e-3:
        cv = float(periods.std() / periods.mean())
        self._beat_locked = cv <= BEAT_PERIOD_CV_TOLERANCE
        if self._beat_locked and beat_onset and self._is_music:
          self._groove_phase = 0.0

    speech_band = float(np.sqrt(np.sum(power[self._speech_mask]) + 1e-12))
    self._speech_env.append(speech_band)
    syllabic_score = 0.0
    if len(self._speech_env) >= SYLLABIC_FRAMES:
      env = np.array(self._speech_env, dtype=np.float32)
      env = env - float(env.mean())
      if float(np.abs(env).sum()) > 1e-9:
        env_spec = np.abs(np.fft.rfft(env * np.hanning(env.size)))
        env_freqs = np.fft.rfftfreq(env.size, d=1.0 / FRAME_RATE)
        band = (env_freqs >= SYLLABIC_LOW_HZ) & (env_freqs <= SYLLABIC_HIGH_HZ)
        total_env = float(env_spec.sum()) + 1e-9
        ratio = float(env_spec[band].sum()) / total_env
        syllabic_score = float(np.clip((ratio - 0.20) / 0.45, 0.0, 1.0))

    speech_likeness = max(syllabic_score, 0.75 if narrowband_speech else 0.0)

    continuity = float(np.mean(self._active_hist)) if self._active_hist else 0.0
    continuity_score = float(np.clip((continuity - 0.48) / 0.40, 0.0, 1.0))

    # Combine features: accepts both rhythmic pop/EDM/hip-hop AND harmonic acoustic/chill music,
    if not above_floor:
      frame_score = 0.0
    else:
      musical_drive = max(rhythm_score, 0.72 * stability_score)
      frame_score = (
        0.26 * tonality_score
        + 0.24 * bandwidth_score
        + 0.26 * musical_drive
        + 0.16 * continuity_score
        - 0.22 * speech_likeness
      )
      frame_score = float(np.clip(frame_score, 0.0, 1.0))
      if tonality_score < 0.24 or bandwidth_score < 0.22:
        frame_score *= 0.25

    alpha = 0.075 if frame_score > self._confidence else 0.035
    self._confidence = (1.0 - alpha) * self._confidence + alpha * frame_score

    if self._is_music:
      self._exit_timer = self._exit_timer + dt if self._confidence <= EXIT_MUSIC_CONF else 0.0
      if self._exit_timer >= EXIT_DWELL_S:
        self._is_music = False
        self._exit_timer = 0.0
        self._enter_timer = 0.0
        self._holdoff_until = self._t + HOLDOFF_S
    elif self._t >= self._holdoff_until:
      confident = self._confidence >= ENTER_MUSIC_CONF
      eligible = confident and (self._beat_locked or self._confidence >= ENTER_MUSIC_CONF + 0.12)
      self._enter_timer = self._enter_timer + dt if eligible else 0.0
      required = ENTER_DWELL_S if self._beat_locked else ENTER_DWELL_NO_BEAT_S
      if self._enter_timer >= required:
        self._is_music = True
        self._enter_timer = 0.0
        self._exit_timer = 0.0

    # Normalized energy & 12-band equalizer bars
    self._energy = float(np.clip(rms / 0.35, 0.0, 1.0))
    for i, (lo, hi) in enumerate(self._band_slices):
      band_mag = float(np.sqrt(np.mean(power[lo:hi])))
      tilt = 1.0 + 0.16 * i
      norm = float(np.clip(math.log1p(band_mag * 95.0 * tilt) / 2.1, 0.0, 1.0))
      if norm > self._bands[i]:
        self._bands[i] = 0.45 * self._bands[i] + 0.55 * norm
      else:
        self._bands[i] = 0.78 * self._bands[i] + 0.22 * norm

    return self.state
