"""Recognize driver SET steps on the Ford vehicle-side parser, before model-rate sampling."""
UP = 'CcAslButtnSetIncPress'
DOWN = 'CcAslButtnSetDecPress'
STEER = 'Steering_Data_FD1'
ENGINE = 'EngBrakeData'


class FordSet:
  def __init__(self):
    self.released = False
    self.direction = 0
    self.up = False
    self.speed = 0.
    self.press = self.step = self.until = 0

  def update(self, cp, now, speed, valid):
    b = cp.vl.get(STEER, {})
    e = cp.vl.get(ENGINE, {})
    steer = cp.ts_nanos.get(STEER, {}).get(UP, 0)
    engine = cp.ts_nanos.get(ENGINE, {}).get('CcOvrrdActv_B_Actl', 0)
    if (not valid or cp.bus != 0 or not 0 < speed < 50 or not 0 <= now - steer <= 160_000_000 or
        not 0 <= now - engine <= 100_000_000 or not steer or not engine or e.get('CcStat_D_Actl') not in (4, 5) or
        e.get('CcOvrrdActv_B_Actl') != 0 or not {UP, DOWN, 'CcAsllButtnResPress', 'CcAslButtnCnclPress', 'CcButtnOnOffPress'} <= b.keys() or
        (b[UP] and b[DOWN]) or any(v for k, v in b.items() if 'Buttn' in k and k not in (UP, DOWN))):
      self.released = False
      self.direction = self.step = 0
      return 0, 0, 0.

    key = int(b[UP]) - int(b[DOWN])
    if key and self.released:
      self.direction, self.press, self.step = key, steer, 0
    elif key and key != self.direction:
      self.direction = self.step = 0
    elif not key and not self.released:
      self.until = steer + 100_000_000  # observed display lag up to 77 ms
    self.released = not key
    if not key and now > self.until:
      self.direction = 0
    if speed != self.speed:
      if engine >= self.press and (speed - self.speed) * self.direction > 0:
        self.step = engine
        self.up = self.direction > 0
      else:
        self.step = self.direction = 0
      self.speed = speed
    if self.step and 0 <= now - self.step <= 200_000_000:
      return self.press, self.step, speed
    return 0, 0, 0.
