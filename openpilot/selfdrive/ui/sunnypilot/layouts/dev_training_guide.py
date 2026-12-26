"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from collections.abc import Callable

import raylib_nb as rl
from openpilot.selfdrive.ui.layouts.training_guide import (
  BACK_RECT, BLUE, BODY_GAP, FINISH_RECT, GRAY, LEAD_RECT, MAX_SPEED_RECT,
  NAVY, NEXT_RECT, PEDAL_RECT, RED, RESTART_RECT, BackButton, ChecklistStep,
  GuideButton, HeroStep, PhotoStep, SectionStep, Span, Step, TextureLoader,
)
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.lib.multilang import tr_noop
from openpilot.system.ui.widgets import Widget

DEV_STEP_RECTS_SP = [
  FINISH_RECT, NEXT_RECT, LEAD_RECT, MAX_SPEED_RECT, PEDAL_RECT, NEXT_RECT, NEXT_RECT, FINISH_RECT,
]


class DevTrainingGuideSP(Widget):
  def __init__(self, completed_callback: Callable[[], None] | None = None,
               cancel_callback: Callable[[], None] | None = None):
    super().__init__()
    self._completed_callback = completed_callback
    self._cancel_callback = cancel_callback
    self._step = 0

    nxt = self._next
    loader = TextureLoader()

    intro = HeroStep(
      "bg_welcome",
      tr_noop("Developer Options Training"),
      tr_noop("Advanced vehicle-control and model features carry extra risk. Review these warnings before enabling them."),
      loader,
    )
    intro.add_control(GuideButton(tr_noop("Cancel"), self._cancel, rl.Color(64, 64, 64, 255), rl.WHITE), RESTART_RECT)
    intro.add_control(GuideButton(tr_noop("Begin Review"), nxt, rl.WHITE), FINISH_RECT)

    finish = HeroStep(
      "bg_finish",
      tr_noop("Developer Options Training Complete"),
      (
        tr_noop("You may now enable advanced Developer Options features."),
        tr_noop("Disable any feature or replay this guide anytime in Developer settings."),
      ),
      loader,
    )
    finish.add_control(GuideButton(tr_noop("Cancel"), self._cancel, rl.Color(64, 64, 64, 255), rl.WHITE), RESTART_RECT)
    finish.add_control(GuideButton(tr_noop("I Understand"), nxt, rl.WHITE), FINISH_RECT)

    self._steps: list[Step] = [
      intro,
      SectionStep(1, tr_noop("Alpha & Advanced Features"), (
        tr_noop("Developer options override stock vehicle behavior and unlock unfinished capabilities."),
        Span(tr_noop("These features are incomplete, risky, and may behave unpredictably."), underline=True),
        tr_noop("Only enable them if you understand what changes on your vehicle and can take over immediately."),
      ), RED, nxt, BODY_GAP),
      PhotoStep("limited", tr_noop("Alpha Longitudinal"), (
        tr_noop("Replaces factory Adaptive Cruise Control with sunnypilot speed control."),
        (
          tr_noop("WARNING: On most cars, this disables factory Automatic Emergency Braking (AEB)"),
          tr_noop("and Forward Collision Warning (FCW)."),
        ),
      ), tr_noop("Tap the lead car indicator"), "lead", RED, loader, LEAD_RECT, nxt),
      PhotoStep("max_speed", tr_noop("Advanced Models"), (
        tr_noop("Advanced models attempt speed, stop sign, traffic light, and lead vehicle recognition."),
        (
          tr_noop("These features are incomplete and risky."),
          tr_noop("Models can miss red lights, stop signs, speed limits, or stopped vehicles."),
        ),
      ), tr_noop("Tap the max speed"), "max_speed", NAVY, loader, MAX_SPEED_RECT, nxt),
      PhotoStep("disengage", tr_noop("Heightened Driver Attention"), (
        tr_noop("Without factory AEB and with incomplete scene recognition, advanced features require extra driver attention."),
        tr_noop("Always watch intersections, speed changes, and traffic ahead, and be ready to brake or steer at any instant."),
      ), tr_noop("Tap the brake pedal to acknowledge"), "pedal", BLUE, loader, PEDAL_RECT, nxt),
      SectionStep(2, tr_noop("Test & Debug Modes"), (
        tr_noop("Joystick Debug and Maneuver modes replace normal driving with raw or scripted test commands."),
        Span(tr_noop("Never enable test or maneuver modes on public roads."), underline=True),
        tr_noop("Use them only in a closed, empty test area with room to stop safely."),
      ), GRAY, nxt, BODY_GAP),
      ChecklistStep(tr_noop("Before enabling, confirm:"), (
        tr_noop("Alpha Longitudinal disables AEB on most cars."),
        tr_noop("Speed, stop, light & lead detection can fail."),
        tr_noop("Never run test modes on public roads."),
        tr_noop("I will stay alert and take over anytime."),
      ), "check", NAVY, nxt),
      finish,
    ]
    assert len(self._steps) == len(DEV_STEP_RECTS_SP)

    for step in self._steps:
      self._child(step)
    self._back_button = self._child(BackButton(self._back))
    self._back_button.set_visible(lambda: self._step > 0)
    loader.queue(list(dict.fromkeys(t for step in self._steps for t in step.textures())))

  def _next(self):
    self._step += 1
    if self._step >= len(self._steps):
      self._step = 0
      gui_app.pop_widget()
      if self._completed_callback:
        self._completed_callback()

  def _cancel(self):
    self._step = 0
    gui_app.pop_widget()
    if self._cancel_callback:
      self._cancel_callback()

  def _back(self):
    self._step = max(self._step - 1, 0)

  def _render(self, rect: rl.Rectangle):
    self._steps[self._step].render(rect)

    if 0 < self._step < len(self._steps) - 1:
      h = 20
      w = int((self._step / (len(self._steps) - 1)) * rect.width)
      rl.draw_rectangle(int(rect.x), int(rect.y + rect.height - h), w, h, rl.Color(220, 56, 56, 255))

    self._back_button.render(rl.Rectangle(rect.x + BACK_RECT.x, rect.y + BACK_RECT.y, BACK_RECT.width, BACK_RECT.height))
    return -1
