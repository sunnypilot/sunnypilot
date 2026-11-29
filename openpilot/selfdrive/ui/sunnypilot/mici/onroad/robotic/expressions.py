"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from dataclasses import dataclass
from enum import Enum
import math
import random
import time

from openpilot.cereal import log
from openpilot.common.constants import CV
from openpilot.common.swaglog import cloudlog
from openpilot.selfdrive.ui.mici.onroad.alert_renderer import Alert
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.music_analyzer import MusicState
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.music_visualizer import groove_prism_color
from openpilot.selfdrive.ui.ui_state import UIStatus

AlertStatus = log.SelfdriveState.AlertStatus
EventName = log.OnroadEvent.EventName

SET_SPEED_NA = 255
KM_TO_MILE = 0.621371

# Thresholds & hold durations (seconds)
HARD_DECEL_THRESHOLD = -3.0        # m/s^2 triggers startled star eyes
SHARP_ACCEL_THRESHOLD = 2.2        # m/s^2 triggers excited boost eyes
STANDSTILL_POUT_DELAY = 8.0        # seconds at standstill before pouting
STANDSTILL_SLEEPY_DELAY = 35.0     # seconds at standstill before sleepy
MIN_TURN_SPEED_MS = 6.5            # m/s (~15 mph) min speed for passenger centrifugal feel
MIN_LAT_ACCEL_MS2 = 1.6
FULL_LAT_ACCEL_MS2 = 3.6
LAT_JERK_WEIGHT = 0.5
LAT_JERK_LOW = 400.0
LAT_JERK_HIGH = 900.0
SQUISH_ATTACK_RATE = 20.0
SQUISH_RELEASE_RATE = 3.3
SET_SPEED_SHOW_DURATION = 3.0      # seconds to show speed arc on set-speed change
ENGAGE_HAPPY_DURATION = 0.9        # seconds of joyful crescent eyes on engage
ENGAGE_SPEED_CONFIRM = 2.0         # seconds of speed readout right after happy engage
STARTLED_HOLD_DURATION = 1.5       # seconds to hold star-shock expression
BOOST_HOLD_DURATION = 1.2          # seconds to hold sharp-accel boost expression
LOVE_HOLD_DURATION = 1.6           # seconds to hold heart/pet expression
MANUAL_SPEED_PEEK_DURATION = 4.0   # seconds for swipe-up speed peek

BLINK_CLOSE_S = 0.070
BLINK_HOLD_S = 0.035
BLINK_OPEN_S = 0.130
BLINK_LID_MIN = 0.08
BLINK_LID_MAX = 0.92

REACTION_DELAY_S = 0.10

DEBUG_PARAM = "MiciRoboticDebug"


class RoboticMood(Enum):
  CRITICAL = "critical"
  DISTRACTED = "distracted"
  USER_PROMPT = "user_prompt"
  STARTLED_STARS = "startled_stars"
  LANE_CHANGE = "lane_change"
  BLIND_SPOT = "blind_spot"
  BOOKMARK_LOVE = "bookmark_love"
  HAPPY_ENGAGE = "happy_engage"
  BOOST_ACCEL = "boost_accel"
  TURN_SIGNAL = "turn_signal"
  SPEED_DISPLAY = "speed_display"
  POUT_STANDSTILL = "pout_standstill"
  SLEEPY = "sleepy"
  SHARP_TURN = "sharp_turn"
  CURVE_FOCUS = "curve_focus"
  MUSIC_GROOVE = "music_groove"
  CRUISING_HAPPY = "cruising_happy"
  IDLE_CURIOUS = "idle_curious"


class IdleAction(Enum):
  """Playful autonomous micro-behaviors during normal cruising & idle driving."""
  NONE = "none"
  HAPPY_SQUINT = "happy_squint"
  CURIOUS_LOOK = "curious_look"
  CHEEKY_WINK = "cheeky_wink"
  GROOVE_BOB = "groove_bob"
  STRETCH = "stretch"
  SETTLE = "settle"
  PERK_UP = "perk_up"
  DAYDREAM = "daydream"
  DOODLE = "doodle"
  DOUBLE_BLINK_TILT = "double_blink_tilt"


class GrooveStyle(Enum):
  """Music animations. One is picked per segment; the set reads as one character."""
  HEAD_BOB = "head_bob"
  SIDE_SWAY = "side_sway"
  JELLY = "jelly"
  SNARE_BLINK = "snare_blink"
  LOOK_AROUND = "look_around"
  ANTICIPATION_POP = "anticipation_pop"
  GLOW_PULSE = "glow_pulse"


IDLE_ACTION_DURATION = {
  IdleAction.HAPPY_SQUINT: 0.9,
  IdleAction.CURIOUS_LOOK: 1.6,
  IdleAction.CHEEKY_WINK: 0.6,
  IdleAction.GROOVE_BOB: 2.0,
  IdleAction.STRETCH: 1.8,
  IdleAction.SETTLE: 2.4,
  IdleAction.PERK_UP: 1.0,
  IdleAction.DAYDREAM: 3.4,
  IdleAction.DOODLE: 2.8,
  IdleAction.DOUBLE_BLINK_TILT: 0.9,
}

IDLE_ACTION_WEIGHTS = {
  IdleAction.HAPPY_SQUINT: 1.0,
  IdleAction.CURIOUS_LOOK: 1.2,
  IdleAction.CHEEKY_WINK: 0.7,
  IdleAction.GROOVE_BOB: 0.6,
  IdleAction.STRETCH: 0.8,
  IdleAction.SETTLE: 0.7,
  IdleAction.PERK_UP: 0.8,
  IdleAction.DAYDREAM: 0.9,
  IdleAction.DOODLE: 0.8,
  IdleAction.DOUBLE_BLINK_TILT: 1.1,
}

GROOVE_WEIGHTS = {
  GrooveStyle.HEAD_BOB: 1.2,
  GrooveStyle.SIDE_SWAY: 1.1,
  GrooveStyle.JELLY: 1.0,
  GrooveStyle.SNARE_BLINK: 0.8,
  GrooveStyle.LOOK_AROUND: 0.9,
  GrooveStyle.ANTICIPATION_POP: 0.7,
  GrooveStyle.GLOW_PULSE: 0.6,
}


def _ease_in_quad(p: float) -> float:
  p = max(0.0, min(1.0, p))
  return p * p


def _ease_out_back(p: float, s: float = 1.35) -> float:
  p = max(0.0, min(1.0, p)) - 1.0
  return p * p * ((s + 1.0) * p + s) + 1.0


def _smoothstep(edge0: float, edge1: float, x: float) -> float:
  if edge1 <= edge0:
    return 1.0 if x >= edge1 else 0.0
  p = max(0.0, min(1.0, (x - edge0) / (edge1 - edge0)))
  return p * p * (3.0 - 2.0 * p)


class MotionScheduler:
  """Weighted random picker with per-clip cooldown and no immediate repeats.

  Shared by groove and idle so the two systems cannot drift apart in behaviour. The old
  rng.choice() had no memory at all, so the same idle could repeat forever.
  """

  def __init__(self, options, rng: random.Random, weights: dict | None = None, cooldown: float = 30.0):
    self._options = list(options)
    self._rng = rng
    self._weights = {o: (weights or {}).get(o, 1.0) for o in self._options}
    self._cooldown = cooldown
    self._cooldowns = dict.fromkeys(self._options, -1e9)
    self._current = None

  @property
  def current(self):
    return self._current

  def pick(self, now: float):
    candidates = [o for o in self._options if o != self._current and now - self._cooldowns[o] >= self._cooldown]
    if not candidates:
      candidates = [o for o in self._options if o != self._current] or list(self._options)
    choice = self._rng.choices(candidates, weights=[self._weights[o] for o in candidates], k=1)[0]
    self._current = choice
    self._cooldowns[choice] = now
    return choice


class _GyroBiasEstimator:
  """Tracks the stationary yaw-gyro bias so a DC offset is not read as a permanent corner.

  An uncalibrated bias of 0.03 rad/s at 20 m/s is 0.6 m/s^2 of phantom lateral acceleration,
  which is a third of the squish deadband.
  """

  def __init__(self):
    self.bias = 0.0
    self._seeded = False

  def correct(self, yaw_rate: float, v_ego: float, dt: float) -> float:
    if v_ego < 0.5:
      if not self._seeded:
        self.bias = yaw_rate
        self._seeded = True
      elif dt > 0.0:
        self.bias += (yaw_rate - self.bias) * min(1.0, dt / 2.0)
    return yaw_rate - self.bias


_GYRO_BIAS = _GyroBiasEstimator()


class EyeGlyph(Enum):
  ROUND_RECT = "round_rect"
  STAR = "star"
  HEART = "heart"
  CRESCENT = "crescent"
  ARROW_LEFT = "arrow_left"
  ARROW_RIGHT = "arrow_right"
  LASER_ALERT = "laser_alert"
  SPARKLE_BOOST = "sparkle_boost"


class MouthGlyph(Enum):
  NONE = "none"
  SMILE = "smile"
  BIG_GRIN = "big_grin"
  FROWN = "frown"
  SURPRISED = "surprised"


# Dynamic status & mood palette (RGB tuples)
PALETTE = {
  "engaged": (64, 240, 226),        # EMO vibrant cyan-emerald
  "lat_only": (255, 212, 178),      # Reference-video warm peach
  "long_only": (92, 198, 255),      # Sky cyan
  "disengaged": (218, 232, 248),    # Soft ice white
  "override": (255, 196, 68),       # Warm amber
  "boost": (76, 178, 255),          # Electric boost blue
  "prompt": (255, 125, 20),         # Vivid orange
  "critical": (255, 38, 48),        # Alert red
  "love": (255, 112, 168),          # Rose pink
}


@dataclass
class EyeTarget:
  width: float = 104.0
  height: float = 112.0
  roundness: float = 0.62       # Bubbly chunky squircle
  top_lid: float = 0.0          # 0..1 fraction covered from top
  bottom_lid: float = 0.0       # 0..1 fraction covered from bottom
  top_slant: float = 0.0        # degrees (+ = angry/inward, - = sad/outward)
  gaze_x: float = 0.0           # px shift (-42..+42)
  gaze_y: float = 0.0           # px shift (-22..+22)
  bounce_y: float = 0.0         # vertical expressiveness offset
  tilt_y: float = 0.0           # vertical asymmetry between left & right eye (playful head tilt)
  scale_x: float = 1.0          # squash-and-stretch horizontal multiplier
  scale_y: float = 1.0          # squash-and-stretch vertical multiplier
  wink_right: bool = False      # cute asymmetric wink on bookmark or cheeky idle wink
  squish_force: float = 0.0     # -1..+1 centrifugal push (-1 left wall, +1 right wall)
  pitch_offset_y: float = 0.0   # px vertical bob from pitch / pitch-rate (bumps, hills, dive)
  glyph: EyeGlyph = EyeGlyph.ROUND_RECT
  mouth: MouthGlyph = MouthGlyph.NONE
  color: tuple[int, int, int] = PALETTE["engaged"]
  pulse_speed: float = 0.0      # Hz for alert pulsing
  blind_spot_side: int = 0      # -1 left, +1 right, 0 none
  blinker_side: int = 0         # -1 left, +1 right, 0 none
  show_speed_lines: bool = False
  show_zzz: bool = False
  show_hearts: bool = False


@dataclass
class DrivingSnapshot:
  """Pure-data snapshot of driving signals for deterministic mood evaluation & testing."""
  started: bool = True
  engaged: bool = False
  status: UIStatus = UIStatus.DISENGAGED
  v_ego: float = 0.0            # m/s
  a_ego: float = 0.0            # m/s^2
  standstill: bool = False
  steering_angle_deg: float = 0.0
  yaw_rate: float = 0.0         # rad/s (+ = turning left -> centrifugal push right)
  pitch_rad: float = 0.0        # rad (+ = nose up / hill climb)
  pitch_rate: float = 0.0       # rad/s (bumps, crests, braking dive)
  curvature: float = 0.0        # rad/m fallback for centrifugal accel
  set_speed_kph: float = SET_SPEED_NA
  is_metric: bool = False
  left_blinker: bool = False
  right_blinker: bool = False
  left_blindspot: bool = False
  right_blindspot: bool = False
  pre_lane_change_left: bool = False
  pre_lane_change_right: bool = False
  lane_change: bool = False
  lane_change_blocked: bool = False
  dm_alert_level: int = 0       # 0=none, 1=warn, 2=critical
  alert: Alert | None = None
  music: MusicState | None = None


class RoboticMoodEngine:
  """Priority-based EMO-inspired mood & lively autonomous personality state machine."""

  def __init__(self, rng: random.Random | None = None, params=None):
    self._rng = rng or random.Random()
    self._params = params
    self._debug_frame = 0
    self.mood: RoboticMood = RoboticMood.IDLE_CURIOUS
    self.idle_action: IdleAction = IdleAction.NONE
    self.showing_speed: bool = False
    self.speed_reason: str = ""  # "set_speed", "engage", "peek"
    self.cruising_smoothly: bool = False

    self._prev_engaged: bool = False
    self._prev_set_speed: float = SET_SPEED_NA
    self._standstill_since: float | None = None
    self._last_lane_dir: int = 0  # -1 left, +1 right

    # Hold / effect timers (monotonic timestamps)
    self._startled_until: float = 0.0
    self._boost_until: float = 0.0
    self._love_until: float = 0.0
    self._love_wink: bool = False
    self._happy_engage_until: float = 0.0
    self._speed_display_until: float = 0.0

    # Blink, gaze, and playful idle personality schedulers
    now = time.monotonic()
    self._next_blink_at: float = now + self._rng.uniform(1.8, 3.6)
    self._blink_start_at: float = now - 999.0
    self._double_blink_pending: bool = False

    self._next_glance_at: float = now + self._rng.uniform(2.5, 7.0)
    self._idle_gaze_x: float = 0.0
    self._idle_gaze_y: float = 0.0
    self._idle_tilt_y: float = 0.0

    self._next_idle_action_at: float = now + self._rng.uniform(2.2, 3.8)
    self._idle_action_until: float = 0.0
    self._idle_action_dir: float = 1.0

    self._idle_scheduler = MotionScheduler(
      [a for a in IdleAction if a is not IdleAction.NONE], self._rng,
      weights=IDLE_ACTION_WEIGHTS, cooldown=30.0,
    )
    self._groove_scheduler = MotionScheduler(list(GrooveStyle), self._rng, weights=GROOVE_WEIGHTS, cooldown=24.0)
    self._groove_style: GrooveStyle = GrooveStyle.HEAD_BOB
    self._groove_switch_at: float = 0.0
    self._groove_intensity: float = 0.0

    self._prev_update_t: float | None = None
    self._prev_abs_lat: float = 0.0
    self._squish_shown: float = 0.0

    self._love_from: float = 0.0

  def trigger_love(self, now: float | None = None, wink: bool = False) -> None:
    t = time.monotonic() if now is None else now
    self._love_from = t + REACTION_DELAY_S
    self._love_until = self._love_from + LOVE_HOLD_DURATION
    self._love_wink = wink

  def trigger_speed_peek(self, now: float | None = None) -> None:
    t = time.monotonic() if now is None else now
    self._speed_display_until = max(self._speed_display_until, t + MANUAL_SPEED_PEEK_DURATION)
    self.speed_reason = "peek"

  def trigger_startled(self, now: float | None = None) -> None:
    t = time.monotonic() if now is None else now
    self._startled_until = max(self._startled_until, t + STARTLED_HOLD_DURATION)

  def trigger_boost(self, now: float | None = None) -> None:
    t = time.monotonic() if now is None else now
    self._boost_until = max(self._boost_until, t + BOOST_HOLD_DURATION)

  def _status_color(self, snap: DrivingSnapshot) -> tuple[int, int, int]:
    if snap.status == UIStatus.ENGAGED:
      return PALETTE["engaged"]
    if snap.status == UIStatus.LAT_ONLY:
      return PALETTE["lat_only"]
    if snap.status == UIStatus.LONG_ONLY:
      return PALETTE["long_only"]
    if snap.status == UIStatus.OVERRIDE:
      return PALETTE["override"]
    return PALETTE["disengaged"]

  def _update_blink_and_personality(self, now: float, sleepy: bool) -> tuple[float, float, float]:
    """Returns (blink_closure, squash_x, stretch_y) and advances idle glances & micro-actions."""
    blink_closure = 0.0
    squash_x = 1.0
    stretch_y = 1.0

    close_s = BLINK_CLOSE_S * (2.2 if sleepy else 1.0)
    hold_s = BLINK_HOLD_S * (2.0 if sleepy else 1.0)
    open_s = BLINK_OPEN_S * (1.8 if sleepy else 1.0)
    blink_total = close_s + hold_s + open_s

    elapsed = now - self._blink_start_at
    if 0.0 <= elapsed <= blink_total:
      if elapsed <= close_s:
        blink_closure = _ease_in_quad(elapsed / close_s)
        squash_x = 1.0 + 0.10 * blink_closure
        stretch_y = 1.0 - 0.08 * blink_closure
      elif elapsed <= close_s + hold_s:
        blink_closure = 1.0
        squash_x = 1.10
        stretch_y = 0.92
      else:
        open_p = (elapsed - close_s - hold_s) / open_s
        raw = 1.0 - _ease_out_back(open_p)
        pop = max(0.0, -raw)
        blink_closure = max(0.0, raw)
        squash_x = (1.0 + 0.10 * blink_closure) * (1.0 - 0.06 * pop)
        stretch_y = (1.0 - 0.08 * blink_closure) * (1.0 + 0.05 * pop)
    elif now >= self._next_blink_at:
      self._blink_start_at = now
      if not sleepy and not self._double_blink_pending and self._rng.random() < 0.25:
        self._double_blink_pending = True
        self._next_blink_at = now + blink_total + 0.12
      else:
        self._double_blink_pending = False
        lo, hi = (1.8, 3.6) if sleepy else (2.4, 6.5)
        self._next_blink_at = now + blink_total + self._rng.uniform(lo, hi)

    if now >= self._next_glance_at:
      roll = self._rng.random()
      if roll < 0.34:
        self._idle_gaze_x = 0.0
        self._idle_gaze_y = 0.0
        self._idle_tilt_y = 0.0
      else:
        self._idle_gaze_x = self._rng.uniform(-30.0, 30.0)
        self._idle_gaze_y = self._rng.uniform(-10.0, 8.0)
        self._idle_tilt_y = self._rng.uniform(-7.0, 7.0)
      self._next_glance_at = now + self._rng.uniform(2.5, 7.0)

    if now >= self._idle_action_until:
      self.idle_action = IdleAction.NONE
      if not sleepy and now >= self._next_idle_action_at:
        choice = self._idle_scheduler.pick(now)
        self.idle_action = choice
        self._idle_action_dir = -1.0 if self._rng.random() < 0.5 else 1.0
        self._idle_action_until = now + IDLE_ACTION_DURATION[choice]
        self._next_idle_action_at = self._idle_action_until + self._rng.uniform(6.0, 18.0)

    return blink_closure, squash_x, stretch_y

  def update(self, snap: DrivingSnapshot, now: float | None = None) -> EyeTarget:
    t = time.monotonic() if now is None else now
    dt = 0.0 if self._prev_update_t is None else max(0.0, min(0.5, t - self._prev_update_t))
    self._prev_update_t = t

    # Track standstill duration
    if snap.standstill or not snap.started:
      if self._standstill_since is None:
        self._standstill_since = t
    else:
      self._standstill_since = None
    standstill_dur = (t - self._standstill_since) if self._standstill_since is not None else 0.0

    # Track engagement rising edge
    if snap.engaged and not self._prev_engaged:
      self._happy_engage_until = t + ENGAGE_HAPPY_DURATION
      self._speed_display_until = max(
        self._speed_display_until,
        t + ENGAGE_HAPPY_DURATION + ENGAGE_SPEED_CONFIRM,
      )
      self.speed_reason = "engage"
    self._prev_engaged = snap.engaged

    # Track set-speed change while cruise is set
    cruise_set = 0 < snap.set_speed_kph < SET_SPEED_NA
    if cruise_set and snap.set_speed_kph != self._prev_set_speed and self._prev_set_speed != SET_SPEED_NA:
      self._speed_display_until = max(self._speed_display_until, t + SET_SPEED_SHOW_DURATION)
      self.speed_reason = "set_speed"
    self._prev_set_speed = snap.set_speed_kph

    # Track startling events & sharp acceleration
    if snap.a_ego < HARD_DECEL_THRESHOLD or snap.lane_change_blocked:
      self._startled_until = max(self._startled_until, t + STARTLED_HOLD_DURATION)
    elif snap.a_ego > SHARP_ACCEL_THRESHOLD and not snap.standstill:
      self._boost_until = max(self._boost_until, t + BOOST_HOLD_DURATION)

    # Track lane change direction
    if snap.pre_lane_change_left:
      self._last_lane_dir = -1
    elif snap.pre_lane_change_right:
      self._last_lane_dir = 1
    elif not snap.lane_change:
      self._last_lane_dir = 0

    blinker_side = -1 if snap.left_blinker else (1 if snap.right_blinker else 0)

    bsm_side = 0
    if snap.left_blindspot and (snap.left_blinker or snap.pre_lane_change_left):
      bsm_side = -1
    elif snap.right_blindspot and (snap.right_blinker or snap.pre_lane_change_right):
      bsm_side = 1
    elif snap.left_blindspot and not snap.standstill:
      bsm_side = -1
    elif snap.right_blindspot and not snap.standstill:
      bsm_side = 1

    self.cruising_smoothly = snap.engaged and not snap.standstill and abs(snap.a_ego) < 0.8

    # Evaluate mood priority
    alert = snap.alert
    alert_status = alert.status if alert is not None else -1
    alert_type = alert.alert_type if alert is not None else ""
    is_dm_alert = snap.dm_alert_level >= 1 or "Distracted" in alert_type or "Unresponsive" in alert_type

    self.showing_speed = False

    # Compute pure horizontal centrifugal force (-1 = pushed left, +1 = pushed right).
    # In openpilot FRD frame, yaw_rate > 0 is a RIGHT turn, which pushes a passenger to the LEFT (-1).
    # Only triggers on sharper / higher-speed turns (v_ego >= 6.5 m/s and |lat_accel| >= 1.8 m/s^2).
    effective_yaw = snap.yaw_rate
    if abs(effective_yaw) < 1e-4 and abs(snap.curvature) > 1e-5:
      effective_yaw = snap.v_ego * snap.curvature

    squish_force = 0.0
    target_squish = 0.0
    jerk = 0.0
    abs_lat = 0.0
    if not snap.standstill and snap.v_ego >= MIN_TURN_SPEED_MS:
      lat_accel = -snap.v_ego * effective_yaw  # opposite side of the turn
      abs_lat = abs(lat_accel)
      if abs_lat >= MIN_LAT_ACCEL_MS2:
        base = _smoothstep(MIN_LAT_ACCEL_MS2, FULL_LAT_ACCEL_MS2, abs_lat)
        if dt > 1e-4:
          jerk = abs(abs_lat - self._prev_abs_lat) / dt
        jerk_term = LAT_JERK_WEIGHT * _smoothstep(LAT_JERK_LOW, LAT_JERK_HIGH, jerk)
        mag = min(1.0, base + jerk_term)
        target_squish = mag if lat_accel > 0 else -mag
    self._prev_abs_lat = abs_lat

    delta = target_squish - self._squish_shown
    if dt <= 0.0:
      step = abs(delta)
    elif abs(target_squish) < abs(self._squish_shown):
      step = SQUISH_RELEASE_RATE * dt
    else:
      step = SQUISH_ATTACK_RATE * dt
    self._squish_shown += max(-step, min(step, delta))
    squish_force = self._squish_shown

    self._log_squish_debug(snap, abs_lat, jerk, effective_yaw, squish_force)

    if alert is not None and alert_status == AlertStatus.critical:
      self.mood = RoboticMood.CRITICAL
    elif is_dm_alert:
      self.mood = RoboticMood.DISTRACTED
    elif alert is not None and alert_status == AlertStatus.userPrompt:
      self.mood = RoboticMood.USER_PROMPT
    elif t < self._startled_until:
      self.mood = RoboticMood.STARTLED_STARS
    elif snap.pre_lane_change_left or snap.pre_lane_change_right or snap.lane_change:
      self.mood = RoboticMood.LANE_CHANGE
    elif bsm_side != 0 and blinker_side != 0:
      self.mood = RoboticMood.BLIND_SPOT
    elif self._love_from <= t < self._love_until:
      self.mood = RoboticMood.BOOKMARK_LOVE
    elif t < self._happy_engage_until:
      self.mood = RoboticMood.HAPPY_ENGAGE
    elif t < self._speed_display_until and snap.started:
      self.mood = RoboticMood.SPEED_DISPLAY
      self.showing_speed = True
    elif t < self._boost_until:
      self.mood = RoboticMood.BOOST_ACCEL
    elif blinker_side != 0:
      self.mood = RoboticMood.TURN_SIGNAL
    elif abs(squish_force) >= 0.35:
      self.mood = RoboticMood.SHARP_TURN
    elif abs(squish_force) >= 0.12:
      self.mood = RoboticMood.CURVE_FOCUS
    elif snap.started and snap.music is not None and snap.music.is_music and alert is None:
      self.mood = RoboticMood.MUSIC_GROOVE
    elif not snap.started or standstill_dur >= STANDSTILL_SLEEPY_DELAY:
      self.mood = RoboticMood.SLEEPY
    elif standstill_dur >= STANDSTILL_POUT_DELAY:
      self.mood = RoboticMood.POUT_STANDSTILL
    elif snap.engaged:
      self.mood = RoboticMood.CRUISING_HAPPY
    else:
      self.mood = RoboticMood.IDLE_CURIOUS

    base_color = self._status_color(snap)
    blink, squash_x, stretch_y = self._update_blink_and_personality(t, sleepy=(self.mood == RoboticMood.SLEEPY))

    energy = 1.0 + min(0.55, snap.v_ego / 35.0)
    bus_phase = t * 2.2 * energy
    breath = math.sin(bus_phase) * 0.72 + math.sin(bus_phase * 0.5 + 0.9) * 0.28
    breathe_y = breath * 6.5
    breathe_scale = 1.0 + 0.032 * breath
    micro_drift_x = math.sin(bus_phase * 0.33) * 5.0

    # Steering-coupled gaze (clamped to [-40, +40])
    steer_gaze = max(-40.0, min(40.0, -snap.steering_angle_deg * 0.78))

    target = EyeTarget(
      color=base_color,
      bounce_y=breathe_y,
      scale_x=squash_x * breathe_scale,
      scale_y=stretch_y * (2.0 - breathe_scale),
      squish_force=squish_force,
      pitch_offset_y=0.0,
      blind_spot_side=bsm_side,
      blinker_side=blinker_side,
    )

    if self.mood == RoboticMood.CRITICAL:
      target.glyph = EyeGlyph.LASER_ALERT
      target.color = PALETTE["critical"]
      target.width = 114.0
      target.height = 84.0
      target.roundness = 0.42
      target.top_lid = 0.28
      target.top_slant = 18.0
      target.pulse_speed = 5.5
      target.bounce_y = math.sin(t * 28.0) * 3.5

    elif self.mood == RoboticMood.DISTRACTED:
      target.color = PALETTE["prompt"]
      target.width = 108.0
      target.height = 96.0
      target.roundness = 0.48
      target.top_lid = 0.32
      target.top_slant = 12.0
      target.gaze_x = math.sin(t * 5.2) * 18.0
      target.mouth = MouthGlyph.FROWN
      target.pulse_speed = 2.5

    elif self.mood == RoboticMood.USER_PROMPT:
      target.color = PALETTE["prompt"]
      target.width = 108.0
      target.height = 120.0
      target.top_lid = 0.06
      target.top_slant = -6.0
      target.gaze_x = micro_drift_x
      target.pulse_speed = 1.8

    elif self.mood == RoboticMood.STARTLED_STARS:
      target.glyph = EyeGlyph.STAR
      target.color = PALETTE["override"]
      target.width = 114.0
      target.height = 114.0
      target.mouth = MouthGlyph.SURPRISED
      target.bounce_y = math.sin(t * 26.0) * 6.0
      target.scale_x = 1.0 + 0.08 * math.sin(t * 22.0)
      target.scale_y = 1.0 - 0.08 * math.sin(t * 22.0)

    elif self.mood == RoboticMood.LANE_CHANGE:
      direction = -1 if snap.pre_lane_change_left else (1 if snap.pre_lane_change_right else self._last_lane_dir or 1)
      target.glyph = EyeGlyph.ARROW_LEFT if direction < 0 else EyeGlyph.ARROW_RIGHT
      target.gaze_x = direction * 32.0 + math.sin(t * 6.5) * 5.0
      target.height = 106.0
      target.top_lid = 0.10
      target.tilt_y = direction * 7.0
      target.mouth = MouthGlyph.SMILE

    elif self.mood == RoboticMood.BLIND_SPOT:
      target.color = PALETTE["override"]
      target.gaze_x = bsm_side * 38.0
      target.height = 102.0
      target.top_lid = 0.22
      target.top_slant = 9.0
      target.pulse_speed = 3.2

    elif self.mood == RoboticMood.BOOKMARK_LOVE:
      target.glyph = EyeGlyph.HEART
      target.color = PALETTE["love"]
      target.width = 114.0
      target.height = 114.0
      target.wink_right = self._love_wink
      target.mouth = MouthGlyph.BIG_GRIN
      target.bounce_y = -abs(math.sin(t * 10.5)) * 15.0
      target.show_hearts = True

    elif self.mood == RoboticMood.HAPPY_ENGAGE:
      target.glyph = EyeGlyph.CRESCENT
      target.color = PALETTE["engaged"]
      target.width = 116.0
      target.height = 100.0
      target.mouth = MouthGlyph.BIG_GRIN
      target.bounce_y = -abs(math.sin(t * 9.5)) * 16.0

    elif self.mood == RoboticMood.BOOST_ACCEL:
      target.glyph = EyeGlyph.SPARKLE_BOOST
      target.color = PALETTE["boost"]
      target.width = 116.0
      target.height = 120.0
      target.gaze_y = -7.0
      target.mouth = MouthGlyph.BIG_GRIN
      target.bounce_y = math.sin(t * 18.0) * 5.0
      target.show_speed_lines = True

    elif self.mood == RoboticMood.TURN_SIGNAL:
      beat = 0.5 + 0.5 * math.sin(t * 8.4)
      target.gaze_x = blinker_side * (22.0 + 14.0 * beat)
      target.tilt_y = blinker_side * 8.0
      target.width = 106.0
      target.height = 108.0
      target.top_lid = 0.08
      target.mouth = MouthGlyph.SMILE

    elif self.mood == RoboticMood.POUT_STANDSTILL:
      target.width = 98.0
      target.height = 84.0
      target.roundness = 0.34
      target.top_lid = 0.26 + 0.05 * math.sin(t * 1.8)
      target.gaze_x = self._idle_gaze_x * 0.75 + micro_drift_x
      target.gaze_y = 6.0
      target.tilt_y = self._idle_tilt_y * 0.7
      target.mouth = MouthGlyph.FROWN

    elif self.mood == RoboticMood.SLEEPY:
      target.width = 104.0
      target.height = 76.0
      target.roundness = 0.45
      target.top_lid = 0.60 + 0.06 * math.sin(t * 1.5)
      target.bottom_lid = 0.14
      target.gaze_y = 8.0
      target.gaze_x = math.sin(t * 0.7) * 8.0
      target.bounce_y = math.sin(t * 1.5) * 6.0
      target.show_zzz = True

    elif self.mood == RoboticMood.SHARP_TURN:
      intensity = abs(squish_force)
      push_dir = 1.0 if squish_force >= 0 else -1.0
      target.squish_force = push_dir * intensity
      target.width = 108.0
      target.height = 104.0
      target.top_lid = 0.10 + 0.14 * intensity
      target.top_slant = 5.0 + 7.0 * intensity
      target.gaze_x = push_dir * 12.0  # squish renderer handles primary wall slide
      target.gaze_y = 0.0
      target.tilt_y = push_dir * (8.0 + 8.0 * intensity)
      target.mouth = MouthGlyph.SURPRISED if intensity >= 0.55 else MouthGlyph.SMILE

    elif self.mood == RoboticMood.CURVE_FOCUS:
      intensity = abs(squish_force)
      push_dir = 1.0 if squish_force >= 0 else -1.0
      target.squish_force = push_dir * intensity
      target.width = 106.0
      target.height = 106.0
      target.top_lid = 0.08
      target.gaze_x = push_dir * 8.0
      target.gaze_y = 0.0
      target.tilt_y = push_dir * (5.0 + 6.0 * intensity)
      target.mouth = MouthGlyph.SMILE

    elif self.mood == RoboticMood.MUSIC_GROOVE:
      m = snap.music or MusicState()
      self._groove_intensity = 0.45 + 0.55 * _smoothstep(0.30, 0.80, m.confidence)
      if t >= self._groove_switch_at:
        self._groove_style = self._groove_scheduler.pick(t)
        self._groove_switch_at = t + max(8.0, 32.0 * 60.0 / max(60.0, m.bpm))
      self._apply_groove(target, t, m)

    elif self.mood == RoboticMood.CRUISING_HAPPY:
      target.width = 106.0
      target.height = 114.0
      target.mouth = MouthGlyph.SMILE
      target.gaze_x = steer_gaze * 0.35 + self._idle_gaze_x * 0.65 + micro_drift_x
      target.gaze_y = self._idle_gaze_y * 0.65
      target.tilt_y = self._idle_tilt_y * 0.75 + math.sin(t * 1.6) * 3.0
      self._apply_idle_action(target, t)

    else:  # IDLE_CURIOUS or SPEED_DISPLAY fallback
      target.width = 104.0
      target.height = 110.0
      target.mouth = MouthGlyph.SMILE
      target.gaze_x = self._idle_gaze_x + micro_drift_x
      target.gaze_y = self._idle_gaze_y
      target.tilt_y = self._idle_tilt_y + math.sin(t * 1.4) * 3.0
      self._apply_idle_action(target, t)

    if target.glyph == EyeGlyph.ROUND_RECT and not target.wink_right and blink > 0.0:
      cover = BLINK_LID_MIN + (BLINK_LID_MAX - BLINK_LID_MIN) * blink
      target.top_lid = max(target.top_lid, 0.55 * cover)
      target.bottom_lid = max(target.bottom_lid, 0.45 * cover)

    return target

  def _log_squish_debug(self, snap: DrivingSnapshot, abs_lat: float, jerk: float, yaw_rate: float, squish_force: float) -> None:
    """Param-gated trace so the squish thresholds get set from a real drive, not a guess."""
    if self._params is None:
      return
    self._debug_frame += 1
    if self._debug_frame % 60 != 0:
      return
    try:
      if not self._params.get_bool(DEBUG_PARAM):
        return
      cloudlog.info(f"MICI squish lat={abs_lat:.2f} jerk={jerk:.0f} yaw={yaw_rate:.3f} bias={_GYRO_BIAS.bias:.4f} squish={squish_force:.2f} v={snap.v_ego:.1f}")
    except Exception:
      self._params = None

  def _apply_groove(self, target: EyeTarget, t: float, m: MusicState) -> None:
    """Render the currently scheduled groove variant, intensity-scaled by detector confidence."""
    style = self._groove_style
    beat = m.beat_pulse
    phase = m.groove_phase
    sway = math.sin(phase)
    amp = self._groove_intensity

    target.color = groove_prism_color(t)
    target.mouth = MouthGlyph.BIG_GRIN
    target.width = 108.0
    target.height = 112.0

    if style is GrooveStyle.HEAD_BOB:
      target.bounce_y = (-13.0 * beat - abs(sway) * 4.0 - 6.0) * amp
      target.gaze_x = sway * 8.0 * amp
      target.gaze_y = -6.0 - 5.0 * beat * amp
      target.scale_x = 1.0 + 0.05 * beat * amp
      target.scale_y = 1.0 - 0.04 * beat * amp
      if beat > 0.58:
        target.glyph = EyeGlyph.CRESCENT
    elif style is GrooveStyle.SIDE_SWAY:
      target.bounce_y = -abs(sway) * 5.0 * amp - 4.0
      target.gaze_x = sway * 24.0 * amp
      target.tilt_y = sway * 14.0 * amp
      target.scale_x = 1.0 - 0.06 * abs(sway) * amp
      target.scale_y = 1.0 + 0.05 * abs(sway) * amp
    elif style is GrooveStyle.JELLY:
      target.height = 116.0
      target.scale_x = 1.0 + 0.13 * beat * amp
      target.scale_y = 1.0 - 0.11 * beat * amp
      target.bounce_y = -8.0 * beat * amp
      target.gaze_y = -4.0
    elif style is GrooveStyle.SNARE_BLINK:
      half = math.sin(phase * 0.5)
      target.height = 110.0
      target.gaze_x = sway * 10.0 * amp
      target.bounce_y = -abs(half) * 7.0 * amp
      target.glyph = EyeGlyph.CRESCENT if half > 0.6 else EyeGlyph.ROUND_RECT
    elif style is GrooveStyle.LOOK_AROUND:
      look = math.sin(phase * 0.5)
      target.gaze_x = look * 26.0 * amp
      target.tilt_y = look * 10.0 * amp
      target.bounce_y = -6.0 * beat * amp
    elif style is GrooveStyle.ANTICIPATION_POP:
      cycle = (phase / math.tau) % 1.0
      if cycle < 0.75:
        build = cycle / 0.75
        target.scale_y = 1.0 - 0.12 * build * amp
        target.scale_x = 1.0 + 0.10 * build * amp
        target.bounce_y = 6.0 * build * amp
      else:
        pop = math.sin((cycle - 0.75) / 0.25 * math.pi)
        target.scale_y = 1.0 + 0.16 * pop * amp
        target.scale_x = 1.0 - 0.12 * pop * amp
        target.bounce_y = -18.0 * pop * amp
    elif style is GrooveStyle.GLOW_PULSE:
      target.height = 110.0
      target.scale_x = 1.0 + 0.04 * beat * amp
      target.scale_y = 1.0 + 0.04 * beat * amp
      target.gaze_y = -4.0 - 3.0 * m.energy
      target.color = groove_prism_color(t * 0.6)

  def _apply_idle_action(self, target: EyeTarget, t: float) -> None:
    """Layer bubbly autonomous micro-behaviors onto normal cruising/idle states."""
    if self.idle_action == IdleAction.HAPPY_SQUINT:
      target.glyph = EyeGlyph.CRESCENT
      target.mouth = MouthGlyph.BIG_GRIN
      target.bounce_y = -abs(math.sin(t * 9.0)) * 12.0
    elif self.idle_action == IdleAction.CURIOUS_LOOK:
      target.gaze_x = self._idle_action_dir * 34.0
      target.gaze_y = -6.0
      target.tilt_y = self._idle_action_dir * 10.0
      target.height = 118.0
    elif self.idle_action == IdleAction.CHEEKY_WINK:
      target.wink_right = True
      target.mouth = MouthGlyph.BIG_GRIN
      target.tilt_y = 6.0
      target.bounce_y = -8.0
    elif self.idle_action == IdleAction.GROOVE_BOB:
      target.bounce_y = math.sin(t * 7.2) * 11.0
      target.tilt_y = math.sin(t * 3.6) * 8.0
      target.mouth = MouthGlyph.BIG_GRIN
    elif self.idle_action == IdleAction.STRETCH:
      s = math.sin(t * 3.0)
      target.scale_y = 1.0 + 0.12 * s
      target.scale_x = 1.0 - 0.09 * s
      target.bounce_y = -10.0 * abs(s)
      target.mouth = MouthGlyph.SMILE
    elif self.idle_action == IdleAction.SETTLE:
      target.top_lid = 0.34
      target.height = 92.0
      target.bounce_y = 6.0
      target.mouth = MouthGlyph.SMILE
    elif self.idle_action == IdleAction.PERK_UP:
      target.width = 112.0
      target.height = 122.0
      target.gaze_x = math.sin(t * 11.0) * 16.0
      target.gaze_y = -8.0
      target.mouth = MouthGlyph.SURPRISED
    elif self.idle_action == IdleAction.DAYDREAM:
      target.gaze_x = 26.0 + math.sin(t * 0.9) * 4.0
      target.gaze_y = -10.0 - math.sin(t * 0.6) * 3.0
      target.tilt_y = 7.0
      target.top_lid = 0.16
      target.mouth = MouthGlyph.SMILE
    elif self.idle_action == IdleAction.DOODLE:
      ang = t * 3.4
      target.gaze_x = math.cos(ang) * 20.0
      target.gaze_y = math.sin(ang * 2.0) * 8.0
      target.mouth = MouthGlyph.SMILE
    elif self.idle_action == IdleAction.DOUBLE_BLINK_TILT:
      target.tilt_y = 5.0
      target.top_lid = max(target.top_lid, 0.30)
      target.mouth = MouthGlyph.SMILE


def snapshot_from_ui_state(ui_state, alert: Alert | None) -> DrivingSnapshot:
  """Build a DrivingSnapshot safely from ui_state.sm."""
  sm = ui_state.sm
  cs = sm["carState"]
  controls = sm["controlsState"]
  dm = sm["driverMonitoringState"]
  events = sm["onroadEvents"]

  v_cruise_cluster = cs.vCruiseCluster
  set_speed_kph = controls.deprecated.vCruise if v_cruise_cluster == 0.0 else v_cruise_cluster

  pre_left = any(e.name == EventName.preLaneChangeLeft for e in events)
  pre_right = any(e.name == EventName.preLaneChangeRight for e in events)
  lane_change = any(e.name == EventName.laneChange for e in events)
  lane_blocked = any(e.name == EventName.laneChangeBlocked for e in events)

  v_ego_cluster = cs.vEgoCluster
  v_ego = v_ego_cluster if v_ego_cluster != 0.0 else cs.vEgo

  # Extract pitch, pitch rate, and yaw rate from modelV2 orientation + gyroscope (104 Hz)
  yaw_rate = 0.0
  pitch_rad = 0.0
  pitch_rate = 0.0
  if sm.valid.get("modelV2"):
    mv2 = sm["modelV2"]
    if len(mv2.orientation.y) > 0:
      pitch_rad = float(mv2.orientation.y[0])
    if len(mv2.orientationRate.y) > 0 and len(mv2.orientationRate.z) > 0:
      pitch_rate = float(mv2.orientationRate.y[0])
      yaw_rate = float(mv2.orientationRate.z[0])
  if sm.valid.get("gyroscope"):
    gyro_msg = sm["gyroscope"]
    gyro_which = gyro_msg.which()
    gv = gyro_msg.gyroUncalibrated.v if gyro_which == "gyroUncalibrated" else (gyro_msg.gyro.v if gyro_which == "gyro" else ())
    if len(gv) >= 3:
      # Blend crisp high-rate gyro directly with model orientation rate
      pitch_rate = 0.5 * pitch_rate + 0.5 * float(gv[1]) if pitch_rate != 0.0 else float(gv[1])
      yaw_rate = 0.5 * yaw_rate + 0.5 * float(gv[2]) if yaw_rate != 0.0 else float(gv[2])

  yaw_rate = _GYRO_BIAS.correct(yaw_rate, max(0.0, float(v_ego)), 1.0 / 60.0)

  return DrivingSnapshot(
    started=ui_state.started,
    engaged=ui_state.engaged,
    status=ui_state.status,
    v_ego=max(0.0, float(v_ego)),
    a_ego=float(cs.aEgo),
    standstill=bool(cs.standstill),
    steering_angle_deg=float(cs.steeringAngleDeg),
    yaw_rate=yaw_rate,
    pitch_rad=pitch_rad,
    pitch_rate=pitch_rate,
    curvature=float(controls.curvature) if sm.valid.get("controlsState") else 0.0,
    set_speed_kph=float(set_speed_kph),
    is_metric=bool(ui_state.is_metric),
    left_blinker=bool(cs.leftBlinker),
    right_blinker=bool(cs.rightBlinker),
    left_blindspot=bool(cs.leftBlindspot),
    right_blindspot=bool(cs.rightBlindspot),
    pre_lane_change_left=pre_left,
    pre_lane_change_right=pre_right,
    lane_change=lane_change,
    lane_change_blocked=lane_blocked,
    dm_alert_level=int(dm.alertLevel.raw) if sm.valid["driverMonitoringState"] else 0,
    alert=alert,
  )


def display_speed_and_set_speed(snap: DrivingSnapshot) -> tuple[int, int | None]:
  """Convert current speed and cruise set speed to display units (mph or km/h)."""
  speed_conv = CV.MS_TO_KPH if snap.is_metric else CV.MS_TO_MPH
  cur_speed = round(max(0.0, snap.v_ego * speed_conv))
  if 0 < snap.set_speed_kph < SET_SPEED_NA:
    set_val = snap.set_speed_kph if snap.is_metric else snap.set_speed_kph * KM_TO_MILE
    return cur_speed, round(set_val)
  return cur_speed, None
