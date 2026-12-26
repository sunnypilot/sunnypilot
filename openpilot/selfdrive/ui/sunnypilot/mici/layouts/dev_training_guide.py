"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from collections.abc import Callable

from openpilot.selfdrive.ui.mici.widgets.button import BigPillButton, GreyBigButton
from openpilot.selfdrive.ui.mici.widgets.dialog import BigConfirmationCircleButton
from openpilot.selfdrive.ui.ui_state import device
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.widgets import Widget
from openpilot.system.ui.widgets.nav_widget import NavWidget
from openpilot.system.ui.widgets.scroller import NavScroller


class DevGuideIntroMici(NavScroller):
  def __init__(self, continue_callback: Callable[[], None]):
    super().__init__()
    next_btn = BigPillButton("next")
    next_btn.set_click_callback(continue_callback)
    self._scroller.add_widgets([
      GreyBigButton("developer\ntraining", "scroll to continue",
                    gui_app.texture("icons_mici/setup/warning.png", 64, 64)),
      GreyBigButton("", "Advanced developer features change how sunnypilot controls your car."),
      GreyBigButton("", "These features are incomplete and risky. Swipe back to cancel."),
      next_btn,
    ])


class DevGuideAlphaLongMici(NavScroller):
  def __init__(self, continue_callback: Callable[[], None]):
    super().__init__()
    next_btn = BigPillButton("next")
    next_btn.set_click_callback(continue_callback)
    self._scroller.add_widgets([
      GreyBigButton("alpha\nlongitudinal", "scroll to continue",
                    gui_app.texture("icons_mici/longitudinal/speed_dial.png", 75, 64)),
      GreyBigButton("", "Alpha Longitudinal replaces factory ACC with sunnypilot speed control."),
      GreyBigButton("", "WARNING: On most cars, this disables factory Automatic Emergency Braking (AEB).",
                    underline="disables factory Automatic Emergency Braking (AEB)"),
      GreyBigButton("", "Factory Forward Collision Warning (FCW) may also be disabled."),
      GreyBigButton("", "You must monitor traffic and brake manually whenever needed."),
      next_btn,
    ])


class DevGuideModelsMici(NavScroller):
  def __init__(self, continue_callback: Callable[[], None]):
    super().__init__()
    next_btn = BigPillButton("next")
    next_btn.set_click_callback(continue_callback)
    self._scroller.add_widgets([
      GreyBigButton("advanced\nmodels", "scroll to continue",
                    gui_app.texture("icons_mici/setup/warning.png", 64, 64)),
      GreyBigButton("", "Advanced models attempt speed, stop sign, traffic light, and lead detection."),
      GreyBigButton("", "These features are incomplete and risky. Never rely on them to stop or slow.",
                    underline="incomplete and risky"),
      GreyBigButton("", "Models can miss red lights, stop signs, speed changes, or stopped vehicles."),
      GreyBigButton("", "Advanced models require extra driver attention and instant takeover readiness."),
      next_btn,
    ])


class DevGuideTestModesMici(NavScroller):
  def __init__(self, continue_callback: Callable[[], None]):
    super().__init__()
    next_btn = BigPillButton("next")
    next_btn.set_click_callback(continue_callback)
    self._scroller.add_widgets([
      GreyBigButton("test & debug\nmodes", "scroll to continue",
                    gui_app.texture("icons_mici/settings/developer_icon.png", 64, 60)),
      GreyBigButton("", "Joystick and maneuver modes replace normal driving with test commands."),
      GreyBigButton("", "Never use Joystick, Lateral, or Longitudinal Maneuver modes on public roads.",
                    underline="Never use"),
      GreyBigButton("", "Use test modes only in a closed, empty area with space to stop safely."),
      next_btn,
    ])


class DevGuideResponsibilityMici(NavScroller):
  def __init__(self, continue_callback: Callable[[], None]):
    super().__init__()
    next_btn = BigPillButton("next")
    next_btn.set_click_callback(continue_callback)
    self._scroller.add_widgets([
      GreyBigButton("driver\nresponsibility", "scroll to continue",
                    gui_app.texture("icons_mici/setup/green_info.png", 64, 64)),
      GreyBigButton("", "Disable any developer feature anytime in Developer settings."),
      GreyBigButton("", "You remain fully responsible for braking, steering, and vehicle safety."),
      next_btn,
    ])


class DevGuideConfirmMici(NavScroller):
  def __init__(self, confirm_callback: Callable[[], None], cancel_callback: Callable[[], None]):
    super().__init__()
    self._confirm_btn = BigConfirmationCircleButton(
      "i understand",
      gui_app.texture("icons_mici/setup/driver_monitoring/dm_check.png", 64, 64),
      confirm_callback,
      exit_on_confirm=False,
    )
    self._cancel_btn = BigConfirmationCircleButton(
      "cancel",
      gui_app.texture("icons_mici/setup/cancel.png", 64, 64),
      cancel_callback,
      red=True,
      exit_on_confirm=False,
    )
    self._scroller.add_widgets([
      GreyBigButton("confirm &\ncontinue", "scroll to continue",
                    gui_app.texture("icons_mici/setup/warning.png", 64, 64)),
      GreyBigButton("", "Confirm you understand AEB loss, model limits, and test mode risks."),
      self._confirm_btn,
      self._cancel_btn,
    ])


class DevTrainingGuideMiciSP(NavWidget):
  def __init__(self, completed_callback: Callable[[], None], cancel_callback: Callable[[], None] | None = None):
    super().__init__()

    def next_step(i: int) -> Callable[[], None]:
      return lambda: gui_app.push_widget(self._steps[i])

    def on_cancel():
      if cancel_callback:
        cancel_callback()
      else:
        self.dismiss()

    step_classes: list[Callable[..., Widget]] = [
      DevGuideIntroMici,
      DevGuideAlphaLongMici,
      DevGuideModelsMici,
      DevGuideTestModesMici,
      DevGuideResponsibilityMici,
    ]
    self._steps: list[Widget] = [cls(continue_callback=next_step(i + 1)) for i, cls in enumerate(step_classes)]
    self._steps.append(DevGuideConfirmMici(confirm_callback=completed_callback, cancel_callback=on_cancel))

    self._child(self._steps[0])
    self._steps[0].set_enabled(lambda: self.enabled and not self.is_dismissing)

  def show_event(self):
    super().show_event()
    device.set_override_interactive_timeout(300)

  def hide_event(self):
    super().hide_event()
    device.set_override_interactive_timeout(None)

  def _render(self, _):
    self._steps[0].render(self._rect)
