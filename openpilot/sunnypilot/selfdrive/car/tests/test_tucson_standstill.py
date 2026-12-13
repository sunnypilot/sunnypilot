"""Regression checks for entry at indicated standstill on the ccNC Tucson Hybrid."""
from types import SimpleNamespace as NS
import unittest

from opendbc.car import structs
from openpilot.cereal import log
from openpilot.selfdrive.selfdrived.events import Events, ET
from openpilot.selfdrive.selfdrived.state import State, StateMachine
from openpilot.sunnypilot.selfdrive.car.car_specific import CarSpecificEventsSP

Event = log.OnroadEvent.EventName


class TestTucsonStandstill(unittest.TestCase):
  def setUp(self):
    self.cp = NS(brand="hyundai", carFingerprint="HYUNDAI_TUCSON_4TH_GEN", flags=134226952, openpilotLongitudinalControl=True)
    self.sp = structs.CarParamsSP()
    self.sp.flags = 10772
    self.sm = StateMachine()

  def update(self, *, button=True, brake=False, stopped=True, cancel=False):
    events = Events()
    if button:
      events.add(Event.buttonEnable)
    if brake and stopped:
      events.add(Event.preEnableStandstill)
    if cancel:
      events.add(Event.buttonCancel)
    CarSpecificEventsSP(self.cp, self.sp).update(NS(standstill=stopped, brakePressed=brake), events)
    self.sm.update(events)
    return self.sm.state

  def test_decline_without_pedal_and_no_delayed_enable(self):
    self.assertEqual(self.update(), State.disabled)
    assert ET.NO_ENTRY in self.sm.current_alert_types
    self.assertEqual(self.update(button=False, stopped=False), State.disabled)

  def test_existing_control_and_cancel(self):
    self.assertEqual(self.update(stopped=False), State.enabled)
    self.assertEqual(self.update(), State.enabled)
    self.assertEqual(self.update(button=False, cancel=True), State.disabled)

  def test_pre_enabled(self):
    self.assertEqual(self.update(brake=True), State.preEnabled)
    self.assertEqual(self.update(button=False), State.enabled)

  def test_exclusions(self):
    for obj, key, value in [(self.cp, "openpilotLongitudinalControl", False), (self.cp, "flags", 0),
                            (self.sp, "flags", 0), (self.cp, "carFingerprint", "OTHER")]:
      old = getattr(obj, key)
      setattr(obj, key, value)
      self.sm = StateMachine()
      self.assertEqual(self.update(), State.enabled)
      setattr(obj, key, old)
