"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from collections.abc import Callable

import raylib_nb as rl
from openpilot.selfdrive.ui.layouts.training_guide import (
  ALERT_RECT, ASSETS, BACK_RECT, BEGIN_RECT, BLUE, BODY_GAP, BODY_LINE, BODY_SIZE,
  DM_NO_RECT, DM_YES_RECT, DRIVER_RECT, FINISH_RECT, GRAY, GREEN, LEAD_RECT, MARGIN,
  MAX_SPEED_RECT, NAVY, NEXT_RECT, PATH_RECT, PEDAL_RECT, PHOTO_X, RED, RESTART_RECT,
  SET_RECT, TEAL, TITLE_LINE, TITLE_SIZE, WHEEL_RECT, BackButton, ChecklistStep,
  GuideButton, HeroStep, PhotoStep, SectionStep, Span, Step, TapArea, TextureLoader,
  _font, _shade, _wrap, draw_distracted_screen, draw_paragraphs,
)
from openpilot.selfdrive.ui.onroad.augmented_road_view import BORDER_COLORS
from openpilot.selfdrive.ui.sunnypilot.ui_state import SpeedControl
from openpilot.selfdrive.ui.ui_state import UIStatus, ui_state
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.lib.multilang import tr, tr_noop
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.widgets import Widget

MADS_RECT = rl.Rectangle(PHOTO_X, 0, 810, 1080)

STEP_RECTS_SP = [
  BEGIN_RECT, NEXT_RECT, NEXT_RECT, PATH_RECT, LEAD_RECT, NEXT_RECT, SET_RECT, MADS_RECT,
  DRIVER_RECT, ALERT_RECT, DM_NO_RECT, MAX_SPEED_RECT, NEXT_RECT, WHEEL_RECT, NEXT_RECT,
  NEXT_RECT, PEDAL_RECT, NEXT_RECT, NEXT_RECT, FINISH_RECT,
]


FACTORY_SPEED = (
  tr_noop("Your car's factory cruise control manages speed."),
  tr_noop("It won't stop for red lights or stop signs."),
)
SPEED_CONTROL_TEXT = {
  SpeedControl.UNKNOWN: (
    tr_noop("Speed control depends on your car."),
    tr_noop("Don't expect it to stop for red lights or stop signs."),
  ),
  SpeedControl.SUNNYPILOT: (
    tr_noop("When sunnypilot controls speed, this is a maximum, not a target speed. sunnypilot may slow for curves, red lights, and stop signs."),
    tr_noop("It can miss them. Be ready to brake."),
  ),
  SpeedControl.FACTORY: FACTORY_SPEED,
  SpeedControl.FACTORY_ALPHA_AVAILABLE: (
    *FACTORY_SPEED,
    tr_noop("sunnypilot speed control (alpha) is off. Turning it on may disable AEB."),
  ),
}


class MaxSpeedStep(PhotoStep):
  def _draw(self, rect: rl.Rectangle):
    self._body = (
      tr_noop("Set your speed with your cruise control buttons. It shows as MAX in the upper left corner."),
      SPEED_CONTROL_TEXT[ui_state.speed_control],
    )
    super()._draw(rect)


class MadsStatusStep(Step):
  _STATUS_CARDS = (
    (UIStatus.ENGAGED, tr_noop("Green: Steering + Speed")),
    (UIStatus.LAT_ONLY, tr_noop("Cyan: Steering Only (MADS)")),
    (UIStatus.LONG_ONLY, tr_noop("Purple: Speed Only")),
  )

  def __init__(self, icon: str, title: str, body: tuple, prompt: str, colors, loader: TextureLoader,
               on_next: Callable[[], None]):
    super().__init__(colors[0])
    self._icon = f"{ASSETS}/icon_{icon}.png"
    self._title = title
    self._body = body
    self._prompt = prompt
    self._photo = f"{ASSETS}/photo_path.png"
    self._loader = loader
    self.add_control(TapArea(on_next), MADS_RECT)

  def textures(self) -> list[str]:
    return [self._photo]

  def _draw_status_cards(self, rect: rl.Rectangle):
    panel = rl.Rectangle(rect.x + PHOTO_X, rect.y, rect.width - PHOTO_X, rect.height)
    rl.draw_rectangle_rec(panel, rl.Color(24, 28, 32, 255))

    photo = self._loader.get(self._photo)
    src = rl.Rectangle(0, 320, photo.width, 320)
    card_w, card_h = 650, 280
    card_x = panel.x + (panel.width - card_w) / 2
    border_pad = 16
    banner_h = 74
    bold = _font(True)

    for idx, (status, label_key) in enumerate(self._STATUS_CARDS):
      card_y = rect.y + 80 + idx * 320
      card = rl.Rectangle(card_x, card_y, card_w, card_h)
      border_color = BORDER_COLORS[status]
      rl.draw_rectangle_rounded(card, 0.14, 10, border_color)

      inner = rl.Rectangle(card.x + border_pad, card.y + border_pad,
                           card.width - 2 * border_pad, card.height - 2 * border_pad)
      rl.draw_texture_pro(photo, src, inner, rl.Vector2(0, 0), 0, rl.WHITE)

      banner = rl.Rectangle(inner.x, inner.y + inner.height - banner_h, inner.width, banner_h)
      rl.draw_rectangle_rec(banner, rl.Color(0, 0, 0, 195))

      label = tr(label_key)
      font_size = 36
      max_w = banner.width - 32
      text_size = measure_text_cached(bold, label, font_size)
      if text_size.x > max_w and text_size.x > 0:
        font_size = max(24, int(font_size * max_w / text_size.x))
        text_size = measure_text_cached(bold, label, font_size)
      rl.draw_text_ex(bold, label, rl.Vector2(banner.x + (banner.width - text_size.x) / 2,
                                              banner.y + (banner.height - text_size.y) / 2),
                      font_size, 0, rl.WHITE)

  def _draw(self, rect: rl.Rectangle):
    self._draw_status_cards(rect)

    title = Span(self._title, bold=True)
    title_x = MARGIN + 196
    title_width = PHOTO_X - title_x - MARGIN
    title_lines = len(_wrap(title, TITLE_SIZE, title_width))
    title_y = 136 - (title_lines - 1) * 23
    icon = gui_app.texture(self._icon)
    rl.draw_texture_v(icon, rl.Vector2(rect.x + MARGIN, rect.y + 112 + (title_lines - 1) * 25), rl.WHITE)
    draw_paragraphs((title,), rect.x + title_x, rect.y + title_y, title_width, TITLE_SIZE, TITLE_LINE)
    body_y = rect.y + 307 + (title_lines - 1) * 50
    draw_paragraphs(self._body, rect.x + MARGIN, body_y, PHOTO_X - 2 * MARGIN, BODY_SIZE, BODY_LINE, BODY_GAP)
    draw_paragraphs((Span(self._prompt, bold=True),), rect.x + MARGIN, rect.y + 894, PHOTO_X - 2 * MARGIN, BODY_SIZE, BODY_LINE)


class TrainingGuideSP(Widget):
  def __init__(self, completed_callback=None):
    super().__init__()
    self._completed_callback = completed_callback
    self._step = 0

    nxt = self._next
    loader = TextureLoader()

    welcome = HeroStep(
      "bg_welcome",
      tr_noop("Welcome to sunnypilot"),
      tr_noop("Let's review the functionality and limitations of sunnypilot before getting started."),
      loader,
    )
    welcome.add_control(GuideButton(tr_noop("Begin Training"), nxt, rl.WHITE), BEGIN_RECT)

    dm_record = PhotoStep("driver", tr_noop("Improve Driver Monitoring"), (
      (
        tr_noop("Help improve driver monitoring by sharing your driver camera data with comma for the training data set."),
        tr_noop("Your preference can be changed at any time in Settings. Would you like to share your data?"),
      ),
    ), None, "driver_cam", TEAL, loader)
    dm_record.add_control(GuideButton(tr_noop("No"), lambda: self._record_front(False), _shade(TEAL[0], -0.55), rl.WHITE), DM_NO_RECT)
    dm_record.add_control(GuideButton(tr_noop("Yes"), lambda: self._record_front(True), rl.WHITE), DM_YES_RECT)

    finish = HeroStep(
      "bg_finish",
      tr_noop("Congratulations! You have completed sunnypilot training."),
      (
        tr_noop("This guide can be replayed at any time from Device settings."),
        tr_noop("Learn more at docs.sunnypilot.ai and community.sunnypilot.ai."),
      ),
      loader,
    )
    finish.add_control(GuideButton(tr_noop("Restart"), self._restart, rl.Color(64, 64, 64, 255), rl.WHITE), RESTART_RECT)
    finish.add_control(GuideButton(tr_noop("Finish Training"), nxt, rl.WHITE), FINISH_RECT)

    self._steps: list[Step] = [
      welcome,
      SectionStep(1, tr_noop("What is sunnypilot?"), (
        tr_noop("sunnypilot is an advanced driver assistance system."),
        Span(tr_noop("A driver assistance system is not a self-driving car."), underline=True),
        (
          tr_noop("This means sunnypilot is designed to work with you, not without you."),
          tr_noop("Your attention is required at all times to drive with sunnypilot."),
        ),
      ), NAVY, nxt),
      ChecklistStep(tr_noop("Before we continue, please confirm the following:"), (
        tr_noop("I will keep my eyes on the road."),
        tr_noop("I will be ready to take over at any time."),
        tr_noop("I will be ready to take over at any time!"),
      ), "check", GREEN, nxt),
      PhotoStep("path", tr_noop("The Driving Path"), (
        tr_noop("sunnypilot uses the road-facing camera to plan the best path to drive."),
        tr_noop("Alongside this path, lane lines are displayed in white and road edges are displayed in red."),
      ), tr_noop("Tap the driving path to continue"), "path", NAVY, loader, PATH_RECT, nxt),
      PhotoStep("lead", tr_noop("The Lead Car Indicator"), ((
        tr_noop("The lead car indicator is displayed as a triangle under the lead car."),
        tr_noop("sunnypilot can detect 2 cars simultaneously. The second triangle will appear when a cut-in is detected."),
        tr_noop("If no triangle is present, your car may be using its stock ACC system, and some sunnypilot features may not be available."),
        "–",
        Span(tr_noop("Tap the lead car indicator"), bold=True),
      ),), None, "lead", NAVY, loader, LEAD_RECT, nxt),
      SectionStep(2, tr_noop("Engaging and controlling sunnypilot"), (
        (
          tr_noop("sunnypilot is controlled using your car's cruise control and lane-keep inputs."),
          tr_noop("These are usually located on the steering wheel or on a control lever near the steering column."),
        ),
      ), TEAL, nxt),
      PhotoStep("engage", tr_noop("Engage sunnypilot"), (
        (
          tr_noop("Press “SET” to start steering and speed control together."),
          tr_noop("On some cars, turning on cruise control or pressing the lane-keep button starts steering only."),
        ),
        tr_noop("Screen borders show active controls: green for both, cyan for steering only, and purple for speed only."),
      ), tr_noop("Tap “SET” in the image to continue"), "set", TEAL, loader, SET_RECT, nxt),
      MadsStatusStep("engage", tr_noop("MADS Steering"), (
        tr_noop("Modular Assistive Driving System (MADS) is enabled by default in sunnypilot."),
        tr_noop("MADS keeps steering assistance independent of cruise control. Customize it anytime in Settings > Steering > Customize MADS."),
      ), tr_noop("Tap the status preview to continue"), TEAL, loader, nxt),
      PhotoStep("driver", tr_noop("Driver Monitoring"), (
        (
          tr_noop("sunnypilot monitors your awareness through the device's driver-facing camera."),
          tr_noop("If sunnypilot senses that your eyes aren't on the road, the system will go through a series of alerts and actions."),
        ),
      ), tr_noop("Tap the driver to continue"), "driver", TEAL, loader, DRIVER_RECT, nxt),
      PhotoStep("distracted", tr_noop("Distracted Driving"), (
        (
          tr_noop("You must pay attention at all times."),
          tr_noop("If you are distracted, sunnypilot shows escalating alerts and locks you out from engaging."),
          tr_noop("On cars where sunnypilot controls speed, persistent distraction will begin decelerating the vehicle."),
        ),
      ), tr_noop("Tap the alert to continue"), "alert", TEAL, loader, ALERT_RECT, nxt, draw_distracted_screen),
      dm_record,
      MaxSpeedStep("max_speed", tr_noop("Set Your Speed"), (), tr_noop("Tap the max speed to continue"), "max_speed", TEAL, loader, MAX_SPEED_RECT, nxt),
      SectionStep(3, tr_noop("How to change lanes with sunnypilot"), (
        (
          tr_noop("If you are traveling above 20 mph (32 km/h) with steering active, sunnypilot can perform a lane change."),
          tr_noop("Keep in mind that it is not capable of checking if a lane change is safe. This is your job."),
          tr_noop("Once initiated, sunnypilot will change lanes regardless if another vehicle is present."),
        ),
      ), GRAY, nxt),
      PhotoStep("lane_change", tr_noop("Perform Lane Change"), (
        (
          tr_noop("With sunnypilot steering active (including MADS), turn on your signal and check your surroundings."),
          tr_noop("When it's safe, gently nudge the steering wheel towards your desired lane."),
          tr_noop("The sequence of turn signal and wheel nudge will prompt sunnypilot to change lanes."),
        ),
      ), tr_noop("Tap the steering wheel to continue"), "wheel", GRAY, loader, WHEEL_RECT, nxt),
      SectionStep(4, tr_noop("How to disengage sunnypilot"), (
        tr_noop("Press the brake pedal or your car's cancel button to disengage speed control."),
        (
          tr_noop("When you brake, steering may stay on, turn off, or pause until you release the brake."),
          tr_noop("This depends on your car and MADS settings."),
        ),
      ), BLUE, nxt, BODY_GAP),
      SectionStep("limited", tr_noop("Limited Features"), (
        tr_noop("sunnypilot will not recognize scenarios like construction zones, close cut-ins, or pedestrians."),
        tr_noop("You must stay alert and be ready to retake control of the vehicle at all times."),
        tr_noop("Read more at docs.sunnypilot.ai and docs.comma.ai/limitations."),
      ), BLUE, nxt, BODY_GAP),
      PhotoStep("disengage", tr_noop("Disengage sunnypilot"), (
        tr_noop("You can override the accelerator, brake, and steering at any time."),
        (
          tr_noop("Braking or pressing cancel disengages speed control."),
          tr_noop("Steering may stay on, depending on your car and MADS settings."),
        ),
      ), tr_noop("Tap the brake pedal to continue"), "pedal", BLUE, loader, PEDAL_RECT, nxt),
      ChecklistStep(tr_noop("Let's review. sunnypilot can:"), (
        tr_noop("Plan a driving path and assist steering via MADS."),
        tr_noop("Maintain a maximum speed on supported cars."),
        tr_noop("Maintain a safe distance from a lead car on supported cars."),
        tr_noop("Change lanes with driver assistance."),
      ), "check", GREEN, nxt),
      ChecklistStep(tr_noop("sunnypilot cannot:"), (
        tr_noop("Stop reliably for red lights and stop signs."),
        tr_noop("See other cars during a lane change."),
        tr_noop("Avoid construction barriers, cones, or pedestrians."),
        tr_noop("React to unsafe situations like close vehicle cut-ins or road hazards."),
      ), "cross", RED, nxt),
      finish,
    ]
    assert len(self._steps) == len(STEP_RECTS_SP)

    for step in self._steps:
      self._child(step)
    self._back_button = self._child(BackButton(self._back))
    self._back_button.set_visible(lambda: self._step > 0)
    loader.queue(list(dict.fromkeys(t for step in self._steps for t in step.textures())))

  def _next(self):
    self._step += 1
    if self._step >= len(self._steps):
      self._step = 0
      if self._completed_callback:
        self._completed_callback()

      gui_app.pop_widget()

  def _back(self):
    self._step = max(self._step - 1, 0)

  def _restart(self):
    self._step = 0

  def _record_front(self, record: bool):
    ui_state.params.put_bool("RecordFront", record, block=True)
    self._next()

  def _render(self, rect: rl.Rectangle):
    self._steps[self._step].render(rect)

    if 0 < self._step < len(self._steps) - 1:
      h = 20
      w = int((self._step / (len(self._steps) - 1)) * rect.width)
      rl.draw_rectangle(int(rect.x), int(rect.y + rect.height - h), w, h, rl.Color(70, 91, 234, 255))

    self._back_button.render(rl.Rectangle(rect.x + BACK_RECT.x, rect.y + BACK_RECT.y, BACK_RECT.width, BACK_RECT.height))
    return -1
