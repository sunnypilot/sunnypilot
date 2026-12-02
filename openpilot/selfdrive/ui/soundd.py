import contextlib
import math
import numpy as np
import time
import wave


from openpilot.cereal import log, messaging, custom
from openpilot.common.basedir import BASEDIR
from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.common.realtime import Ratekeeper
from openpilot.common.swaglog import cloudlog

from openpilot.system import micd

from openpilot.sunnypilot.selfdrive.ui.quiet_mode import QuietMode
from openpilot.sunnypilot.selfdrive.ui.robotic_sounds import REACTIVE_CHIRP_IDS, RoboticSoundPack

SAMPLE_RATE = 48000
SAMPLE_BUFFER = 4096 # (approx 100ms)
MAX_VOLUME = 1.0

AMBIENT_DB = 10.0 # DB where MIN_VOLUME is applied
DB_SCALE = 25.0 # AMBIENT_DB + DB_SCALE is where MAX_VOLUME is applied
MIN_VOLUME = 0.45

ALERT_RAMP_TIME = 4 # seconds to ramp to max volume for immediate warnings
SELFDRIVE_STATE_TIMEOUT = 5 # 5 seconds
FILTER_DT = 1. / (micd.SAMPLE_RATE / micd.FFT_SAMPLES)

VOLUME_BASE = 20
REINIT_RETRY_INTERVAL = 3.0

AudibleAlert = log.SelfdriveState.AudibleAlert
AudibleAlertSP = custom.SelfdriveStateSP.AudibleAlert


sound_list_sp: dict[int, tuple[str, int | None, float]] = {
  # AudibleAlertSP, file name, play count (none for infinite)
  AudibleAlertSP.promptSingleLow: ("prompt_single_low.wav", 1, MAX_VOLUME),
  AudibleAlertSP.promptSingleHigh: ("prompt_single_high.wav", 1, MAX_VOLUME),
}

sound_list: dict[int, tuple[str, int | None, float]] = {
  # AudibleAlert, file name, play count (none for infinite)
  AudibleAlert.engage: ("engage.wav", 1, MAX_VOLUME),
  AudibleAlert.disengage: ("disengage.wav", 1, MAX_VOLUME),
  AudibleAlert.refuse: ("refuse.wav", 1, MAX_VOLUME),

  AudibleAlert.prompt: ("warning.wav", 1, MAX_VOLUME),
  AudibleAlert.promptRepeat: ("warning.wav", None, MAX_VOLUME),
  AudibleAlert.promptDistracted: ("dm_warning.wav", None, MAX_VOLUME),

  AudibleAlert.preAlert: ("pre_alert.wav", 1, MAX_VOLUME),

  AudibleAlert.warningSoft: ("critical.wav", None, MAX_VOLUME),
  AudibleAlert.warningImmediateSystem: ("critical.wav", None, MAX_VOLUME),
  AudibleAlert.warningImmediateUser: ("dm_critical.wav", None, MAX_VOLUME),

  **sound_list_sp,
}

# sunnypilot: immediate warnings ramp up in volume, without upstream's switch to a max sound
RAMP_ALERTS = (AudibleAlert.warningImmediateSystem, AudibleAlert.warningImmediateUser)


def check_selfdrive_timeout_alert(sm):
  ss_missing = time.monotonic() - sm.recv_time['selfdriveState']

  if ss_missing > SELFDRIVE_STATE_TIMEOUT:
    if (sm['selfdriveState'].enabled or sm['selfdriveStateSP'].mads.enabled) and (ss_missing - SELFDRIVE_STATE_TIMEOUT) < 10:
      return True

  return False


class Soundd(QuietMode):
  def __init__(self):
    super().__init__()
    self.robotic_sound_pack = RoboticSoundPack(self.params, SAMPLE_RATE)

    self.load_sounds()

    self.current_alert = AudibleAlert.none
    self.current_volume = MIN_VOLUME
    self.current_sound_frame = 0

    self.ramp_start_volume = MIN_VOLUME
    self.ramp_start_time = 0.

    self.selfdrive_timeout_alert = False
    self.pending_stop = False

    self.spl_filter_weighted = FirstOrderFilter(0, 2.5, FILTER_DT, initialized=False)
    self.spl_received = False

  def load_sounds(self):
    self.loaded_sounds: dict[int, np.ndarray] = {}

    # Load all sounds
    for sound in sound_list:
      filename, play_count, volume = sound_list[sound]

      with wave.open(BASEDIR + "/openpilot/selfdrive/assets/sounds/" + filename, 'r') as wavefile:
        assert wavefile.getnchannels() == 1
        assert wavefile.getsampwidth() == 2
        assert wavefile.getframerate() == SAMPLE_RATE

        length = wavefile.getnframes()
        self.loaded_sounds[sound] = np.frombuffer(wavefile.readframes(length), dtype=np.int16).astype(np.float32) / (2**16/2)

    self.robotic_sound_pack.load()

  def load_param(self) -> None:
    prev_frame = self._frame
    super().load_param()
    if self._frame != prev_frame and self._frame % 50 == 0:
      if self.robotic_sound_pack.refresh_param():
        self.current_sound_frame = 0

  def _sound_buffer(self, alert_id: int) -> np.ndarray | None:
    """Resolve the buffer for an alert id, or None when this id has no sound loaded."""
    if alert_id == AudibleAlert.none:
      return None
    try:
      return self.robotic_sound_pack.get_buffer(alert_id, self.loaded_sounds)
    except KeyError:
      return None

  def get_sound_data(self, frames): # get "frames" worth of data from the current alert sound, looping when required

    ret = np.zeros(frames, dtype=np.float32)
    sound_data = self._sound_buffer(self.current_alert)

    if sound_data is not None:
      audible = self.should_play_sound(self.current_alert)
      num_loops = 1 if self.current_alert in REACTIVE_CHIRP_IDS else sound_list[self.current_alert][1]
      written_frames = 0

      current_sound_frame = self.current_sound_frame % len(sound_data)
      loops = self.current_sound_frame // len(sound_data)

      while written_frames < frames and (num_loops is None or loops < num_loops):
        available_frames = sound_data.shape[0] - current_sound_frame
        frames_to_write = min(available_frames, frames - written_frames)
        if audible:
          ret[written_frames:written_frames+frames_to_write] = sound_data[current_sound_frame:current_sound_frame+frames_to_write]
        written_frames += frames_to_write
        self.current_sound_frame += frames_to_write
        current_sound_frame = self.current_sound_frame % len(sound_data)
        loops = self.current_sound_frame // len(sound_data)
        if self.pending_stop and current_sound_frame == 0:
          self.current_alert = AudibleAlert.none
          self.pending_stop = False
          break

    vol = self.current_volume
    if self.robotic_sound_pack.enabled and not self.enabled and self.current_alert != AudibleAlert.none:
      vol = max(vol, 0.35)
    return ret * vol

  def callback(self, data_out: np.ndarray, frames: int, time, status) -> None:
    if status:
      cloudlog.warning(f"soundd stream over/underflow: {status}")
    data_out[:frames, 0] = self.get_sound_data(frames)

  def _note_play(self, alert_id: int) -> None:
    """Log the alert start together with the routing decision and the gain it plays at."""
    if alert_id == AudibleAlert.none:
      return

    audible = self.should_play_sound(alert_id)
    robotic = self.robotic_sound_pack.enabled and alert_id in self.robotic_sound_pack.sounds
    cloudlog.debug(f"soundd play alert={alert_id} robotic={robotic} audible={audible} gain={self.current_volume:.2f}")

  def update_alert(self, new_alert):
    current_buffer = self._sound_buffer(self.current_alert)
    current_alert_played_once = current_buffer is None or self.current_sound_frame >= len(current_buffer)
    # let looping sounds finish the current loop instead of cutting off mid tone
    if (
      new_alert == AudibleAlert.none
      and self.current_alert != AudibleAlert.none
      and self.current_alert not in REACTIVE_CHIRP_IDS
      and sound_list[self.current_alert][1] is None
    ):
      if current_alert_played_once:
        self.pending_stop = True
      else:
        self.current_alert = AudibleAlert.none
        self.current_sound_frame = 0
      return
    self.pending_stop = False
    if self.current_alert != new_alert and (new_alert != AudibleAlert.none or current_alert_played_once):
      if new_alert in RAMP_ALERTS:
        self.ramp_start_volume = self.current_volume
        self.ramp_start_time = time.monotonic()
      self.current_alert = new_alert
      self.current_sound_frame = 0
      self.robotic_sound_pack.start_alert(new_alert)
      self._note_play(new_alert)

  def get_audible_alert(self, sm):
    if sm.updated['selfdriveState']:
      new_alert = sm['selfdriveState'].alertSound.raw
      self.update_alert(new_alert)
    elif check_selfdrive_timeout_alert(sm):
      self.update_alert(AudibleAlert.warningImmediateSystem)
      self.selfdrive_timeout_alert = True
    elif self.selfdrive_timeout_alert:
      self.update_alert(AudibleAlert.none)
      self.selfdrive_timeout_alert = False

    # Trigger playful one-shot robotic chirps only when idle (never preempting safety alerts)
    if self.robotic_sound_pack.enabled and self.current_alert == AudibleAlert.none:
      chirp = self.robotic_sound_pack.detect_reactive_chirp(sm)
      if chirp is not None:
        self.update_alert(chirp)

  def calculate_volume(self, weighted_db):
    volume = ((weighted_db - AMBIENT_DB) / DB_SCALE) * (MAX_VOLUME - MIN_VOLUME) + MIN_VOLUME
    return math.pow(VOLUME_BASE, (np.clip(volume, MIN_VOLUME, MAX_VOLUME) - 1))

  def _reinit_stream(self, sd, stream):
    if stream is not None:
      with contextlib.suppress(Exception):
        stream.close()

    # reload sounddevice to reinitialize portaudio, then open the output stream
    sd._terminate()
    sd._initialize()
    new_stream = sd.OutputStream(channels=1, samplerate=SAMPLE_RATE, callback=self.callback, blocksize=SAMPLE_BUFFER)
    try:
      new_stream.start()
    except Exception:
      with contextlib.suppress(Exception):
        new_stream.close()
      raise
    cloudlog.info(f"soundd stream started: {new_stream.samplerate=} {new_stream.channels=} {new_stream.dtype=} {new_stream.device=}, {new_stream.blocksize=}")
    return new_stream

  def update_volume(self, valid: bool, sound_pressure_weighted_db: float) -> None:
    # Only adapt volume from valid mic data. With invalid (stale) soundPressure
    # we freeze instead of decaying towards MIN_VOLUME, so critical alerts can
    # never be silenced by a broken mic (https://github.com/commaai/openpilot/issues/36088)
    if not valid:
      if self.spl_received:
        cloudlog.warning("soundd: soundPressure invalid, freezing alert volume")
        self.spl_received = False
      return

    self.spl_received = True
    self.spl_filter_weighted.update(sound_pressure_weighted_db)
    # freeze volume during alerts to avoid mic feedback increasing volume
    if self.current_alert == AudibleAlert.none:
      self.current_volume = self.calculate_volume(float(self.spl_filter_weighted.x))

  def soundd_thread(self):
    # sounddevice must be imported after forking processes
    import sounddevice as sd
    micd.patch_sounddevice(sd)

    sm = messaging.SubMaster(['selfdriveState', 'selfdriveStateSP', 'soundPressure', 'userBookmark', 'bookmarkButton'])
    rk = Ratekeeper(20)
    stream = None
    last_reinit_time: float | None = None

    try:
      while True:
        if stream is None or not stream.active:
          now = time.monotonic()
          if last_reinit_time is None or (now - last_reinit_time) >= REINIT_RETRY_INTERVAL:
            last_reinit_time = now
            try:
              stream = self._reinit_stream(sd, stream)
            except Exception:
              stream = None
              cloudlog.exception("soundd failed to open stream")

        sm.update(0)

        self.load_param()

        if sm.updated['soundPressure']:
          self.update_volume(bool(sm.valid['soundPressure']), float(sm["soundPressure"].soundPressureWeightedDb))

        self.get_audible_alert(sm)

        # Ramp up immediate warning sounds over 4s
        if self.current_alert in RAMP_ALERTS:
          elapsed = time.monotonic() - self.ramp_start_time
          ramp_vol = float(np.interp(elapsed, [0, ALERT_RAMP_TIME], [self.ramp_start_volume, MAX_VOLUME]))
          self.current_volume = max(self.current_volume, ramp_vol)

        rk.keep_time()
    finally:
      if stream is not None:
        with contextlib.suppress(Exception):
          stream.close()


def main():
  s = Soundd()
  s.soundd_thread()


if __name__ == "__main__":
  main()
