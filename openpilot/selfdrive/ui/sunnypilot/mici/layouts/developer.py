"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from collections.abc import Callable

from openpilot.selfdrive.ui.layouts.settings.common import restart_needed_callback
from openpilot.selfdrive.ui.mici.layouts.settings.developer import DeveloperLayoutMici
from openpilot.selfdrive.ui.mici.widgets.button import BigButton, GreyBigButton
from openpilot.selfdrive.ui.mici.widgets.dialog import BigConfirmationCircleButton
from openpilot.selfdrive.ui.sunnypilot.mici.layouts.dev_training_guide import DevTrainingGuideMiciSP
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.sunnypilot.common.dev_training import has_completed_dev_training, mark_dev_training_completed
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.widgets.scroller import NavScroller


class AlphaLongConfirmPageSP(NavScroller):
  def __init__(self, on_confirm: Callable[[], None]):
    super().__init__()

    accept = BigConfirmationCircleButton(
      "enable alpha\nlongitudinal",
      gui_app.texture("icons_mici/setup/driver_monitoring/dm_check.png", 64, 64),
      lambda: self.dismiss(on_confirm),
    )

    self._scroller.add_widgets([
      GreyBigButton("enabling alpha\nlongitudinal", "scroll to continue",
                    gui_app.texture("icons_mici/setup/warning.png", 64, 64)),
      GreyBigButton("", "WARNING: On most cars, this disables factory Automatic Emergency Braking (AEB)."),
      GreyBigButton("", "On this car, sunnypilot defaults to the stock system's built-in ACC."),
      GreyBigButton("", "Enabling this switches to sunnypilot longitudinal control."),
      accept,
    ])


class DeveloperLayoutMiciSP(DeveloperLayoutMici):
  def __init__(self):
    super().__init__()
    self._dev_training_btn = BigButton(
      "developer\ntraining guide",
      "",
      gui_app.texture("icons_mici/setup/warning.png", 64, 64),
      description="Review warnings for Alpha Longitudinal, advanced models, and test modes.",
    )
    self._dev_training_btn.set_click_callback(self._on_review_dev_training)
    self._dev_training_btn.set_enabled(lambda: ui_state.is_offroad())
    self._scroller.add_widget(self._dev_training_btn)

  def _on_review_dev_training(self):
    def on_done():
      mark_dev_training_completed(ui_state.params)
      gui_app.pop_widgets_to(self, self._update_toggles)

    gui_app.push_widget(DevTrainingGuideMiciSP(
      completed_callback=on_done,
      cancel_callback=lambda: gui_app.pop_widgets_to(self),
    ))

  def _require_dev_training(self, toggle, on_allowed: Callable[[], None]):
    if has_completed_dev_training(ui_state.params):
      on_allowed()
      return

    toggle.set_checked(False)

    def on_complete():
      mark_dev_training_completed(ui_state.params)
      gui_app.pop_widgets_to(self, on_allowed)

    gui_app.push_widget(DevTrainingGuideMiciSP(
      completed_callback=on_complete,
      cancel_callback=lambda: gui_app.pop_widgets_to(self, self._update_toggles),
    ))

  def _on_joystick_debug_mode(self, state: bool):
    if state:
      def enable():
        self._joystick_toggle.set_checked(True)
        super(DeveloperLayoutMiciSP, self)._on_joystick_debug_mode(True)
      self._require_dev_training(self._joystick_toggle, enable)
    else:
      super()._on_joystick_debug_mode(False)

  def _on_long_maneuver_mode(self, state: bool):
    if state:
      def enable():
        self._long_maneuver_toggle.set_checked(True)
        super(DeveloperLayoutMiciSP, self)._on_long_maneuver_mode(True)
      self._require_dev_training(self._long_maneuver_toggle, enable)
    else:
      super()._on_long_maneuver_mode(False)

  def _on_lat_maneuver_mode(self, state: bool):
    if state:
      def enable():
        self._lat_maneuver_toggle.set_checked(True)
        super(DeveloperLayoutMiciSP, self)._on_lat_maneuver_mode(True)
      self._require_dev_training(self._lat_maneuver_toggle, enable)
    else:
      super()._on_lat_maneuver_mode(False)

  def _on_alpha_long_enabled(self, state: bool):
    def do_toggle(_state: bool):
      ui_state.params.put_bool("AlphaLongitudinalEnabled", _state, block=True)
      restart_needed_callback()
      self._update_toggles()

    if state:
      self._alpha_long_toggle.set_checked(False)
      self._require_dev_training(
        self._alpha_long_toggle,
        lambda: gui_app.push_widget(AlphaLongConfirmPageSP(lambda: do_toggle(True))),
      )
    else:
      do_toggle(False)
