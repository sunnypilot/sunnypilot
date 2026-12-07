"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from dataclasses import dataclass, fields
import math
import random
from enum import Enum

SUBSTEP_HZ = 120.0
MAX_DT = 0.1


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


def clamp(x: float, lo: float, hi: float) -> float:
  return max(lo, min(hi, x))


def smoothstep(edge0: float, edge1: float, x: float) -> float:
  if edge1 <= edge0:
    return 1.0 if x >= edge1 else 0.0
  p = clamp((x - edge0) / (edge1 - edge0), 0.0, 1.0)
  return p * p * (3.0 - 2.0 * p)


def ease_in_quad(p: float) -> float:
  return clamp(p, 0.0, 1.0) ** 2


def ease_out_back(p: float, s: float = 1.35) -> float:
  p = clamp(p, 0.0, 1.0) - 1.0
  return p * p * ((s + 1.0) * p + s) + 1.0


def volume_preserving(sx: float) -> float:
  """Squash stretch that keeps the eye's apparent area constant."""
  return 1.0 / clamp(sx, 0.72, 1.38)


@dataclass
class Pose:
  """Every channel the character can express, as targets rather than smoothed values."""
  eye_w: float = 104.0
  eye_h: float = 112.0
  spacing: float = 166.0
  roundness: float = 0.62
  lid_top: float = 0.0
  lid_bottom: float = 0.0
  slant: float = 0.0
  gaze_x: float = 0.0
  gaze_y: float = 0.0
  tilt: float = 0.0
  scale_x: float = 1.0
  scale_y: float = 1.0
  squish: float = 0.0
  lean: float = 0.0
  flip: float = 0.0
  bloom: float = 1.0
  headphones: float = 0.0
  nightcap: float = 0.0
  hearts: float = 0.0
  zzz: float = 0.0
  notes: float = 0.0
  speed_lines: float = 0.0
  edge_glow: float = 0.0
  arrow: float = 0.0
  beat: float = 0.0
  color: tuple[int, int, int] = (64, 240, 226)
  pulse: float = 0.0
  glyph: EyeGlyph = EyeGlyph.ROUND_RECT
  mouth: MouthGlyph = MouthGlyph.NONE
  wink_right: bool = False
  blind_spot_side: int = 0
  blinker_side: int = 0


SPRING_CONFIG: dict[str, tuple[float, float]] = {
  "eye_w": (26.0, 0.62),
  "eye_h": (26.0, 0.62),
  "spacing": (24.0, 0.66),
  "roundness": (18.0, 0.90),
  "lid_top": (34.0, 0.95),
  "lid_bottom": (34.0, 0.95),
  "slant": (20.0, 0.90),
  "gaze_x": (26.0, 0.60),
  "gaze_y": (24.0, 0.62),
  "tilt": (18.0, 0.60),
  "scale_x": (30.0, 0.55),
  "scale_y": (30.0, 0.55),
  "squish": (18.0, 0.50),
  "lean": (16.0, 0.62),
  "flip": (6.0, 0.58),
  "bloom": (18.0, 0.85),
  "headphones": (14.0, 0.55),
  "nightcap": (12.0, 0.65),
  "hearts": (16.0, 0.70),
  "zzz": (10.0, 0.80),
  "notes": (12.0, 0.70),
  "speed_lines": (16.0, 0.80),
  "edge_glow": (14.0, 0.90),
  "arrow": (20.0, 0.82),
  "beat": (30.0, 0.90),
}

_SPRUNG = tuple(SPRING_CONFIG)
_DISCRETE = tuple(f.name for f in fields(Pose) if f.name not in SPRING_CONFIG and f.name != "color")


class Spring:
  """Damped harmonic oscillator stepped at a fixed rate so frame rate never changes the feel."""

  def __init__(self, value: float, omega: float, zeta: float):
    self.value = float(value)
    self.velocity = 0.0
    self.omega = float(omega)
    self.zeta = float(zeta)

  def step(self, target: float, dt: float) -> float:
    remaining = clamp(dt, 0.0, MAX_DT)
    h = 1.0 / SUBSTEP_HZ
    while remaining > 1e-6:
      sub = min(h, remaining)
      accel = self.omega * self.omega * (target - self.value) - 2.0 * self.zeta * self.omega * self.velocity
      self.velocity += accel * sub
      self.value += self.velocity * sub
      remaining -= sub
    return self.value

  def snap(self, value: float) -> None:
    self.value = float(value)
    self.velocity = 0.0


class SpringBus:
  """One spring per continuous channel, producing a smoothed Pose from a target Pose."""

  def __init__(self, initial: Pose | None = None):
    start = initial or Pose()
    self._springs = {name: Spring(getattr(start, name), *SPRING_CONFIG[name]) for name in _SPRUNG}
    self._color = [Spring(c, 10.0, 0.90) for c in start.color]

  def snap(self, pose: Pose) -> None:
    for name, spring in self._springs.items():
      spring.snap(getattr(pose, name))
    for i, spring in enumerate(self._color):
      spring.snap(pose.color[i])

  def step(self, target: Pose, dt: float) -> Pose:
    values = {name: spring.step(getattr(target, name), dt) for name, spring in self._springs.items()}
    color = tuple(int(clamp(spring.step(target.color[i], dt), 0, 255)) for i, spring in enumerate(self._color))
    discrete = {name: getattr(target, name) for name in _DISCRETE if name != "color"}
    return Pose(**values, color=color, **discrete)


def groove_prism_color(t: float) -> tuple[int, int, int]:
  """Smoothly cycling cyan -> aqua -> orchid -> mint, bright enough for the OLED."""
  r = int(125 + 95 * math.sin(t * 0.9 + 2.2))
  g = int(195 + 55 * math.sin(t * 0.9 + 0.4))
  b = int(215 + 40 * math.sin(t * 0.9 + 4.1))
  return (max(50, min(255, r)), max(90, min(255, g)), max(140, min(255, b)))


class MotionScheduler:
  """Weighted pick with per-clip cooldown and no immediate repeat."""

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
