"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from enum import Enum
import math
import random
import time

from openpilot.cereal import log
from openpilot.common.constants import CV
from openpilot.common.swaglog import cloudlog
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.animations import (
  GROOVE_WEIGHTS,
  IDLE_ACTION_DURATION,
  IDLE_ACTION_WEIGHTS,
  GrooveStyle,
  IdleAction,
  apply_groove,
  apply_idle_action,
)
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.music_analyzer import MusicState
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.scene import (
  EyeGlyph,
  MotionScheduler,
  MouthGlyph,
  Pose,
  clamp,
  ease_in_quad,
  ease_out_back,
  smoothstep,
)
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.snapshot import DrivingSnapshot, SET_SPEED_NA
from openpilot.selfdrive.ui.ui_state import UIStatus

AlertStatus = log.SelfdriveState.AlertStatus

KM_TO_MILE = 0.621371

HARD_DECEL_THRESHOLD = -3.0
SHARP_ACCEL_THRESHOLD = 2.2
STANDSTILL_POUT_DELAY = 8.0
STANDSTILL_SLEEPY_DELAY = 35.0
STANDSTILL_DREAM_DELAY = 55.0
MIN_TURN_SPEED_MS = 6.5
MIN_LAT_ACCEL_MS2 = 1.6
FULL_LAT_ACCEL_MS2 = 3.6
LAT_JERK_WEIGHT = 0.5
LAT_JERK_LOW = 400.0
LAT_JERK_HIGH = 900.0
SQUISH_ATTACK_RATE = 20.0
SQUISH_RELEASE_RATE = 3.3
SET_SPEED_SHOW_DURATION = 3.0
ENGAGE_HAPPY_DURATION = 0.9
ENGAGE_SPEED_CONFIRM = 2.0
STARTLED_HOLD_DURATION = 1.5
BOOST_HOLD_DURATION = 1.2
LOVE_HOLD_DURATION = 1.6
MANUAL_SPEED_PEEK_DURATION = 4.0

BLINK_CLOSE_S = 0.070
BLINK_HOLD_S = 0.035
BLINK_OPEN_S = 0.130
BLINK_COVER_MAX = 0.92
BLINK_DOUBLE_PROB = 0.28

DEBUG_PARAM = "MiciRoboticDebug"

class RoboticMood(Enum):
  CRITICAL = "critical"
  DISTRACTED = "distracted"
  USER_PROMPT = "user_prompt"
  REVERSE = "reverse"
  STARTLED_STARS = "startled_stars"
  LANE_CHANGE = "lane_change"
  BLIND_SPOT = "blind_spot"
  BOOKMARK_LOVE = "bookmark_love"
  HAPPY_ENGAGE = "happy_engage"
  SPEED_DISPLAY = "speed_display"
  BOOST_ACCEL = "boost_accel"
  TURN_SIGNAL = "turn_signal"
  SHARP_TURN = "sharp_turn"
  CURVE_FOCUS = "curve_focus"
  MUSIC_GROOVE = "music_groove"
  POUT_STANDSTILL = "pout_standstill"
  SLEEPY = "sleepy"
  CRUISING_HAPPY = "cruising_happy"
  IDLE_CURIOUS = "idle_curious"


ATTENTION_MOODS = (RoboticMood.CRITICAL, RoboticMood.DISTRACTED, RoboticMood.USER_PROMPT)

PALETTE = {
  "engaged": (64, 240, 226),
  "lat_only": (255, 212, 178),
  "long_only": (92, 198, 255),
  "disengaged": (218, 232, 248),
  "override": (255, 196, 68),
  "boost": (76, 178, 255),
  "prompt": (255, 125, 20),
  "critical": (255, 38, 48),
  "love": (255, 112, 168),
  "sleepy": (176, 162, 255),
  "reverse": (255, 236, 180),
}


class RoboticMoodEngine:
  """Priority ladder over DrivingSnapshot producing a Pose the renderer animates."""

  def __init__(self, rng: random.Random | None = None, params=None):
    self._rng = rng or random.Random()
    self._params = params
    self._debug_frame = 0
    self.mood: RoboticMood = RoboticMood.IDLE_CURIOUS
    self.idle_action: IdleAction = IdleAction.NONE
    self.showing_speed: bool = False
    self.speed_reason: str = ""
    self.cruising_smoothly: bool = False

    self._prev_engaged: bool = False
    self._prev_set_speed: float = SET_SPEED_NA
    self._standstill_since: float | None = None
    self._last_lane_dir: int = 0
    self._boredom: float = 0.0

    self._startled_until: float = 0.0
    self._boost_until: float = 0.0
    self._love_until: float = 0.0
    self._love_wink: bool = False
    self._happy_engage_until: float = 0.0
    self._speed_display_until: float = 0.0

    now = time.monotonic()
    self._next_blink_at: float = now + self._rng.uniform(2.0, 5.0)
    self._blink_start_at: float = now - 999.0
    self._double_blink_at: float | None = None

    self._next_glance_at: float = now + self._rng.uniform(2.5, 7.0)
    self._idle_gaze_x: float = 0.0
    self._idle_gaze_y: float = 0.0
    self._idle_tilt: float = 0.0

    self._next_idle_action_at: float = now + self._rng.uniform(2.5, 5.0)
    self._idle_action_until: float = 0.0
    self._idle_action_dir: float = 1.0

    self._idle_scheduler = MotionScheduler(
      [a for a in IdleAction if a is not IdleAction.NONE], self._rng, weights=IDLE_ACTION_WEIGHTS, cooldown=26.0,
    )
    self._groove_scheduler = MotionScheduler(list(GrooveStyle), self._rng, weights=GROOVE_WEIGHTS, cooldown=24.0)
    self._groove_style: GrooveStyle = GrooveStyle.HEAD_BOB
    self._groove_switch_at: float = 0.0
    self._groove_intensity: float = 0.0

    self._prev_update_t: float | None = None
    self._prev_abs_lat: float = 0.0
    self._squish_shown: float = 0.0

  def trigger_love(self, now: float | None = None, wink: bool = False) -> None:
    t = time.monotonic() if now is None else now
    self._love_until = t + LOVE_HOLD_DURATION
    self._love_wink = wink
    self._boredom = max(0.0, self._boredom - 0.3)

  def trigger_blink(self, now: float | None = None) -> None:
    t = time.monotonic() if now is None else now
    self._blink_start_at = t
    self._double_blink_at = None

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
    if snap.status == UIStatus.OVERRIDE:
      return PALETTE["override"]
    if snap.status == UIStatus.ENGAGED:
      return PALETTE["engaged"]
    if snap.status == UIStatus.LAT_ONLY:
      return PALETTE["lat_only"]
    if snap.status == UIStatus.LONG_ONLY:
      return PALETTE["long_only"]
    return PALETTE["disengaged"]

  def _blink_cover(self, t: float) -> float:
    p = t - self._blink_start_at
    close_end = BLINK_CLOSE_S
    hold_end = close_end + BLINK_HOLD_S
    total = hold_end + BLINK_OPEN_S
    if p < 0.0 or p > total:
      return 0.0
    if p < close_end:
      return ease_in_quad(p / close_end)
    if p < hold_end:
      return 1.0
    return clamp(1.0 - ease_out_back((p - hold_end) / BLINK_OPEN_S, 1.1), 0.0, 1.0)

  def _advance_personality(self, t: float, dt: float, busy: bool) -> None:
    if t >= self._next_blink_at and t - self._blink_start_at > 0.4:
      self._blink_start_at = t
      self._next_blink_at = t + self._rng.uniform(2.4, 6.5)
      if self._rng.random() < BLINK_DOUBLE_PROB:
        self._double_blink_at = t + BLINK_CLOSE_S + BLINK_HOLD_S + BLINK_OPEN_S + 0.10
    if self._double_blink_at is not None and t >= self._double_blink_at:
      self._blink_start_at = self._double_blink_at
      self._double_blink_at = None

    if t >= self._next_glance_at:
      self._idle_gaze_x = self._rng.uniform(-30.0, 30.0)
      self._idle_gaze_y = self._rng.uniform(-9.0, 7.0)
      self._idle_tilt = self._rng.uniform(-4.0, 4.0)
      self._next_glance_at = t + self._rng.uniform(2.5, 7.0)

    self._boredom = clamp(self._boredom + dt / 150.0 - (0.25 if busy else 0.0), 0.0, 1.0)

    if self.idle_action is not IdleAction.NONE and t >= self._idle_action_until:
      self.idle_action = IdleAction.NONE
      self._next_idle_action_at = t + self._rng.uniform(2.5, 6.5)
    if self.idle_action is IdleAction.NONE and t >= self._next_idle_action_at and not busy:
      action = self._idle_scheduler.pick(t)
      if self._boredom > 0.65 and action not in (IdleAction.SETTLE, IdleAction.DAYDREAM) and self._rng.random() < 0.5:
        action = IdleAction.DAYDREAM
      self.idle_action = action
      self._idle_action_dir = 1.0 if self._rng.random() < 0.5 else -1.0
      self._idle_action_until = t + IDLE_ACTION_DURATION[action]

  def update(self, snap: DrivingSnapshot, now: float | None = None) -> Pose:
    t = time.monotonic() if now is None else now
    dt = 0.0 if self._prev_update_t is None else clamp(t - self._prev_update_t, 0.0, 0.5)
    if self._prev_update_t is None:
      self._next_blink_at = t + self._rng.uniform(2.0, 5.0)
      self._next_glance_at = t + self._rng.uniform(2.5, 7.0)
      self._next_idle_action_at = t + self._rng.uniform(2.5, 5.0)
    self._prev_update_t = t

    if snap.standstill or not snap.started:
      if self._standstill_since is None:
        self._standstill_since = t
    else:
      self._standstill_since = None
    standstill_dur = (t - self._standstill_since) if self._standstill_since is not None else 0.0

    if snap.engaged and not self._prev_engaged:
      self._happy_engage_until = t + ENGAGE_HAPPY_DURATION
      self._speed_display_until = max(self._speed_display_until, t + ENGAGE_HAPPY_DURATION + ENGAGE_SPEED_CONFIRM)
      self.speed_reason = "engage"
    self._prev_engaged = snap.engaged

    cruise_set = 0 < snap.set_speed_kph < SET_SPEED_NA
    if cruise_set and snap.set_speed_kph != self._prev_set_speed and self._prev_set_speed != SET_SPEED_NA:
      self._speed_display_until = max(self._speed_display_until, t + SET_SPEED_SHOW_DURATION)
      self.speed_reason = "set_speed"
    self._prev_set_speed = snap.set_speed_kph

    if snap.a_ego < HARD_DECEL_THRESHOLD or snap.lane_change_blocked:
      self._startled_until = max(self._startled_until, t + STARTLED_HOLD_DURATION)
    elif snap.a_ego > SHARP_ACCEL_THRESHOLD and not snap.standstill:
      self._boost_until = max(self._boost_until, t + BOOST_HOLD_DURATION)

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

    alert = snap.alert
    alert_status = alert.status if alert is not None else -1
    alert_type = alert.alert_type if alert is not None else ""
    is_dm_alert = snap.dm_alert_level >= 1 or "Distracted" in alert_type or "Unresponsive" in alert_type

    if not snap.blind_spot_enabled:
      bsm_side = 0

    squish_force = self._update_squish(snap, t, dt)

    if alert is not None and alert_status == AlertStatus.critical:
      self.mood = RoboticMood.CRITICAL
    elif is_dm_alert:
      self.mood = RoboticMood.DISTRACTED
    elif alert is not None and alert_status == AlertStatus.userPrompt:
      self.mood = RoboticMood.USER_PROMPT
    elif snap.reverse:
      self.mood = RoboticMood.REVERSE
    elif t < self._startled_until:
      self.mood = RoboticMood.STARTLED_STARS
    elif snap.pre_lane_change_left or snap.pre_lane_change_right or snap.lane_change:
      self.mood = RoboticMood.LANE_CHANGE
    elif bsm_side != 0 and blinker_side != 0:
      self.mood = RoboticMood.BLIND_SPOT
    elif blinker_side != 0:
      self.mood = RoboticMood.TURN_SIGNAL
    elif t < self._love_until:
      self.mood = RoboticMood.BOOKMARK_LOVE
    elif t < self._happy_engage_until:
      self.mood = RoboticMood.HAPPY_ENGAGE
    elif t < self._speed_display_until and snap.started:
      self.mood = RoboticMood.SPEED_DISPLAY
    elif t < self._boost_until:
      self.mood = RoboticMood.BOOST_ACCEL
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

    self.showing_speed = self.mood == RoboticMood.SPEED_DISPLAY and alert is None
    busy = self.mood in (RoboticMood.CRITICAL, RoboticMood.MUSIC_GROOVE, RoboticMood.LANE_CHANGE,
                         RoboticMood.BLIND_SPOT, RoboticMood.REVERSE)
    self._advance_personality(t, dt, busy)

    return self._build_pose(snap, t, squish_force, blinker_side, bsm_side, standstill_dur)

  def _update_squish(self, snap: DrivingSnapshot, t: float, dt: float) -> float:
    effective_yaw = snap.yaw_rate
    if abs(effective_yaw) < 1e-4 and abs(snap.curvature) > 1e-5:
      effective_yaw = snap.v_ego * snap.curvature

    target_squish = 0.0
    abs_lat = 0.0
    jerk = 0.0
    if not snap.standstill and snap.v_ego >= MIN_TURN_SPEED_MS:
      lat_accel = -snap.v_ego * effective_yaw
      abs_lat = abs(lat_accel)
      if abs_lat >= MIN_LAT_ACCEL_MS2:
        base = smoothstep(MIN_LAT_ACCEL_MS2, FULL_LAT_ACCEL_MS2, abs_lat)
        if dt > 1e-4:
          jerk = abs(abs_lat - self._prev_abs_lat) / dt
        jerk_term = LAT_JERK_WEIGHT * smoothstep(LAT_JERK_LOW, LAT_JERK_HIGH, jerk)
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

    self._log_squish_debug(snap, abs_lat, jerk, effective_yaw, self._squish_shown)
    return self._squish_shown

  def _log_squish_debug(self, snap: DrivingSnapshot, abs_lat: float, jerk: float, yaw_rate: float, squish_force: float) -> None:
    if self._params is None:
      return
    self._debug_frame += 1
    if self._debug_frame % 60 != 0:
      return
    try:
      if not self._params.get_bool(DEBUG_PARAM):
        return
      cloudlog.info(f"MICI squish lat={abs_lat:.2f} jerk={jerk:.0f} yaw={yaw_rate:.3f} squish={squish_force:.2f} v={snap.v_ego:.1f}")
    except Exception:
      self._params = None

  def _build_pose(self, snap: DrivingSnapshot, t: float, squish_force: float,
                  blinker_side: int, bsm_side: int, standstill_dur: float) -> Pose:
    base_color = self._status_color(snap)
    blink = self._blink_cover(t)

    energy = 1.0 + min(0.55, snap.v_ego / 35.0)
    bus_phase = t * 2.2 * energy
    breath = math.sin(bus_phase) * 0.72 + math.sin(bus_phase * 0.5 + 0.9) * 0.28
    breathe_y = breath * 6.5
    breathe_scale = 1.0 + 0.032 * breath
    micro_drift_x = math.sin(bus_phase * 0.33) * 5.0
    steer_gaze = clamp(-snap.steering_angle_deg * 0.78, -40.0, 40.0)

    pose = Pose(
      color=base_color,
      gaze_y=breathe_y * 0.35,
      scale_x=breathe_scale,
      scale_y=2.0 - breathe_scale,
      squish=squish_force,
      blinker_side=blinker_side,
      blind_spot_side=bsm_side,
    )

    if bsm_side != 0:
      pose.edge_glow = 1.0
    if blinker_side != 0:
      pose.arrow = 1.0

    if self.mood == RoboticMood.CRITICAL:
      pose.glyph = EyeGlyph.LASER_ALERT
      pose.color = PALETTE["critical"]
      pose.eye_w, pose.eye_h = 114.0, 84.0
      pose.roundness = 0.42
      pose.lid_top = 0.28
      pose.slant = 18.0
      pose.pulse = 5.5
      pose.gaze_y = math.sin(t * 28.0) * 3.5
      pose.mouth = MouthGlyph.FROWN

    elif self.mood == RoboticMood.DISTRACTED:
      pose.color = PALETTE["prompt"]
      pose.eye_w, pose.eye_h = 106.0, 120.0
      pose.roundness = 0.52
      pose.lid_top = 0.30
      pose.slant = 12.0
      pose.gaze_x = micro_drift_x * 0.3
      pose.gaze_y = -2.0
      pose.tilt = math.sin(t * 1.7) * 3.0
      pose.mouth = MouthGlyph.FROWN
      pose.pulse = 2.5

    elif self.mood == RoboticMood.USER_PROMPT:
      pose.color = PALETTE["prompt"]
      pose.eye_w, pose.eye_h = 108.0, 118.0
      pose.lid_top = 0.08
      pose.slant = -7.0
      pose.gaze_x = -26.0 + micro_drift_x * 0.3
      pose.gaze_y = -22.0
      pose.tilt = -6.0
      pose.mouth = MouthGlyph.SURPRISED
      pose.pulse = 1.8

    elif self.mood == RoboticMood.REVERSE:
      pose.color = PALETTE["reverse"]
      pose.flip = 1.0
      pose.glyph = EyeGlyph.CRESCENT
      pose.eye_w, pose.eye_h = 112.0, 100.0
      pose.lean = math.sin(t * 2.6) * 4.0
      pose.tilt = math.sin(t * 1.9) * 5.0
      pose.gaze_y = -abs(math.sin(t * 3.0)) * 7.0
      pose.mouth = MouthGlyph.BIG_GRIN
      pose.hearts = 0.8

    elif self.mood == RoboticMood.STARTLED_STARS:
      pose.glyph = EyeGlyph.STAR
      pose.color = PALETTE["override"]
      pose.eye_w, pose.eye_h = 114.0, 114.0
      pose.mouth = MouthGlyph.SURPRISED
      pose.gaze_y = math.sin(t * 26.0) * 6.0
      pose.scale_x = 1.0 + 0.08 * math.sin(t * 22.0)
      pose.scale_y = 1.0 - 0.08 * math.sin(t * 22.0)

    elif self.mood == RoboticMood.LANE_CHANGE:
      direction = -1 if snap.pre_lane_change_left else (1 if snap.pre_lane_change_right else self._last_lane_dir or 1)
      pose.glyph = EyeGlyph.ARROW_LEFT if direction < 0 else EyeGlyph.ARROW_RIGHT
      pose.gaze_x = direction * 32.0 + math.sin(t * 6.5) * 5.0
      pose.eye_h = 106.0
      pose.lid_top = 0.10
      pose.tilt = direction * 7.0
      pose.lean = direction * 8.0
      pose.mouth = MouthGlyph.SMILE

    elif self.mood == RoboticMood.BLIND_SPOT:
      pose.color = PALETTE["override"]
      pose.gaze_x = bsm_side * 38.0
      pose.eye_h = 102.0
      pose.lid_top = 0.22
      pose.slant = 9.0
      pose.tilt = bsm_side * 6.0
      pose.pulse = 3.2

    elif self.mood == RoboticMood.BOOKMARK_LOVE:
      pose.glyph = EyeGlyph.HEART
      pose.color = PALETTE["love"]
      pose.eye_w, pose.eye_h = 114.0, 114.0
      pose.wink_right = self._love_wink
      pose.mouth = MouthGlyph.BIG_GRIN
      pose.gaze_y = -abs(math.sin(t * 10.5)) * 15.0
      pose.hearts = 1.0

    elif self.mood == RoboticMood.HAPPY_ENGAGE:
      pose.glyph = EyeGlyph.CRESCENT
      pose.color = PALETTE["engaged"]
      pose.eye_w, pose.eye_h = 116.0, 100.0
      pose.mouth = MouthGlyph.BIG_GRIN
      pose.gaze_y = -abs(math.sin(t * 9.5)) * 16.0

    elif self.mood == RoboticMood.SPEED_DISPLAY:
      pose.eye_w, pose.eye_h = 104.0, 112.0
      pose.mouth = MouthGlyph.SMILE
      pose.gaze_x = steer_gaze * 0.3

    elif self.mood == RoboticMood.BOOST_ACCEL:
      pose.glyph = EyeGlyph.SPARKLE_BOOST
      pose.color = PALETTE["boost"]
      pose.eye_w, pose.eye_h = 116.0, 120.0
      pose.gaze_y = -7.0
      pose.mouth = MouthGlyph.BIG_GRIN
      pose.gaze_y -= math.sin(t * 18.0) * 5.0
      pose.speed_lines = 1.0

    elif self.mood == RoboticMood.TURN_SIGNAL:
      beat = 0.5 + 0.5 * math.sin(t * 8.4)
      pose.gaze_x = blinker_side * (8.0 + 5.0 * beat)
      pose.tilt = blinker_side * 7.0
      pose.eye_w, pose.eye_h = 106.0, 108.0
      pose.lid_top = 0.08
      pose.mouth = MouthGlyph.SMILE

    elif self.mood == RoboticMood.POUT_STANDSTILL:
      pose.eye_w, pose.eye_h = 98.0, 84.0
      pose.roundness = 0.34
      pose.lid_top = 0.26 + 0.05 * math.sin(t * 1.8)
      pose.gaze_x = self._idle_gaze_x * 0.75 + micro_drift_x
      pose.gaze_y = 6.0
      pose.tilt = self._idle_tilt * 0.7
      pose.mouth = MouthGlyph.FROWN

    elif self.mood == RoboticMood.SLEEPY:
      pose.glyph = EyeGlyph.CRESCENT
      pose.color = PALETTE["sleepy"]
      pose.eye_w, pose.eye_h = 116.0, 96.0
      pose.roundness = 0.55
      pose.gaze_y = 8.0
      pose.gaze_x = math.sin(t * 0.7) * 8.0
      pose.nightcap = 1.0
      pose.zzz = 1.0 if standstill_dur >= STANDSTILL_DREAM_DELAY else 0.0

    elif self.mood in (RoboticMood.SHARP_TURN, RoboticMood.CURVE_FOCUS):
      intensity = abs(squish_force)
      push_dir = 1.0 if squish_force >= 0 else -1.0
      pose.squish = push_dir * intensity
      pose.eye_w, pose.eye_h = 108.0, 104.0
      if self.mood == RoboticMood.CURVE_FOCUS:
        pose.eye_h = 106.0
        pose.lid_top = 0.08
        pose.gaze_x = push_dir * 8.0
        pose.tilt = push_dir * (5.0 + 6.0 * intensity)
        pose.mouth = MouthGlyph.SMILE
      else:
        pose.lid_top = 0.10 + 0.14 * intensity
        pose.slant = 5.0 + 7.0 * intensity
        pose.gaze_x = push_dir * 12.0
        pose.tilt = push_dir * (8.0 + 8.0 * intensity)
        pose.mouth = MouthGlyph.SURPRISED if intensity >= 0.55 else MouthGlyph.SMILE

    elif self.mood == RoboticMood.MUSIC_GROOVE:
      m = snap.music or MusicState()
      self._groove_intensity = 0.45 + 0.55 * smoothstep(0.30, 0.80, m.confidence)
      if t >= self._groove_switch_at:
        self._groove_style = self._groove_scheduler.pick(t)
        self._groove_switch_at = t + max(8.0, 32.0 * 60.0 / max(60.0, m.bpm))
      apply_groove(pose, self._groove_style, t, m, self._groove_intensity)

    elif self.mood == RoboticMood.CRUISING_HAPPY:
      pose.eye_w, pose.eye_h = 106.0, 114.0
      pose.mouth = MouthGlyph.SMILE
      pose.gaze_x = steer_gaze * 0.35 + self._idle_gaze_x * 0.65 + micro_drift_x
      pose.gaze_y = self._idle_gaze_y * 0.65
      pose.tilt = self._idle_tilt * 0.75 + math.sin(t * 1.6) * 3.0
      apply_idle_action(pose, self.idle_action, t, self._idle_action_dir)

    else:
      pose.eye_w, pose.eye_h = 104.0, 110.0
      pose.mouth = MouthGlyph.SMILE
      pose.gaze_x = self._idle_gaze_x + micro_drift_x
      pose.gaze_y = self._idle_gaze_y
      pose.tilt = self._idle_tilt + math.sin(t * 1.4) * 3.0
      apply_idle_action(pose, self.idle_action, t, self._idle_action_dir)

    if snap.alert is not None and snap.alert.status != AlertStatus.critical and self.mood not in ATTENTION_MOODS:
      pose.gaze_x = -24.0
      pose.gaze_y = -22.0
      pose.tilt = -5.0

    music = snap.music
    if music is not None and music.is_music and snap.started and snap.alert is None \
        and self.mood not in (*ATTENTION_MOODS, RoboticMood.SLEEPY):
      pose.headphones = 1.0
      pose.notes = 1.0
      pose.beat = music.beat_pulse

    pose.gaze_y += clamp(snap.pitch_rate * 9.0, -7.0, 7.0)
    pose.tilt += clamp(snap.pitch_rad * 60.0, -6.0, 6.0)

    if pose.glyph is EyeGlyph.ROUND_RECT and not pose.wink_right and blink > 0.0:
      pose.lid_top = max(pose.lid_top, 0.50 * blink)
      pose.lid_bottom = max(pose.lid_bottom, 0.42 * blink)
    pose.lid_top = clamp(pose.lid_top, 0.0, BLINK_COVER_MAX)

    pose.scale_x = clamp(pose.scale_x, 0.74, 1.36)
    pose.scale_y = clamp(pose.scale_y, 0.74, 1.36)
    return pose


def display_speed_and_set_speed(snap: DrivingSnapshot) -> tuple[int, int | None]:
  """Convert current speed and cruise set speed to display units (mph or km/h)."""
  speed_conv = CV.MS_TO_KPH if snap.is_metric else CV.MS_TO_MPH
  cur_speed = round(max(0.0, snap.v_ego * speed_conv))
  if 0 < snap.set_speed_kph < SET_SPEED_NA:
    set_val = snap.set_speed_kph if snap.is_metric else snap.set_speed_kph * KM_TO_MILE
    return cur_speed, round(set_val)
  return cur_speed, None
