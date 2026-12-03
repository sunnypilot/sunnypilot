from openpilot.cereal import custom
from opendbc.car.structs import car
from openpilot.common.constants import CV
from openpilot.common.parameterized import parameterized, parameterized_class
from openpilot.common.params import Params
from openpilot.selfdrive.car.cruise import V_CRUISE_INITIAL
from openpilot.selfdrive.car.tests.test_cruise_speed import TestVCruiseHelper

ButtonEvent = car.CarState.ButtonEvent
ButtonType = car.CarState.ButtonEvent.Type
SpeedLimitAssistState = custom.LongitudinalPlanSP.SpeedLimit.AssistState


# TODO: test pcmCruise and pcmCruiseSpeed
@parameterized_class(('pcm_cruise', 'pcm_cruise_speed'), [(False, True)])
class TestCustomAccIncrements(TestVCruiseHelper):
  def setup_method(self):
    super().openpilot_setup_method()
    self.params = Params()
    self.reset_custom_params()

  def reset_custom_params(self) -> None:
    """Reset to default custom ACC parameters"""
    self.params.put_bool("CustomAccIncrementsEnabled", False, block=True)
    self.params.put("CustomAccShortPressIncrement", 1, block=True)
    self.params.put("CustomAccLongPressIncrement", 5, block=True)
    self.v_cruise_helper.read_custom_set_speed_params()

  def test_slc_target_reapplies_after_reengagement_without_pcm_speed(self):
    helper = self.v_cruise_helper
    helper.CP.pcmCruise = True
    helper.CP_SP.pcmCruiseSpeed = False
    helper.v_cruise_kph = 60.
    helper.sla_state = SpeedLimitAssistState.active
    helper.prev_sla_state = SpeedLimitAssistState.active
    helper.has_speed_limit = True
    helper.speed_limit_final_last_kph = 80.
    cs = car.CarState(cruiseState={"available": True})

    helper.update_v_cruise(cs, enabled=False, is_metric=True)
    helper.update_v_cruise(cs, enabled=True, is_metric=True)  # gated enable edge
    helper.update_v_cruise(cs, enabled=True, is_metric=True)

    assert helper.v_cruise_kph == 80.

  def test_matching_limit_button_confirms_without_moving_cruise_speed(self):
    helper = self.v_cruise_helper
    helper.v_cruise_cluster_kph = 80.
    helper.enable_button_timers[ButtonType.decelCruise] = 1
    plan = custom.LongitudinalPlanSP.new_message()
    plan.speedLimit.resolver.speedLimitValid = True
    plan.speedLimit.resolver.speedLimitFinalLast = 80 * CV.KPH_TO_MS
    plan.speedLimit.assist.state = SpeedLimitAssistState.preActive
    helper.update_speed_limit_assist(True, plan)

    assert not helper.update_speed_limit_assist_pre_active_confirmed(ButtonType.decelCruise)

    helper.enable_button_timers[ButtonType.decelCruise] = 0
    helper.v_cruise_cluster_kph = 80.
    helper.speed_limit_final_last_kph = 80.
    helper.sla_prompt_preheld_buttons.clear()
    assert helper.update_speed_limit_assist_pre_active_confirmed(ButtonType.accelCruise)

  def test_disengaged_buttons_select_resume_slc_target_or_current_speed(self):
    helper = self.v_cruise_helper
    helper.v_cruise_min = 8.
    helper.v_cruise_kph = helper.v_cruise_kph_last = 110.
    helper.has_speed_limit = True
    helper.speed_limit_final_last_kph = 80.
    helper.params.put("SpeedLimitMode", 4, block=True)

    def initialize_with(button_type):
      cs = car.CarState(vEgo=63.4 * CV.KPH_TO_MS)
      cs.buttonEvents = [ButtonEvent(type=button_type, pressed=False)]
      helper.initialize_v_cruise(cs, V_CRUISE_INITIAL)
      return helper.v_cruise_kph

    assert initialize_with(ButtonType.resumeCruise) == 110.
    assert initialize_with(ButtonType.accelCruise) == 80.
    assert abs(initialize_with(ButtonType.decelCruise) - 63.4) < 1e-4
    assert abs(initialize_with(ButtonType.setCruise) - 63.4) < 1e-4

  def press_button_short(self, button_type: car.CarState.ButtonEvent.Type) -> None:
    """Simulate a short button press (press + release)"""
    CS = car.CarState(cruiseState={"available": True})
    CS.buttonEvents = [ButtonEvent(type=button_type, pressed=True)]
    self.v_cruise_helper.update_v_cruise(CS, enabled=True, is_metric=True)

    CS.buttonEvents = [ButtonEvent(type=button_type, pressed=False)]
    self.v_cruise_helper.update_v_cruise(CS, enabled=True, is_metric=True)

  def press_button_long(self, button_type: car.CarState.ButtonEvent.Type) -> None:
    """Simulate a long button press (50+ frames)"""
    CS = car.CarState(cruiseState={"available": True})
    CS.buttonEvents = [ButtonEvent(type=button_type, pressed=True)]
    self.v_cruise_helper.update_v_cruise(CS, enabled=True, is_metric=True)

    # Hold for 50 frames to trigger long press
    CS.buttonEvents = []
    for _ in range(50):
      self.v_cruise_helper.update_v_cruise(CS, enabled=True, is_metric=True)

    CS.buttonEvents = [ButtonEvent(type=button_type, pressed=False)]
    self.v_cruise_helper.update_v_cruise(CS, enabled=True, is_metric=True)

  def set_custom_increments(self, enabled: bool, short_inc: int, long_inc: int) -> None:
    """Set custom ACC increment parameters"""
    self.params.put_bool("CustomAccIncrementsEnabled", enabled, block=True)
    self.params.put("CustomAccShortPressIncrement", short_inc, block=True)
    self.params.put("CustomAccLongPressIncrement", long_inc, block=True)
    self.v_cruise_helper.read_custom_set_speed_params()

  def test_default_behavior_when_disabled(self):
    """Test that default increments are used when custom ACC is disabled"""
    self.set_custom_increments(enabled=False, short_inc=5, long_inc=10)
    self.enable(V_CRUISE_INITIAL * CV.KPH_TO_MS)

    initial_speed = self.v_cruise_helper.v_cruise_kph

    # Short press should increment by 1 (default)
    self.press_button_short(ButtonType.accelCruise)
    assert self.v_cruise_helper.v_cruise_kph == initial_speed + 1

  @parameterized.expand((1, 2, 3, 4, 5, 6, 7, 8, 9, 10))
  def test_custom_short_press_increments(self, increment):
    """Test custom short press increments (1-10)"""
    self.set_custom_increments(enabled=True, short_inc=increment, long_inc=5)
    self.enable(50 * CV.KPH_TO_MS)

    initial_speed = self.v_cruise_helper.v_cruise_kph
    self.press_button_short(ButtonType.accelCruise)

    if increment in (5, 10):
      # Should round to nearest increment
      expected_speed = ((initial_speed // increment) + 1) * increment
    else:
      expected_speed = initial_speed + increment

    assert self.v_cruise_helper.v_cruise_kph == expected_speed

  @parameterized.expand((1, 5, 10))
  def test_custom_long_press_increments(self, increment):
    """Test custom long press increments (1, 5, 10)"""
    self.set_custom_increments(enabled=True, short_inc=1, long_inc=increment)
    self.enable(50 * CV.KPH_TO_MS)

    initial_speed = self.v_cruise_helper.v_cruise_kph
    self.press_button_long(ButtonType.accelCruise)

    if increment in (5, 10):
      # Should round to nearest increment
      expected_speed = ((initial_speed // increment) + 1) * increment
    else:
      expected_speed = initial_speed + increment

    assert self.v_cruise_helper.v_cruise_kph == expected_speed

  @parameterized.expand([ButtonType.accelCruise, ButtonType.decelCruise])
  def test_accel_decel_symmetry(self, button_type):
    """Test that acceleration and deceleration work symmetrically"""
    self.set_custom_increments(enabled=True, short_inc=3, long_inc=5)
    self.enable(50 * CV.KPH_TO_MS)

    initial_speed = self.v_cruise_helper.v_cruise_kph
    self.press_button_short(button_type)

    expected_change = 3 if button_type == ButtonType.accelCruise else -3
    assert self.v_cruise_helper.v_cruise_kph == initial_speed + expected_change

  def test_rounding_behavior(self):
    """Test rounding behavior for 5 and 10 increments"""
    test_cases = [
      (47, 5, 50),   # 47 -> 50 (round up to next 5)
      (45, 5, 50),   # 45 -> 50 (already at 5, increment by 5)
      (43, 10, 50),  # 43 -> 50 (round up to next 10)
      (40, 10, 50),  # 40 -> 50 (already at 10, increment by 10)
    ]

    for initial, increment, expected in test_cases:
      self.set_custom_increments(enabled=True, short_inc=increment, long_inc=increment)
      self.reset_cruise_speed_state()
      self.enable(initial * CV.KPH_TO_MS)

      self.press_button_short(ButtonType.accelCruise)
      assert self.v_cruise_helper.v_cruise_kph == expected

  def test_invalid_values_fallback(self):
    """Test that invalid values fallback to safe defaults"""
    # Test invalid short increment
    self.set_custom_increments(enabled=True, short_inc=-1, long_inc=5)
    self.enable(50 * CV.KPH_TO_MS)

    initial_speed = self.v_cruise_helper.v_cruise_kph
    self.press_button_short(ButtonType.accelCruise)
    assert self.v_cruise_helper.v_cruise_kph == initial_speed + 1  # Should fallback to 1

    # Test invalid long increment
    self.reset_cruise_speed_state()
    self.set_custom_increments(enabled=True, short_inc=1, long_inc=99)
    self.enable(50 * CV.KPH_TO_MS)

    initial_speed = self.v_cruise_helper.v_cruise_kph
    self.press_button_long(ButtonType.accelCruise)
    assert self.v_cruise_helper.v_cruise_kph == initial_speed + 10  # Should fallback to 10

  def test_slc_set_speed_update_uses_displayed_final_target(self):
    helper = self.v_cruise_helper
    helper.has_speed_limit = True
    helper.is_metric = True
    helper.prev_speed_limit_final_last_kph = 80.1
    helper.speed_limit_final_last_kph = 80.2
    assert not helper.update_speed_limit_final_last_changed

    # The final target includes any configured offset.
    helper.speed_limit_final_last_kph = 81.2
    assert helper.update_speed_limit_final_last_changed
