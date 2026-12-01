"""ICBM on a car whose PCM holds the set speed (pcmCruise, not pcmCruiseSpeed; stock longitudinal): when the PCM's set
speed shows only after the engage, openpilot's set speed takes it then, and ICBM never presses toward an unset one.
sunnypilot#2114.

The real VCruiseHelper and ICBM controller are stepped at 100 Hz. The planner is stood in for by min(set speed,
V_CRUISE_MAX, limit) at 20 Hz, reaching ICBM one frame later, in each of its five phases; Speed Limit Assist by its state.
"""
import unittest

from opendbc.car import structs
from opendbc.car.structs import car
from openpilot.cereal import custom
from openpilot.common.constants import CV
from openpilot.selfdrive.car.cruise import VCruiseHelper, V_CRUISE_MAX, V_CRUISE_UNSET
from openpilot.sunnypilot.selfdrive.car.cruise_ext import CRUISE_BUTTON_TIMER
from openpilot.sunnypilot.selfdrive.car.intelligent_cruise_button_management.controller import IntelligentCruiseButtonManagement

ButtonType = car.CarState.ButtonEvent.Type
SendButtonState = custom.IntelligentCruiseButtonManagement.SendButtonState
LATE = 4      # frames after the engage before the PCM's set speed shows
SETTLE = 20   # frames (0.2 s) a press begun before the set speed showed stays the PCM's after its release


class Car:
  """Stock ACC with ICBM. Display values (`shown`) are in the app's unit (mph, or km/h with metric=True) unless `unit`
  says otherwise. The planner's target reaches ICBM at 20 Hz, one frame late; `phase` shifts its frames."""
  def __init__(self, brand="honda", pcm_cruise=True, pcm_cruise_speed=False, metric=False, phase=0):
    self.CP = structs.CarParams(brand=brand, pcmCruise=pcm_cruise, openpilotLongitudinalControl=False).as_reader()
    self.CP_SP = custom.CarParamsSP(pcmCruiseSpeed=pcm_cruise_speed, intelligentCruiseButtonManagementAvailable=True).as_reader()
    self.metric = metric
    self.unit = CV.KPH_TO_MS if metric else CV.MPH_TO_MS
    self.helper = VCruiseHelper(self.CP, self.CP_SP)
    self.icbm = IntelligentCruiseButtonManagement(self.CP, self.CP_SP)
    self.helper.custom_acc_enabled = False   # ordinary 1 mph / 5 mph steps, whatever this machine's settings say
    # both start from the module's shared timer dictionary; a test that ends with a button held must not leak
    self.helper.enable_button_timers = dict.fromkeys(CRUISE_BUTTON_TIMER, 0)
    self.icbm.cruise_button_timers = dict.fromkeys(CRUISE_BUTTON_TIMER, 0)
    self.frame = 0
    self.phase = phase
    self.limit = 0.   # Speed Limit Assist active with this limit (display unit) when non-zero
    self.enabled_prev = False
    self.CS_prev = None
    self.sent = []
    self.ego = 15.6   # m/s
    self.plan = custom.LongitudinalPlanSP(vTarget=V_CRUISE_MAX * CV.KPH_TO_MS).as_reader()   # cruise not set yet
    self.plan_next = None
    self.plan_stuck_from, self.plan_stuck_until = 10**9, 10**9   # frames in between, no planner message arrives
    self.queue, self.cs_delay = [], 0   # car states ICBM is behind by

  def step(self, shown: float, button=None, pressed=False, late=LATE, enabled=True, unit=None, gas=False) -> None:
    """One 10 ms frame, openpilot engaged unless enabled=False (the PCM's cruise stays on). The display reads 0 for the
    first `late` frames."""
    speed = 0.0 if self.frame < late else float(shown) * (unit or self.unit)
    events = [{"type": button, "pressed": pressed}] if button is not None else []
    CS = car.CarState(vEgo=self.ego, gasPressed=gas, buttonEvents=events,
                      cruiseState={"available": True, "enabled": True, "speed": speed, "speedCluster": speed}).as_reader()
    sla = custom.LongitudinalPlanSP()
    if self.limit:
      sla.speedLimit.resolver.speedLimitValid = True
      sla.speedLimit.resolver.speedLimitFinalLast = self.limit * self.unit
      sla.speedLimit.assist.state = "active"
    self.helper.update_speed_limit_assist(self.metric, sla.as_reader())
    self.helper.update_v_cruise(CS, enabled, self.metric)
    if enabled and not self.enabled_prev:
      self.helper.initialize_v_cruise(self.CS_prev if self.CS_prev is not None else CS, 0)
    self.enabled_prev, self.CS_prev = enabled, CS
    if self.plan_next is not None and self.frame < self.plan_stuck_from:
      self.plan, self.plan_next = self.plan_next, None
    elif self.plan_next is not None and self.frame >= self.plan_stuck_until:
      self.plan, self.plan_next = self.plan_next, None
    CS_published = car.CarState(vEgo=self.ego, gasPressed=gas, buttonEvents=events, vCruise=float(self.helper.v_cruise_kph),
                                cruiseState={"available": True, "enabled": True, "speed": speed, "speedCluster": speed}).as_reader()
    if (self.frame + self.phase) % 5 == 0:
      target = min(CS_published.vCruise, V_CRUISE_MAX) * CV.KPH_TO_MS   # as the planner reads it, in the message's Float32
      if self.limit:
        target = min(target, self.limit * self.unit)
      self.plan_next = custom.LongitudinalPlanSP(vTarget=target).as_reader()
    self.queue.append(CS_published)
    CS_seen = self.queue.pop(0) if len(self.queue) > self.cs_delay else self.queue[0]   # an older car state reaching ICBM
    self.icbm.run(CS_seen, car.CarControl(enabled=enabled).as_reader(), self.plan, self.metric)
    self.sent.append(self.icbm.cruise_button)
    self.frame += 1

  def run(self, shown: float, frames: int, **kwargs) -> None:
    for _ in range(frames):
      self.step(shown, **kwargs)

  def tap(self, button, after: float, before: float) -> None:
    self.step(before, button, True)
    self.run(before, 9)
    self.step(after, button, False)   # the PCM moves its own set speed one step per tap

  def run_pcm(self, shown: float, frames: int, **kwargs) -> float:
    """Like run, with the PCM taking one ICBM press (a step every 10 frames) as one display unit; returns the display."""
    for f in range(frames):
      self.step(shown, **kwargs)
      if f % 10 == 9:
        if self.icbm.cruise_button == SendButtonState.increase:
          shown += 1
        elif self.icbm.cruise_button == SendButtonState.decrease:
          shown -= 1
    return shown

  @property
  def target(self) -> int:
    """openpilot's set speed in the app's unit, rounded as ICBM rounds it."""
    return round(float(self.helper.v_cruise_kph) * (1. if self.metric else CV.KPH_TO_MPH))

  @property
  def increased(self) -> bool:
    return SendButtonState.increase in self.sent

  @property
  def decreased(self) -> bool:
    return SendButtonState.decrease in self.sent


class TestLateSetSpeed(unittest.TestCase):
  """The issue: the PCM's set speed shows after the engage."""

  def test_a_late_set_speed_becomes_the_target_and_icbm_holds(self):
    # #2114: engaged at 47 mph, the display reads 0 at first; any delay, any planner phase
    for late in (1, LATE, 50, 51):
      for phase in range(5):
        with self.subTest(late=late, phase=phase):
          car = Car(phase=phase)
          car.ego = 47 * CV.MPH_TO_MS
          car.run(47, 600, late=late)
          self.assertEqual(car.target, 47)
          self.assertFalse(car.increased or car.decreased)

  def test_a_planner_message_from_before_the_set_speed_shows(self):
    # the plan from while the set speed was unset (90 mph) is the last one ICBM has, for 0.25 s after the display shows
    for phase in range(5):
      with self.subTest(phase=phase):
        car = Car(phase=phase)
        car.ego = 47 * CV.MPH_TO_MS
        car.plan_stuck_from, car.plan_stuck_until = 45, 76
        car.run(47, 200, late=51)
        self.assertEqual(car.target, 47)
        self.assertFalse(car.increased)

  def test_a_zero_reading_with_the_set_speed_known_only_pauses(self):
    # a momentary 0 on the display does not raise or block a decrease to the limit for longer than the reading lasts
    car = Car()
    car.run(47, 100, late=0)
    car.limit = 35
    car.run(47, 40, late=0)
    before = len(car.sent)
    for _ in range(4):
      car.step(0, late=0)
      car.run(47, 14, late=0)
    self.assertTrue(SendButtonState.decrease in car.sent[before:])
    self.assertNotIn(SendButtonState.increase, car.sent)

  def test_a_car_state_older_than_the_plan_does_not_press_down(self):
    # the car state ICBM reads is 10 frames behind the plan: the plan already has the new, higher limit while the car
    # state still carries the lower one. ICBM may hold until it catches up, it does not keep pressing down
    for phase in range(5):
      with self.subTest(phase=phase):
        car = Car(phase=phase)
        car.cs_delay = 10
        car.run(60, 100, late=0)
        car.limit = 55
        car.run(60, 62, late=0)
        self.assertTrue(SendButtonState.decrease in car.sent)     # it was stepping down to 55
        car.limit = 65
        start = len(car.sent)
        car.run(60, 10, late=0)                               # the new plan is there within 6 frames, the car state is not
        self.assertNotIn(SendButtonState.decrease, car.sent[start + 7:])
        car.run(60, 100, late=0)
        self.assertTrue(SendButtonState.increase in car.sent[start:])

  def test_a_half_unit_set_speed_holds_on_its_own_step(self):
    # metric 72.5: the planner rounds it to 73 after a Float32 m/s; with 73 showing nothing is pressed, with 72 Set+
    for shown, want in ((73, None), (72, SendButtonState.increase)):
      with self.subTest(shown=shown):
        car = Car(metric=True)
        car.run(65, 20, late=0)
        car.helper.v_cruise_kph = 72.5
        car.run(shown, 300, late=0)
        if want is None:
          self.assertFalse(car.increased or car.decreased)
        else:
          self.assertTrue(want in car.sent)

  def test_a_negative_reading_gets_no_presses(self):
    # nothing is pressed on it, nor on the set speed that shows afterwards, whatever plan ICBM last had
    for phase in range(5):
      for stuck in (10**9, 55):
        with self.subTest(phase=phase, stuck=stuck):
          car = Car(metric=True, phase=phase)
          car.plan_stuck_from, car.plan_stuck_until = stuck, 86
          car.run(-1, 60, late=0)
          car.run(72, 300, late=0)
          self.assertFalse(car.increased or car.decreased)

  def test_set_minus_after_a_late_set_speed_steps_down_from_it(self):
    car = Car()
    car.ego = 47 * CV.MPH_TO_MS
    car.run(47, 400, late=50)
    car.tap(ButtonType.decelCruise, 46, 47)
    car.run(46, 400)
    self.assertEqual(car.target, 46)
    self.assertFalse(car.increased)

  def test_a_cluster_that_shows_no_set_speed_gets_no_presses(self):
    # a target from elsewhere (Speed Limit Assist) while the cluster reads 0: nothing to step from
    car = Car()
    car.limit = 40
    car.run(35, 300, late=10_000)
    self.assertFalse(car.increased or car.decreased)


class TestPressesAroundTheFirstReading(unittest.TestCase):
  """A Set+/Set- begun before the set speed showed is the PCM's to apply; one begun after is openpilot's."""

  def test_a_tap_released_before_the_set_speed_shows(self):
    car = Car()
    car.step(35)                                    # engage
    car.step(35, ButtonType.decelCruise, True)
    car.step(35, ButtonType.decelCruise, False)     # still before the display shows (LATE frames)
    car.run(34, 400)                                # the PCM shows its result, 34
    self.assertEqual(car.target, 34)
    car.tap(ButtonType.decelCruise, 33, 34)
    car.run(33, 500)
    self.assertEqual(car.target, 33)
    self.assertFalse(car.increased)

  def test_a_tap_released_on_the_frame_the_set_speed_shows(self):
    car = Car()
    car.run(35, LATE - 1)
    car.step(35, ButtonType.decelCruise, True)
    car.step(34, ButtonType.decelCruise, False)     # the first non-zero reading is the tap's result
    car.run(34, 500)
    self.assertEqual(car.target, 34)                # counted once
    self.assertFalse(car.increased or car.decreased)

  def test_a_press_held_across_the_first_reading(self):
    # held from before the display shows until well after: the PCM steps down while it is held, the target follows
    car = Car()
    car.step(35)
    car.step(35, ButtonType.decelCruise, True)
    for mph in (35, 34, 33, 32, 31, 30):
      car.run(mph, 50)
    car.step(30, ButtonType.decelCruise, False)
    car.run(30, 500)
    self.assertEqual(car.target, 30)
    self.assertFalse(car.increased)

  def test_the_display_updating_after_the_release(self):
    # the PCM's button and its displayed set speed come in different messages: the last frame of the 0.2 s counts
    car = Car()
    car.step(35)
    car.step(35, ButtonType.decelCruise, True)
    car.run(35, 8)
    car.step(35, ButtonType.decelCruise, False)     # released; the display still shows 35
    car.run(35, SETTLE - 1)
    car.run(34, 500)                                # and shows 34 on the window's last frame
    self.assertEqual(car.target, 34)
    self.assertFalse(car.increased)

  def test_a_second_tap(self):
    # inside the 0.2 s after the first release it is the PCM's: the target is what the PCM shows, taken (33) or refused (34),
    # whenever the first tap's result arrives; later it is openpilot's to count, whether the PCM takes it or refuses it
    for gap, pcm_after, want in ((SETTLE - 1, 34, 34), (SETTLE - 1, 33, 33), (SETTLE + 5, 34, 33), (SETTLE + 5, 33, 33)):
      with self.subTest(gap=gap, pcm_after=pcm_after):
        car = Car()
        car.step(35)
        car.step(35, ButtonType.decelCruise, True)
        car.step(34, ButtonType.decelCruise, False, late=2)
        car.run(34, gap, late=0)
        car.tap(ButtonType.decelCruise, pcm_after, 34)
        car.run(pcm_after, 500, late=0)
        self.assertEqual(car.target, want)
        self.assertNotIn(SendButtonState.increase, car.sent)

  def test_the_first_taps_result_around_the_second_press(self):
    # Set- at frame 1-10 and 18-28: the display shows 34 at frame 17, 18 or 19, then 33 after the second release
    for shown_at in (17, 18, 19):
      for phase in range(5):
        for button, end, want in ((ButtonType.decelCruise, 33, 33), (ButtonType.accelCruise, 35, 35)):
          with self.subTest(shown_at=shown_at, phase=phase, button=button):
            car = Car(phase=phase)
            for frame in range(400):   # engaged on frame 0
              shown = 35 if frame < shown_at else (34 if frame < 28 else end)
              press = {1: (ButtonType.decelCruise, True), 10: (ButtonType.decelCruise, False),
                       18: (button, True), 28: (button, False)}.get(frame)
              car.step(shown, *(press or ()), late=4)
            self.assertEqual(car.target, want)
            self.assertFalse(car.increased or car.decreased)

  def test_a_release_on_the_long_press_boundary(self):
    # the handler decides: released with its timer at 49 or 50 it is a tap, at 51 the long-press tick at 50 has fired
    for button, sign in ((ButtonType.accelCruise, 1), (ButtonType.decelCruise, -1)):
      for frames_held, want in ((48, 35 + sign), (49, 35 + sign), (50, 35 + 5 * sign)):
        if frames_held == 50 and sign < 0:
          continue   # a long Set- tick from a whole mph can stay on the same mph on the 8 km/h grid, as on master
        with self.subTest(button=button, frames_held=frames_held):
          car = Car()
          car.run(35, 400)
          car.step(35, button, True)
          car.run(35, frames_held)
          car.step(35 + sign, button, False)
          car.run(35 + sign, 400)
          self.assertEqual(car.target, want)
          self.assertNotIn(SendButtonState.decrease if sign > 0 else SendButtonState.increase, car.sent)

  def test_the_window_does_not_outlive_its_engagement(self):
    # a press from before the display showed, released at 34, then disengaged: re-engaged a minute later, the first
    # Set- is openpilot's to count
    car = Car()
    car.step(35)
    car.step(35, ButtonType.decelCruise, True)
    car.step(34, ButtonType.decelCruise, False, late=2)
    car.run(34, 6000, late=0, enabled=False)
    car.run(34, 2, late=0)
    car.tap(ButtonType.decelCruise, 34, 34)          # the PCM refuses; openpilot counts it, ICBM walks the PCM down
    car.run(34, 400, late=0)
    self.assertEqual(car.target, 33)
    self.assertFalse(car.increased)


class TestSpeedLimitAssist(unittest.TestCase):
  def test_a_limit_written_during_a_held_press_stays(self):
    # active while a press from before the display showed is held: the limit is the target, and the rest of the press
    # goes on from it with openpilot's own arithmetic (its long-press tick: 38 -> 40, 55 -> 60 on the 8 km/h grid)
    for limit, want in ((38, 40), (55, 60)):
      with self.subTest(limit=limit):
        car = Car()
        car.step(20)
        car.step(20, ButtonType.accelCruise, True)
        car.run(20, 20)
        car.limit = limit
        car.run(21, 30)
        car.step(21, ButtonType.accelCruise, False)
        car.run(21, 300)
        self.assertEqual(car.target, want)

  def test_a_limit_equal_to_the_display_ends_the_window(self):
    # metric: a 90 km/h display and a 90 km/h limit; the write hands the target back, and the tap released after it
    # is counted on top of it
    car = Car(metric=True)
    car.step(90)
    car.step(90, ButtonType.accelCruise, True)
    car.run(90, 28)
    car.limit = 90
    car.run(90, 2)
    car.run(95, 8)
    car.step(95, ButtonType.accelCruise, False)
    car.run(95, 320)
    self.assertEqual(car.target, 91)


class TestUnchanged(unittest.TestCase):
  """Behavior that is the same with and without this change."""

  def test_an_engage_with_the_set_speed_showing(self):
    # a press held across the engage whose result the PCM shows only afterwards leaves the target where it was (ICBM
    # brings the PCM back to it), and a Set- right after the engage is openpilot's own step
    car = Car()
    car.run(35, 5, late=0, enabled=False)
    car.step(35, ButtonType.decelCruise, True, late=0, enabled=False)
    car.run(35, 64, late=0, enabled=False)
    car.step(35, ButtonType.decelCruise, False, late=0, enabled=False)
    car.step(35, late=0)
    self.assertEqual(car.run_pcm(30, 600, late=0), 35)
    car.tap(ButtonType.decelCruise, 34, 35)
    self.assertEqual((car.run_pcm(34, 400, late=0), car.target), (34, 34))

  def test_a_set_speed_shown_before_the_engage_in_another_unit(self):
    # an 80 km/h display with the app in mph: the engage takes 80 km/h as it is, and a long Set+ steps from it
    car = Car()
    car.run(80, 5, late=0, enabled=False, unit=CV.KPH_TO_MS)
    car.run(80, 100, late=0, unit=CV.KPH_TO_MS)
    self.assertAlmostEqual(float(car.helper.v_cruise_kph), 80, places=3)
    car.step(80, ButtonType.accelCruise, True, late=0, unit=CV.KPH_TO_MS)
    car.run(80, 50, late=0, unit=CV.KPH_TO_MS)
    car.step(80, ButtonType.accelCruise, False, late=0, unit=CV.KPH_TO_MS)
    self.assertAlmostEqual(float(car.helper.v_cruise_kph), 80, places=3)

  def test_a_set_speed_below_the_minimum_shown_before_the_engage(self):
    car = Car(metric=True)
    car.run(28, 5, late=0, enabled=False)
    car.run(28, 400, late=0)
    self.assertEqual(car.target, 28)
    self.assertFalse(car.increased or car.decreased)

  def test_a_set_speed_above_the_planner_cap_shown_before_the_engage(self):
    car = Car(metric=True)
    car.run(150, 5, late=0, enabled=False)
    car.run(150, 100, late=0)
    car.tap(ButtonType.decelCruise, 149, 150)
    car.run(149, 100, late=0)
    self.assertEqual(float(car.helper.v_cruise_kph), V_CRUISE_MAX)

  def test_without_icbm(self):
    # the PCM owns the set speed: the target is the PCM's, unset while it reads 0
    car = Car(pcm_cruise_speed=True)
    car.run(35, LATE)
    self.assertEqual(car.helper.v_cruise_kph, V_CRUISE_UNSET)
    car.run(35, 100)
    self.assertAlmostEqual(float(car.helper.v_cruise_kph) * CV.KPH_TO_MPH, 35, places=1)

  def test_a_car_without_pcm_cruise(self):
    # openpilot's own set speed: initialize_v_cruise gives it a value from the car's speed, not from the cluster
    car = Car(pcm_cruise=False)
    car.run(70, 100)
    self.assertAlmostEqual(car.helper.v_cruise_kph, round(15.6 * CV.MS_TO_KPH), places=3)


if __name__ == "__main__":
  unittest.main()
