"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.cereal import log
from opendbc.car import structs
from opendbc.car.chrysler.values import CAR, ChryslerFlags
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.selfdrived.events import Events
from openpilot.sunnypilot.selfdrive.car.car_specific import (
  CHRYSLER_HIGHER_MIN_STEER_DROP_OFFSET,
  CarSpecificEventsSP,
  ChryslerMinSteerSpeedHysteresis,
)

EventName = log.OnroadEvent.EventName


def _make_cp(brand: str = 'chrysler', fingerprint: str = CAR.CHRYSLER_PACIFICA_2019_HYBRID,
             flags: int = int(ChryslerFlags.HIGHER_MIN_STEERING_SPEED), min_steer_speed: float = 17.5) -> structs.CarParams:
  CP = structs.CarParams()
  CP.brand = brand
  CP.carFingerprint = fingerprint
  CP.flags = flags
  CP.minSteerSpeed = min_steer_speed
  return CP


def _make_cs(v_ego: float, standstill: bool = False, steer_fault_temp: bool = False,
             steer_fault_perm: bool = False) -> structs.CarState:
  CS = structs.CarState()
  CS.vEgo = v_ego
  CS.standstill = standstill
  CS.steerFaultTemporary = steer_fault_temp
  CS.steerFaultPermanent = steer_fault_perm
  return CS


class TestChryslerMinSteerSpeedHysteresis(OpenpilotTestCase):

  def test_rising_and_falling_hysteresis(self):
    CP = _make_cp()
    hyst = ChryslerMinSteerSpeedHysteresis(CP)
    drop_speed = CP.minSteerSpeed - CHRYSLER_HIGHER_MIN_STEER_DROP_OFFSET

    assert hyst.enabled
    # Starts below steer speed until crossing > 17.5 m/s (~39.1 mph)
    assert hyst.update(_make_cs(0.0, standstill=True))
    assert hyst.update(_make_cs(15.0))
    assert hyst.update(_make_cs(17.5))
    assert not hyst.update(_make_cs(17.6))

    # Once latched, stays available down to drop_speed (~14.7 m/s / 32.9 mph)
    assert not hyst.update(_make_cs(17.0))
    assert not hyst.update(_make_cs(15.5))
    assert not hyst.update(_make_cs(drop_speed + 0.05))

    # Drops below drop_speed and requires > 17.5 m/s again to re-latch
    assert hyst.update(_make_cs(drop_speed - 0.1))
    assert hyst.update(_make_cs(16.0))
    assert hyst.update(_make_cs(17.5))
    assert not hyst.update(_make_cs(17.6))

  def test_fault_and_standstill_reset_hysteresis(self):
    CP = _make_cp()
    hyst = ChryslerMinSteerSpeedHysteresis(CP)

    assert not hyst.update(_make_cs(18.0))
    assert hyst.update(_make_cs(16.0, steer_fault_temp=True))
    assert hyst.update(_make_cs(16.0))
    assert not hyst.update(_make_cs(18.0))

    assert hyst.update(_make_cs(16.0, steer_fault_perm=True))
    assert hyst.update(_make_cs(16.0))
    assert not hyst.update(_make_cs(18.0))

    assert hyst.update(_make_cs(0.0, standstill=True))
    assert hyst.update(_make_cs(16.0))

  def test_disabled_for_wp_mod_and_other_platforms(self):
    # WP mod (NO_MIN_STEERING_SPEED sets minSteerSpeed = 0.0)
    wp_hyst = ChryslerMinSteerSpeedHysteresis(_make_cp(min_steer_speed=0.0))
    assert not wp_hyst.enabled
    assert wp_hyst.update(_make_cs(0.2))
    assert not wp_hyst.update(_make_cs(0.5))

    # Pre-2019 Pacifica (no HIGHER_MIN_STEERING_SPEED flag)
    old_hyst = ChryslerMinSteerSpeedHysteresis(_make_cp(fingerprint=CAR.CHRYSLER_PACIFICA_2018_HYBRID, flags=0, min_steer_speed=3.8))
    assert not old_hyst.enabled
    assert old_hyst.update(_make_cs(3.8))
    assert not old_hyst.update(_make_cs(3.9))

    # Non-Chrysler vehicle
    other_hyst = ChryslerMinSteerSpeedHysteresis(_make_cp(brand='toyota', fingerprint='TOYOTA_RAV4_TSS2', flags=1, min_steer_speed=0.0))
    assert not other_hyst.enabled
    assert not other_hyst.update(_make_cs(1.0))

  def test_car_specific_events_sp_matches_hysteresis(self):
    CP = _make_cp()
    CP_SP = structs.CarParamsSP()
    car_events_sp = CarSpecificEventsSP(CP, CP_SP)
    drop_speed = CP.minSteerSpeed - CHRYSLER_HIGHER_MIN_STEER_DROP_OFFSET

    # Rising below 17.5 m/s: alert stays active
    events = Events()
    events.add(EventName.belowSteerSpeed)
    car_events_sp.update(_make_cs(16.0), events)
    assert events.has(EventName.belowSteerSpeed)

    # Crossing > 17.5 m/s clears alert
    events = Events()
    events.add(EventName.belowSteerSpeed)
    car_events_sp.update(_make_cs(18.0), events)
    assert not events.has(EventName.belowSteerSpeed)

    # Decelerating to 16.0 m/s (~35.8 mph): CarSpecificEvents adds belowSteerSpeed, SP removes it
    events = Events()
    events.add(EventName.belowSteerSpeed)
    car_events_sp.update(_make_cs(16.0), events)
    assert not events.has(EventName.belowSteerSpeed)

    # Dropping below drop_speed restores alert
    events = Events()
    events.add(EventName.belowSteerSpeed)
    car_events_sp.update(_make_cs(drop_speed - 0.1), events)
    assert events.has(EventName.belowSteerSpeed)
