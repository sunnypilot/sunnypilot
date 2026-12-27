"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from collections.abc import Callable

from openpilot.selfdrive.ui.mici.widgets.button import BigPillButton, GreyBigButton
from openpilot.selfdrive.ui.mici.widgets.dialog import BigConfirmationCircleButton
from openpilot.selfdrive.ui.sunnypilot.ui_state import SpeedControl
from openpilot.selfdrive.ui.ui_state import device, ui_state
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.widgets import Widget
from openpilot.system.ui.widgets.nav_widget import NavWidget
from openpilot.system.ui.widgets.scroller import NavScroller, Scroller


class SunnylinkConsentPage(NavScroller):
  def __init__(self, on_accept: Callable | None = None, on_decline: Callable | None = None):
    super().__init__()

    assert on_accept is not None and callable(on_accept)
    assert on_decline is not None and callable(on_decline)

    self._accept_button = BigConfirmationCircleButton("enable\nsunnylink", gui_app.texture("icons_mici/setup/driver_monitoring/dm_check.png", 64, 64),
                                                      on_accept, exit_on_confirm=False)

    self._decline_button = BigConfirmationCircleButton("disable\nsunnylink", gui_app.texture("icons_mici/setup/cancel.png", 64, 64),
                                                       on_decline, red=True, exit_on_confirm=False)

    self._scroller.add_widgets([
      GreyBigButton("sunnylink", "scroll to continue",
                    gui_app.texture("../../sunnypilot/selfdrive/assets/logo.png", 64, 64)),
      GreyBigButton("", "sunnylink enables remote access to your device, plus settings backup and restore."),
      self._accept_button,
      self._decline_button,
    ])


class TrainingGuideAttentionNoticeSP(Scroller):
  def __init__(self, continue_callback: Callable[[], None]):
    super().__init__()

    continue_button = BigPillButton("next")
    continue_button.set_click_callback(continue_callback)

    self._scroller.add_widgets([
      GreyBigButton("welcome to sunnypilot", "scroll to continue",
                    gui_app.texture("icons_mici/setup/green_info.png", 64, 64)),
      GreyBigButton("", "sunnypilot is a driver assistance system."),
      GreyBigButton("", "It can assist with steering and, on supported cars, accelerating and braking."),
      GreyBigButton("", "It works with an attentive driver, not without one. You must be ready to take over at all times."),
      GreyBigButton("", "sunnypilot is not a self-driving car. You are fully responsible for driving the car.",
                    underline="not a self-driving car"),
      continue_button,
    ])


class TrainingGuideEngageSP(NavScroller):
  def __init__(self, continue_callback: Callable[[], None]):
    super().__init__()
    from openpilot.selfdrive.ui.mici.layouts.onboarding import QRCodeWidget

    continue_button = BigPillButton("next")
    continue_button.set_click_callback(continue_callback)

    self._scroller.add_widgets([
      GreyBigButton("engaging\nsunnypilot", "scroll to continue",
                    gui_app.texture("icons_mici/wheel.png", 64, 64)),
      GreyBigButton("", "Engage sunnypilot with your cruise control buttons.",
                    gui_app.texture("icons_mici/offroad_alerts/green_wheel.png", 64, 64)),
      GreyBigButton("", "On some cars, the lane-keep button turns on steering only."),
      GreyBigButton("", "While engaged, you can override the accelerator, brake, and steering at any time."),
      GreyBigButton("", "Pressing the brake or cancel button disengages speed control."),
      GreyBigButton("", "See your car's manual for info and limits that may apply."),
      GreyBigButton("read more about\nsunnypilot docs", "swipe for QR code",
                    gui_app.texture("icons_mici/setup/small_slider/slider_arrow.png", 64, 56, flip_x=True)),
      QRCodeWidget("https://docs.sunnypilot.ai"),
      GreyBigButton("read more about\nsystem limitations", "swipe for QR code",
                    gui_app.texture("icons_mici/setup/small_slider/slider_arrow.png", 64, 56, flip_x=True)),
      QRCodeWidget("https://docs.comma.ai/limitations"),
      continue_button,
    ])


class TrainingGuideMadsSP(NavScroller):
  def __init__(self, continue_callback: Callable[[], None]):
    super().__init__()

    continue_button = BigPillButton("next")
    continue_button.set_click_callback(continue_callback)

    self._scroller.add_widgets([
      GreyBigButton("MADS\nsteering", "scroll to continue",
                    gui_app.texture("icons_mici/offroad_alerts/green_wheel.png", 64, 64)),
      GreyBigButton("", "Modular Assistive Driving System (MADS) is enabled by default in sunnypilot."),
      GreyBigButton("", "Steering may stay on after you brake or cancel, depending on your car and settings."),
      GreyBigButton("", "If MADS is set to pause, steering resumes when you release the brake."),
      GreyBigButton("", "Status dot: cyan is steering only, purple is speed only."),
      GreyBigButton("", "Green, orange, or red means both are on."),
      GreyBigButton("", "Some cars disengage both on brake. Customize MADS in sunnylink."),
      continue_button,
    ])


class TrainingGuideMaxSpeedSP(NavScroller):
  def __init__(self, continue_callback: Callable[[], None]):
    super().__init__()

    continue_button = BigPillButton("next")
    continue_button.set_click_callback(continue_callback)

    def speed_card(text: str, *shown_for: SpeedControl) -> GreyBigButton:
      card = GreyBigButton("", text)
      card.set_visible(lambda: ui_state.speed_control in shown_for)
      return card

    factory = (SpeedControl.FACTORY, SpeedControl.FACTORY_ALPHA_AVAILABLE)

    self._scroller.add_widgets([
      GreyBigButton("speed control", "scroll to continue",
                    gui_app.texture("icons_mici/longitudinal/speed_dial.png", 75, 64)),
      speed_card("On certain supported cars, sunnypilot controls your speed.", SpeedControl.SUNNYPILOT),
      speed_card("MAX on the screen is the fastest sunnypilot will drive, not a target.", SpeedControl.SUNNYPILOT),
      speed_card("It can slow for curves, stop for stop signs, stop for red lights, and more.", SpeedControl.SUNNYPILOT),
      speed_card("It can miss them. Be ready to brake.", SpeedControl.SUNNYPILOT),
      speed_card("Your car's factory cruise control manages speed.", *factory),
      speed_card("It won't stop for red lights or stop signs.", *factory),
      speed_card("sunnypilot speed control (alpha) is off. Turning it on may disable AEB.", SpeedControl.FACTORY_ALPHA_AVAILABLE),
      speed_card("Speed control depends on your car.", SpeedControl.UNKNOWN),
      speed_card("Don't expect it to stop for red lights or stop signs.", SpeedControl.UNKNOWN),
      GreyBigButton("", "Set your speed with your cruise control buttons."),
      continue_button,
    ])


class TrainingGuideLaneChangeSP(NavScroller):
  def __init__(self, continue_callback: Callable[[], None]):
    super().__init__()

    continue_button = BigPillButton("next")
    continue_button.set_click_callback(continue_callback)

    self._scroller.add_widgets([
      GreyBigButton("changing\nlanes", "scroll to continue",
                    gui_app.texture("icons_mici/onroad/turn_signal_left.png", 69, 64, flip_x=True)),
      GreyBigButton("", "sunnypilot can perform assisted lane changes while steering is active."),
      GreyBigButton("", "Above 20 mph (32 km/h), signal and nudge the wheel to initiate."),
      GreyBigButton("", "Check the lane is clear. Once started, sunnypilot won't stop for other cars.",
                    gui_app.texture("icons_mici/onroad/blind_spot_left.png", 64, 64)),
      continue_button,
    ])


class TrainingGuidePreDMTutorialSP(NavScroller):
  def __init__(self, continue_callback: Callable[[], None]):
    super().__init__()

    continue_button = BigPillButton("next")
    continue_button.set_click_callback(continue_callback)

    self._scroller.add_widgets([
      GreyBigButton("driver monitoring\ncheck", "scroll to continue",
                    gui_app.texture("icons_mici/setup/green_dm.png", 64, 64)),
      GreyBigButton("", "Next, we'll confirm comma four can see you."),
      GreyBigButton("", "sunnypilot uses the cabin camera to monitor driver attentiveness."),
      GreyBigButton("", "Distracted driving triggers alerts, lockout, and deceleration on supported cars."),
      GreyBigButton("", "If it does not have a clear view of the driver, unplug and remount."),
      continue_button,
    ])

  def show_event(self):
    super().show_event()
    ui_state.params.put_bool("IsDriverViewEnabled", True)


class TrainingGuideRecordFrontSP(NavScroller):
  def __init__(self, continue_callback: Callable[[], None]):
    super().__init__()

    def on_accept():
      ui_state.params.put_bool("RecordFront", True)
      continue_callback()

    def on_decline():
      ui_state.params.put_bool("RecordFront", False)
      continue_callback()

    self._accept_button = BigConfirmationCircleButton("allow data uploading", gui_app.texture("icons_mici/setup/driver_monitoring/dm_check.png", 64, 64),
                                                      on_accept, exit_on_confirm=False)

    self._decline_button = BigConfirmationCircleButton("no, don't upload", gui_app.texture("icons_mici/setup/cancel.png", 64, 64), on_decline,
                                                       exit_on_confirm=False)

    self._scroller.add_widgets([
      GreyBigButton("driver camera data", "do you want to share video data for training?",
                    gui_app.texture("icons_mici/setup/green_dm.png", 64, 64)),
      GreyBigButton("", "Sharing your data with comma helps improve openpilot and sunnypilot for everyone."),
      self._accept_button,
      self._decline_button,
    ])


class TrainingGuideSP(NavWidget):
  def __init__(self, completed_callback: Callable[[], None], skip_dm: bool = False):
    super().__init__()
    from openpilot.selfdrive.ui.mici.layouts.onboarding import TrainingGuideDMTutorial

    def next_step(i: int) -> Callable[[], None]:
      return lambda: gui_app.push_widget(self._steps[i]) if i < len(self._steps) else completed_callback()

    steps: list[Callable[..., Widget]] = [
      TrainingGuideAttentionNoticeSP,
      TrainingGuideEngageSP,
      TrainingGuideMadsSP,
      TrainingGuideMaxSpeedSP,
      TrainingGuideLaneChangeSP,
    ]
    if not skip_dm:
      steps += [TrainingGuidePreDMTutorialSP, TrainingGuideDMTutorial, TrainingGuideRecordFrontSP]
    self._steps: list[Widget] = [step(continue_callback=next_step(i + 1)) for i, step in enumerate(steps)]

    self._child(self._steps[0])
    self._steps[0].set_enabled(lambda: self.enabled and not self.is_dismissing)

  @property
  def first_step(self) -> Widget:
    return self._steps[0]

  def _render(self, _):
    self._steps[0].render(self._rect)


class ReviewTrainingGuideSP(TrainingGuideSP):
  def show_event(self):
    super().show_event()
    device.set_override_interactive_timeout(300)

  def hide_event(self):
    super().hide_event()
    device.set_override_interactive_timeout(None)
    ui_state.params.put_bool("IsDriverViewEnabled", False)
