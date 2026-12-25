"""ICBM on a car whose PCM holds the set speed: a set speed that shows only after the engage (sunnypilot#2114)."""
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


class TestLateSetSpeed(unittest.TestCase):
  def setUp(self):
    CP = structs.CarParams(brand="honda", pcmCruise=True, openpilotLongitudinalControl=False).as_reader()
    CP_SP = custom.CarParamsSP(pcmCruiseSpeed=False, intelligentCruiseButtonManagementAvailable=True).as_reader()
    self.helper = VCruiseHelper(CP, CP_SP)
    self.icbm = IntelligentCruiseButtonManagement(CP, CP_SP)
    self.helper.custom_acc_enabled = False
    self.helper.enable_button_timers = dict.fromkeys(CRUISE_BUTTON_TIMER, 0)
    self.icbm.cruise_button_timers = dict.fromkeys(CRUISE_BUTTON_TIMER, 0)
    self.sent = set()

  def step(self, shown_mph, button=None, pressed=False, frames=1):
    """Engaged frames with the PCM's set speed showing `shown_mph` (0: none yet)."""
    for _ in range(frames):
      speed = shown_mph * CV.MPH_TO_MS
      CS = car.CarState(vEgo=15., buttonEvents=[{"type": button, "pressed": pressed}] if button is not None else [],
                        cruiseState={"available": True, "enabled": True, "speed": speed, "speedCluster": speed})
      self.helper.update_v_cruise(CS, True, False)
      CS.vCruise = float(self.helper.v_cruise_kph)
      plan = custom.LongitudinalPlanSP(vTarget=min(CS.vCruise, V_CRUISE_MAX) * CV.KPH_TO_MS)   # as the planner caps it
      self.icbm.run(CS.as_reader(), car.CarControl(enabled=True).as_reader(), plan.as_reader(), False)
      self.sent.add(self.icbm.cruise_button)
      button = None

  @property
  def target_mph(self):
    return round(self.helper.v_cruise_kph * CV.KPH_TO_MPH)

  def test_a_late_set_speed_becomes_the_target(self):
    self.step(0, frames=4)
    self.assertEqual(self.helper.v_cruise_kph, V_CRUISE_UNSET)
    self.step(40, frames=300)
    self.assertEqual(self.target_mph, 40)
    self.assertNotIn(SendButtonState.increase, self.sent)

  def test_set_minus_after_a_late_set_speed_steps_down_from_it(self):
    self.step(0, frames=4)
    self.step(40, frames=50)
    self.step(40, ButtonType.decelCruise, True, frames=10)
    self.step(39, ButtonType.decelCruise, False, frames=50)
    self.assertEqual(self.target_mph, 39)

  def test_no_set_speed_shown_gets_no_presses(self):
    self.step(0, frames=300)
    self.assertEqual(self.sent, {SendButtonState.none})

  def test_an_engage_with_the_set_speed_showing_is_unchanged(self):
    self.helper.update_v_cruise(car.CarState(cruiseState={"available": True, "speed": 40 * CV.MPH_TO_MS}), False, False)
    self.step(40, frames=300)
    self.assertEqual(self.target_mph, 40)
    self.assertEqual(self.sent, {SendButtonState.none})
