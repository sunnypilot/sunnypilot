import json
import math
import os
import tempfile
import unittest
from unittest.mock import patch

from openpilot.sunnypilot.modeld_v2.turn_plan import (
  DEFAULT_SCALE,
  DEFAULT_TAU_HIGH,
  DEFAULT_TAU_LOW,
  DEFAULT_V_END,
  DEFAULT_V_FULL,
  ENV_DISABLE,
  TurnPlanConfig,
  blend_turn_plan,
  effective_lat_smooth_seconds,
  load_turn_plan_config,
  save_turn_plan_enabled,
  turn_plan_weight,
)


class TestTurnPlan(unittest.TestCase):
  def test_turn_plan_weight_speed_gate(self):
    self.assertAlmostEqual(turn_plan_weight(0.0), 1.0)
    self.assertAlmostEqual(turn_plan_weight(DEFAULT_V_FULL), 1.0)
    self.assertAlmostEqual(turn_plan_weight(0.5 * (DEFAULT_V_FULL + DEFAULT_V_END)), 0.5)
    self.assertAlmostEqual(turn_plan_weight(DEFAULT_V_END), 0.0)
    self.assertAlmostEqual(turn_plan_weight(25.0), 0.0)

  def test_blend_turn_plan(self):
    cfg = TurnPlanConfig()
    # Low speed: full 0.85 * plan
    self.assertAlmostEqual(blend_turn_plan(0.05, 0.10, 4.0, cfg), 0.085)
    # Midpoint (8.5 m/s): 50/50 between 0.85*plan (0.085) and action (0.05) -> 0.0675
    self.assertAlmostEqual(blend_turn_plan(0.05, 0.10, 8.5, cfg), 0.0675)
    # Highway: pure action
    self.assertAlmostEqual(blend_turn_plan(0.05, 0.10, 15.0, cfg), 0.05)
    # Disabled: pure action
    self.assertAlmostEqual(blend_turn_plan(0.05, 0.10, 4.0, TurnPlanConfig(enabled=False)), 0.05)
    # Non-finite plan: falls back to action
    self.assertAlmostEqual(blend_turn_plan(0.05, math.nan, 4.0, cfg), 0.05)
    self.assertAlmostEqual(blend_turn_plan(0.05, math.inf, 4.0, cfg), 0.05)

  def test_effective_lat_smooth_seconds(self):
    cfg = TurnPlanConfig()
    self.assertAlmostEqual(effective_lat_smooth_seconds(0.05, 4.0, cfg), DEFAULT_TAU_LOW)
    self.assertAlmostEqual(effective_lat_smooth_seconds(0.05, 8.5, cfg), 0.5 * (DEFAULT_TAU_LOW + DEFAULT_TAU_HIGH))
    self.assertAlmostEqual(effective_lat_smooth_seconds(0.05, 15.0, cfg), DEFAULT_TAU_HIGH)
    # Never drops below base_tau
    self.assertAlmostEqual(effective_lat_smooth_seconds(0.15, 4.0, cfg), 0.15)
    # Disabled returns base_tau
    self.assertAlmostEqual(effective_lat_smooth_seconds(0.05, 4.0, TurnPlanConfig(enabled=False)), 0.05)

  def test_load_turn_plan_config_guards_and_overrides(self):
    # Non-angle car always disabled
    self.assertFalse(load_turn_plan_config(is_angle_control=False, config_path="/nonexistent/file.json").enabled)

    # Missing file falls back to defaults on angle car
    cfg_default = load_turn_plan_config(is_angle_control=True, config_path="/nonexistent/file.json")
    self.assertTrue(cfg_default.enabled)
    self.assertAlmostEqual(cfg_default.scale, DEFAULT_SCALE)

    # Env kill-switch disables
    with patch.dict(os.environ, {ENV_DISABLE: "0"}):
      self.assertFalse(load_turn_plan_config(is_angle_control=True, config_path="/nonexistent/file.json").enabled)

    # Valid JSON override + clamping
    with tempfile.TemporaryDirectory() as tmpdir:
      path = os.path.join(tmpdir, "turn_plan_smooth.json")
      with open(path, "w") as f:
        json.dump({"enabled": True, "scale": 2.5, "v_full": 5.0, "v_end": 10.0, "tau_low": 0.12, "tau_high": -1.0}, f)
      cfg = load_turn_plan_config(is_angle_control=True, config_path=path)
      self.assertTrue(cfg.enabled)
      self.assertAlmostEqual(cfg.scale, 1.1)  # clamped
      self.assertAlmostEqual(cfg.v_full, 5.0)
      self.assertAlmostEqual(cfg.v_end, 10.0)
      self.assertAlmostEqual(cfg.tau_low, 0.12)
      self.assertAlmostEqual(cfg.tau_high, 0.0)  # clamped

      # Malformed JSON falls back safely to defaults
      with open(path, "w") as f:
        f.write("{broken json")
      cfg_bad = load_turn_plan_config(is_angle_control=True, config_path=path)
      self.assertTrue(cfg_bad.enabled)
      self.assertAlmostEqual(cfg_bad.scale, DEFAULT_SCALE)

      # Explicit enabled=false in JSON
      with open(path, "w") as f:
        json.dump({"enabled": False}, f)
      self.assertFalse(load_turn_plan_config(is_angle_control=True, config_path=path).enabled)

  def test_save_turn_plan_enabled_creates_and_preserves_overrides(self):
    with tempfile.TemporaryDirectory() as tmpdir:
      path = os.path.join(tmpdir, "nested", "turn_plan_smooth.json")
      save_turn_plan_enabled(False, config_path=path)
      self.assertFalse(load_turn_plan_config(is_angle_control=True, config_path=path).enabled)

      # Add custom tuning values and toggle back on: custom values must be preserved
      with open(path, "w") as f:
        json.dump({"enabled": False, "scale": 0.9, "tau_low": 0.12}, f)
      save_turn_plan_enabled(True, config_path=path)
      cfg = load_turn_plan_config(is_angle_control=True, config_path=path)
      self.assertTrue(cfg.enabled)
      self.assertAlmostEqual(cfg.scale, 0.9)
      self.assertAlmostEqual(cfg.tau_low, 0.12)


if __name__ == "__main__":
  unittest.main()
