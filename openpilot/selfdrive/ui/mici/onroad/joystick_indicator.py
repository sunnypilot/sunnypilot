import raylib_nb as rl
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app, FontWeight
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.widgets import Widget

HEIGHT, BOTTOM_MARGIN = 68, 56
MARGIN, GAP = 10, 8
OWNER_SIZE, VALUE_SIZE = 34, 26
OVERRIDE = 0.1  # matches JOYSTICK_STEER_OVERRIDE and JOYSTICK_GAS_OVERRIDE in controlsd
ACCEL_MAX, ACCEL_MIN = 2.0, -3.5
STALE_TIME = 1.0  # s

WHITE = rl.Color(255, 255, 255, 255)  # you
GREEN = rl.Color(0, 220, 90, 255)  # model
ORANGE = rl.Color(255, 150, 0, 255)  # you override the model, or something is wrong
BLACK = rl.Color(0, 0, 0, 255)
DARK = rl.Color(0, 0, 0, 170)

# who controls it, what it does, color, active
Tile = tuple[str, str, rl.Color, bool]


def get_joystick_tiles(axes, buttons, lat_active: bool, torque: float, long_active: bool, accel: float, stale: bool) -> tuple[Tile, Tile]:
  """Gas and brake tile, steering tile."""
  model_steer = len(buttons) > 0 and buttons[0]
  gas_locked = len(buttons) > 1 and not buttons[1]
  model_long = len(buttons) > 2 and buttons[2]

  if stale or len(axes) < 2:
    return (("MODEL", "pad lost", GREEN, True) if model_long and long_active else ("PAD LOST", "use pedals", ORANGE, True),
            ("MODEL", "pad lost", GREEN, True) if model_steer and lat_active else ("PAD LOST", "use wheel", ORANGE, True))

  gb, stick = axes[0], axes[1]

  # the pad only takes over if it asks for more than the model, accel is the pad's then
  long_override = model_long and long_active and (gb >= OVERRIDE or gb < 0) and abs(accel - 4. * gb) < 0.2
  steer_override = model_steer and lat_active and abs(stick) >= OVERRIDE

  if model_long and long_active:
    gb = min(accel / ACCEL_MAX, 1.) if accel > 0 else -min(accel / ACCEL_MIN, 1.)
  gb = round(gb * 100)
  pedal = f"brake {-gb}%" if gb < 0 else "R2 locked" if gas_locked else f"gas {gb}%"

  steer = round((torque if lat_active else stick) * 100)
  side = " L" if steer > 0 else " R" if steer < 0 else ""

  def owner(model, override):
    return ("OVERRIDE", ORANGE) if override else ("MODEL", GREEN) if model else ("YOU", WHITE)

  long_owner, long_color = owner(model_long, long_override)
  steer_owner, steer_color = owner(model_steer, steer_override)
  return (long_owner, pedal, long_color, long_active), (steer_owner, f"steer {abs(steer)}%{side}", steer_color, lat_active)


class JoystickIndicator(Widget):
  _last_time = 0.0

  def _render(self, rect: rl.Rectangle) -> None:
    sm = ui_state.sm
    if not ui_state.received_since_started('testJoystick'):
      return

    if sm.updated['testJoystick']:
      self._last_time = rl.get_time()

    js, CC = sm['testJoystick'], sm['carControl']
    self.draw(rect, get_joystick_tiles(js.axes, js.buttons, CC.latActive, CC.actuators.torque, CC.longActive, CC.actuators.accel,
                                       rl.get_time() - self._last_time > STALE_TIME))

  @staticmethod
  def draw(rect: rl.Rectangle, tiles: tuple[Tile, ...]) -> None:
    font = gui_app.font(FontWeight.DISPLAY)
    width = (rect.width - 2 * MARGIN - GAP * (len(tiles) - 1)) / len(tiles)
    y = rect.y + rect.height - BOTTOM_MARGIN - HEIGHT
    for i, (owner, value, color, active) in enumerate(tiles):
      # solid when it is in control, dark when disengaged
      x = rect.x + MARGIN + i * (width + GAP)
      rl.draw_rectangle_rounded(rl.Rectangle(x, y, width, HEIGHT), 0.3, 10, color if active else DARK)
      text_y = y + 3
      for text, size in ((owner, OWNER_SIZE), (value, VALUE_SIZE)):
        text_width = measure_text_cached(font, text, size).x
        rl.draw_text_ex(font, text, rl.Vector2(x + (width - text_width) / 2, text_y), size, 0, BLACK if active else color)
        text_y += size
