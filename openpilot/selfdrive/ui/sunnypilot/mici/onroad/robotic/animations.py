"""Animation libraries for the MICI face: groove styles and idle actions."""
import math
from enum import Enum

from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.music_analyzer import MusicState
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.scene import (
  EyeGlyph,
  MouthGlyph,
  Pose,
  groove_prism_color,
)


class IdleAction(Enum):
  NONE = "none"
  HAPPY_SQUINT = "happy_squint"
  CURIOUS_LOOK = "curious_look"
  CHEEKY_WINK = "cheeky_wink"
  STRETCH = "stretch"
  SETTLE = "settle"
  PERK_UP = "perk_up"
  DAYDREAM = "daydream"
  DOODLE = "doodle"
  DOUBLE_BLINK_TILT = "double_blink_tilt"


class GrooveStyle(Enum):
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


def apply_groove(pose: Pose, style: GrooveStyle, t: float, m: MusicState, intensity: float) -> None:
  beat = m.beat_pulse
  phase = m.groove_phase
  sway = math.sin(phase)
  amp = intensity

  pose.color = groove_prism_color(t)
  pose.mouth = MouthGlyph.BIG_GRIN
  pose.eye_w, pose.eye_h = 108.0, 112.0

  if style is GrooveStyle.HEAD_BOB:
    pose.gaze_y = (-13.0 * beat - abs(sway) * 4.0 - 6.0) * amp
    pose.gaze_x = sway * 8.0 * amp
    pose.scale_x = 1.0 + 0.05 * beat * amp
    pose.scale_y = 1.0 - 0.04 * beat * amp
    pose.tilt = sway * 4.0 * amp
    if beat > 0.58:
      pose.glyph = EyeGlyph.CRESCENT
  elif style is GrooveStyle.SIDE_SWAY:
    pose.gaze_y = -abs(sway) * 5.0 * amp - 4.0
    pose.gaze_x = sway * 24.0 * amp
    pose.tilt = sway * 14.0 * amp
    pose.lean = sway * 10.0 * amp
    pose.scale_x = 1.0 - 0.06 * abs(sway) * amp
    pose.scale_y = 1.0 + 0.05 * abs(sway) * amp
  elif style is GrooveStyle.JELLY:
    pose.eye_h = 116.0
    pose.scale_x = 1.0 + 0.13 * beat * amp
    pose.scale_y = 1.0 - 0.11 * beat * amp
    pose.gaze_y = -8.0 * beat * amp
  elif style is GrooveStyle.SNARE_BLINK:
    half = math.sin(phase * 0.5)
    pose.gaze_x = sway * 10.0 * amp
    pose.gaze_y = -abs(half) * 7.0 * amp
    pose.glyph = EyeGlyph.CRESCENT if half > 0.6 else EyeGlyph.ROUND_RECT
  elif style is GrooveStyle.LOOK_AROUND:
    look = math.sin(phase * 0.5)
    pose.gaze_x = look * 26.0 * amp
    pose.tilt = look * 10.0 * amp
    pose.gaze_y = -6.0 * beat * amp
  elif style is GrooveStyle.ANTICIPATION_POP:
    cycle = (phase / math.tau) % 1.0
    if cycle < 0.75:
      build = cycle / 0.75
      pose.scale_y = 1.0 - 0.12 * build * amp
      pose.scale_x = 1.0 + 0.10 * build * amp
      pose.gaze_y = 6.0 * build * amp
    else:
      pop = math.sin((cycle - 0.75) / 0.25 * math.pi)
      pose.scale_y = 1.0 + 0.16 * pop * amp
      pose.scale_x = 1.0 - 0.12 * pop * amp
      pose.gaze_y = -18.0 * pop * amp
  elif style is GrooveStyle.GLOW_PULSE:
    pose.scale_x = 1.0 + 0.04 * beat * amp
    pose.scale_y = 1.0 + 0.04 * beat * amp
    pose.gaze_y = -4.0 - 3.0 * m.energy
    pose.color = groove_prism_color(t * 0.6)


def apply_idle_action(pose: Pose, action: IdleAction, t: float, direction: float) -> None:
  if action is IdleAction.HAPPY_SQUINT:
    pose.glyph = EyeGlyph.CRESCENT
    pose.mouth = MouthGlyph.BIG_GRIN
    pose.gaze_y = -abs(math.sin(t * 9.0)) * 12.0
  elif action is IdleAction.CURIOUS_LOOK:
    pose.gaze_x = direction * 34.0
    pose.gaze_y = -6.0
    pose.tilt = direction * 10.0
    pose.eye_h = 118.0
  elif action is IdleAction.CHEEKY_WINK:
    pose.wink_right = True
    pose.mouth = MouthGlyph.BIG_GRIN
    pose.tilt = 6.0
    pose.gaze_y = -8.0
  elif action is IdleAction.STRETCH:
    s = math.sin(t * 3.0)
    pose.scale_y = 1.0 + 0.12 * s
    pose.scale_x = 1.0 - 0.09 * s
    pose.gaze_y = -10.0 * abs(s)
    pose.mouth = MouthGlyph.SMILE
  elif action is IdleAction.SETTLE:
    pose.lid_top = 0.34
    pose.eye_h = 92.0
    pose.gaze_y = 6.0
    pose.mouth = MouthGlyph.SMILE
  elif action is IdleAction.PERK_UP:
    pose.eye_w, pose.eye_h = 112.0, 122.0
    pose.gaze_x = math.sin(t * 11.0) * 16.0
    pose.gaze_y = -8.0
    pose.mouth = MouthGlyph.SURPRISED
  elif action is IdleAction.DAYDREAM:
    pose.gaze_x = 26.0 + math.sin(t * 0.9) * 4.0
    pose.gaze_y = -10.0 - math.sin(t * 0.6) * 3.0
    pose.tilt = 7.0
    pose.lid_top = 0.16
    pose.mouth = MouthGlyph.SMILE
  elif action is IdleAction.DOODLE:
    ang = t * 3.4
    pose.gaze_x = math.cos(ang) * 20.0
    pose.gaze_y = math.sin(ang * 2.0) * 8.0
    pose.mouth = MouthGlyph.SMILE
  elif action is IdleAction.DOUBLE_BLINK_TILT:
    pose.tilt = 5.0
    pose.lid_top = max(pose.lid_top, 0.30)
    pose.mouth = MouthGlyph.SMILE
