import importlib
import json
import math
import os
import sys
import tempfile
import types
import unittest
from unittest.mock import patch
import numpy as np

from openpilot.sunnypilot.modeld_v2.turn_plan import (
  DEFAULT_LATCH_DESIRE,
  DEFAULT_LOOKAHEAD_GAIN,
  DEFAULT_LOOKAHEAD_MIN,
  DEFAULT_PRE_SLOW_GAIN,
  DEFAULT_TAU_HIGH,
  DEFAULT_TAU_LOW,
  DEFAULT_UNWIND_FRAC,
  DEFAULT_V_END,
  DEFAULT_V_FULL,
  ENV_DISABLE,
  PRE_SLOW_MIN_ACCEL,
  SpatialTurnTracker,
  TurnPlanConfig,
  effective_lat_smooth_seconds,
  load_turn_plan_config,
  save_turn_plan_enabled,
  turn_plan_weight,
  turn_pre_accel,
)


def _circular_arc_plan(radius: float, direction: float = 1.0, total_arc: float = 24.0, n: int = 33) -> tuple[np.ndarray, np.ndarray]:
  s_vals = np.linspace(0.0, total_arc, n)
  pos = np.zeros((n, 3), dtype=np.float64)
  yaw = np.zeros(n, dtype=np.float64)
  for i, s in enumerate(s_vals):
    th = min(s / radius, 0.5 * math.pi)
    rem = max(0.0, s - 0.5 * math.pi * radius)
    pos[i, 0] = radius * math.sin(th)
    pos[i, 1] = direction * (radius * (1.0 - math.cos(th)) + rem)
    yaw[i] = direction * th
  return pos, yaw


def _make_90deg_road(straight_in: float = 16.0, radius: float = 8.0, straight_out: float = 30.0,
                     direction: float = 1.0, ds: float = 0.1) -> tuple[np.ndarray, np.ndarray, np.ndarray, np.ndarray]:
  pts_x, pts_y, pts_yaw = [], [], []
  for s in np.arange(0.0, straight_in, ds):
    pts_x.append(s)
    pts_y.append(0.0)
    pts_yaw.append(0.0)
  n_arc = int(0.5 * math.pi * radius / ds)
  for i in range(1, n_arc + 1):
    th = (i / n_arc) * 0.5 * math.pi
    pts_x.append(straight_in + radius * math.sin(th))
    pts_y.append(direction * radius * (1.0 - math.cos(th)))
    pts_yaw.append(direction * th)
  end_x, end_y = pts_x[-1], pts_y[-1]
  for s in np.arange(ds, straight_out, ds):
    pts_x.append(end_x)
    pts_y.append(end_y + direction * s)
    pts_yaw.append(direction * 0.5 * math.pi)
  x = np.array(pts_x)
  y = np.array(pts_y)
  yaw = np.array(pts_yaw)
  s = np.concatenate(([0.0], np.cumsum(np.hypot(np.diff(x), np.diff(y)))))
  return s, x, y, yaw


def _sim_90deg_turn(use_tracker: bool, radius: float = 8.0, v_init: float = 7.5, direction: float = 1.0,
                    action_weakness: float = 0.55) -> tuple[float, float, float]:
  t_idxs = np.array([10.0 * (i / 32.0) ** 2 for i in range(33)], dtype=np.float64)
  ws, wx, wy, wyaw = _make_90deg_road(radius=radius, direction=direction)
  cfg = TurnPlanConfig()
  tracker = SpatialTurnTracker(dt=0.05)

  car_x, car_y, car_yaw = 0.0, 0.0, 0.0
  v = v_init
  actual_k = 0.0
  desired_k = 0.0
  prev_cmd = 0.0
  delay_buf = [0.0] * 25
  max_cte = 0.0
  inside_cut = 0.0

  for _ in range(300):
    d2 = (wx - car_x) ** 2 + (wy - car_y) ** 2
    idx = int(np.argmin(d2))
    s0 = ws[idx]
    c, sn = math.cos(car_yaw), math.sin(car_yaw)
    v_plan = max(v, 3.5)
    pos = np.zeros((33, 3), dtype=np.float64)
    pyaw = np.zeros(33, dtype=np.float64)
    for i, t in enumerate(t_idxs):
      sq = min(s0 + v_plan * t, ws[-1])
      dx = float(np.interp(sq, ws, wx)) - car_x
      dy = float(np.interp(sq, ws, wy)) - car_y
      lx = c * dx + sn * dy
      ly = -sn * dx + c * dy
      lyaw = float(np.interp(sq, ws, wyaw)) - car_yaw
      s_rel = v_plan * t
      blend = min(1.0, (s_rel / 2.5) ** 2) if s_rel < 2.5 else 1.0
      pos[i, 0] = (1.0 - blend) * s_rel + blend * lx
      pos[i, 1] = blend * ly
      pyaw[i] = blend * lyaw

    pyaw_r0 = (pyaw[1] - pyaw[0]) / max(t_idxs[1] - t_idxs[0], 1e-3)
    smooth_tau = effective_lat_smooth_seconds(0.05, v, cfg)
    lat_t = 0.25 + smooth_tau + 0.075
    psi_t = float(np.interp(lat_t, t_idxs, pyaw))
    plan_time_k = 2.0 * (psi_t / (max(v, 1.0) * lat_t)) - pyaw_r0 / max(v, 1.0)
    action_k = (action_weakness * plan_time_k * (v ** 2)) / (max(2.5, v) ** 2)
    cmd_accel = 0.0 if v >= 4.0 else 0.5

    if use_tracker:
      cmd_k, pre_accel = tracker.update(pos, pyaw, action_k, actual_k, v, lat_t, cfg, active=True, turn_sign=direction)
      if pre_accel is not None:
        cmd_accel = min(cmd_accel, pre_accel)
    else:
      cmd_k = action_k

    alpha = 1.0 - math.exp(-0.05 / smooth_tau) if smooth_tau > 0.0 else 1.0
    prev_cmd = alpha * cmd_k + (1.0 - alpha) * prev_cmd

    ramp_start = desired_k
    for tick in range(5):
      target = ramp_start + (prev_cmd - ramp_start) * (tick + 1) / 5.0
      v_clip = max(v, 1.0)
      max_dk = 5.0 / (v_clip ** 2) * 0.01
      k = float(np.clip(target, desired_k - max_dk, desired_k + max_dk))
      k = float(np.clip(k, -3.0 / (v_clip ** 2), 3.0 / (v_clip ** 2)))
      desired_k = float(np.clip(k, -0.20, 0.20))
      delay_buf.append(desired_k)
      actual_k = delay_buf.pop(0)
      v = max(1.5, v + cmd_accel * 0.01)
      car_x += v * math.cos(car_yaw) * 0.01
      car_y += v * math.sin(car_yaw) * 0.01
      car_yaw += v * actual_k * 0.01

    d2 = (wx - car_x) ** 2 + (wy - car_y) ** 2
    idx = int(np.argmin(d2))
    ny = -math.sin(wyaw[idx]) * (car_x - wx[idx]) + math.cos(wyaw[idx]) * (car_y - wy[idx])
    max_cte = max(max_cte, abs(ny))
    inside_cut = max(inside_cut, ny * direction)
    if ws[idx] > ws[-1] - 5.0:
      break

  return max_cte, inside_cut, math.degrees(car_yaw * direction)


class TestTurnPlan(unittest.TestCase):
  def test_turn_plan_weight_speed_gate(self):
    self.assertAlmostEqual(turn_plan_weight(0.0), 1.0)
    self.assertAlmostEqual(turn_plan_weight(DEFAULT_V_FULL), 1.0)
    self.assertAlmostEqual(turn_plan_weight(0.5 * (DEFAULT_V_FULL + DEFAULT_V_END)), 0.5)
    self.assertAlmostEqual(turn_plan_weight(DEFAULT_V_END), 0.0)
    self.assertAlmostEqual(turn_plan_weight(25.0), 0.0)

  def test_effective_lat_smooth_seconds(self):
    cfg = TurnPlanConfig()
    self.assertAlmostEqual(effective_lat_smooth_seconds(0.05, 4.0, cfg), DEFAULT_TAU_LOW)
    self.assertAlmostEqual(effective_lat_smooth_seconds(0.05, 8.5, cfg), 0.5 * (DEFAULT_TAU_LOW + DEFAULT_TAU_HIGH))
    self.assertAlmostEqual(effective_lat_smooth_seconds(0.05, 15.0, cfg), DEFAULT_TAU_HIGH)
    self.assertAlmostEqual(effective_lat_smooth_seconds(0.15, 4.0, cfg), 0.15)
    self.assertAlmostEqual(effective_lat_smooth_seconds(0.05, 4.0, TurnPlanConfig(enabled=False)), 0.05)

  def test_load_turn_plan_config_guards_and_overrides(self):
    self.assertFalse(load_turn_plan_config(is_angle_control=False, config_path="/nonexistent/file.json").enabled)

    cfg_default = load_turn_plan_config(is_angle_control=True, config_path="/nonexistent/file.json")
    self.assertTrue(cfg_default.enabled)
    self.assertAlmostEqual(cfg_default.lookahead_min, DEFAULT_LOOKAHEAD_MIN)
    self.assertAlmostEqual(cfg_default.lookahead_gain, DEFAULT_LOOKAHEAD_GAIN)
    self.assertAlmostEqual(cfg_default.unwind_frac, DEFAULT_UNWIND_FRAC)
    self.assertAlmostEqual(cfg_default.pre_slow_gain, DEFAULT_PRE_SLOW_GAIN)
    self.assertEqual(cfg_default.latch_desire, DEFAULT_LATCH_DESIRE)

    with patch.dict(os.environ, {ENV_DISABLE: "0"}):
      self.assertFalse(load_turn_plan_config(is_angle_control=True, config_path="/nonexistent/file.json").enabled)

    with tempfile.TemporaryDirectory() as tmpdir:
      path = os.path.join(tmpdir, "turn_plan_smooth.json")
      with open(path, "w") as f:
        json.dump({
          "enabled": True,
          "scale": 0.85,
          "v_full": 5.0,
          "v_end": 10.0,
          "tau_low": 0.12,
          "tau_high": -1.0,
          "lookahead_min": 0.5,
          "lookahead_gain": 9.0,
          "unwind_frac": 0.1,
          "pre_slow_gain": 5.0,
          "latch_desire": True,
        }, f)
      cfg = load_turn_plan_config(is_angle_control=True, config_path=path)
      self.assertTrue(cfg.enabled)
      self.assertAlmostEqual(cfg.v_full, 5.0)
      self.assertAlmostEqual(cfg.v_end, 10.0)
      self.assertAlmostEqual(cfg.tau_low, 0.12)
      self.assertAlmostEqual(cfg.tau_high, 0.0)
      self.assertAlmostEqual(cfg.lookahead_min, 2.0)
      self.assertAlmostEqual(cfg.lookahead_gain, 1.5)
      self.assertAlmostEqual(cfg.unwind_frac, 0.4)
      self.assertAlmostEqual(cfg.pre_slow_gain, 1.5)
      self.assertTrue(cfg.latch_desire)

      with open(path, "w") as f:
        f.write("{broken json")
      cfg_bad = load_turn_plan_config(is_angle_control=True, config_path=path)
      self.assertTrue(cfg_bad.enabled)
      self.assertAlmostEqual(cfg_bad.lookahead_min, DEFAULT_LOOKAHEAD_MIN)

      with open(path, "w") as f:
        json.dump({"enabled": False}, f)
      self.assertFalse(load_turn_plan_config(is_angle_control=True, config_path=path).enabled)

  def test_save_turn_plan_enabled_creates_and_preserves_overrides(self):
    with tempfile.TemporaryDirectory() as tmpdir:
      path = os.path.join(tmpdir, "nested", "turn_plan_smooth.json")
      save_turn_plan_enabled(False, config_path=path)
      self.assertFalse(load_turn_plan_config(is_angle_control=True, config_path=path).enabled)

      with open(path, "w") as f:
        json.dump({"enabled": False, "lookahead_min": 3.5, "tau_low": 0.12, "latch_desire": True}, f)
      save_turn_plan_enabled(True, config_path=path)
      cfg = load_turn_plan_config(is_angle_control=True, config_path=path)
      self.assertTrue(cfg.enabled)
      self.assertAlmostEqual(cfg.lookahead_min, 3.5)
      self.assertAlmostEqual(cfg.tau_low, 0.12)
      self.assertTrue(cfg.latch_desire)

  def test_spatial_tracker_circular_arc_right_and_left(self):
    cfg = TurnPlanConfig()
    for direction in (1.0, -1.0):
      tracker = SpatialTurnTracker()
      pos, yaw = _circular_arc_plan(radius=8.0, direction=direction)
      weak_action = direction * 0.04
      curv, _ = tracker.update(pos, yaw, weak_action, 0.0, v_ego=4.0, lat_action_t=0.35, cfg=cfg, turn_sign=direction)
      self.assertGreater(tracker.weight, 0.99)
      self.assertAlmostEqual(curv, direction * 0.125, places=2)

    tracker = SpatialTurnTracker()
    pos, yaw = _circular_arc_plan(radius=8.0, direction=1.0)
    pos[:3] = 0.0
    yaw[:3] = 0.0
    curv, _ = tracker.update(pos, yaw, 0.03, 0.0, v_ego=3.0, lat_action_t=0.35, cfg=cfg, turn_sign=1.0)
    self.assertTrue(math.isfinite(curv))
    self.assertGreater(curv, 0.09)

  def test_spatial_tracker_degraded_and_disabled_passthrough(self):
    cfg = TurnPlanConfig()
    pos, yaw = _circular_arc_plan(radius=8.0, direction=1.0)
    tracker = SpatialTurnTracker()

    curv, accel = tracker.update(pos, yaw, 0.05, 0.0, v_ego=4.0, lat_action_t=0.35, cfg=TurnPlanConfig(enabled=False))
    self.assertAlmostEqual(curv, 0.05)
    self.assertIsNone(accel)
    self.assertFalse(tracker.active)

    curv, accel = tracker.update(pos, yaw, 0.02, 0.02, v_ego=15.0, lat_action_t=0.35, cfg=cfg, turn_sign=1.0)
    self.assertAlmostEqual(curv, 0.02)
    self.assertIsNone(accel)
    self.assertAlmostEqual(tracker.weight, 0.0)

    straight_x = np.linspace(0.0, 25.0, 33)
    straight_pos = np.column_stack([straight_x, np.zeros(33), np.zeros(33)])
    straight_yaw = np.zeros(33)
    curv, accel = tracker.update(straight_pos, straight_yaw, 0.004, 0.0, v_ego=5.0, lat_action_t=0.35, cfg=cfg)
    self.assertAlmostEqual(curv, 0.004)
    self.assertIsNone(accel)
    self.assertAlmostEqual(tracker.weight, 0.0)

    short_pos = np.column_stack([np.linspace(0.0, 1.0, 33), np.zeros(33), np.zeros(33)])
    curv, accel = tracker.update(short_pos, straight_yaw, 0.03, 0.0, v_ego=2.0, lat_action_t=0.35, cfg=cfg)
    self.assertAlmostEqual(curv, 0.03)
    self.assertIsNone(accel)

    tracker.update(pos, yaw, 0.03, 0.10, v_ego=4.0, lat_action_t=0.35, cfg=cfg, active=True, turn_sign=1.0)
    self.assertGreater(tracker.psi_done, 0.0)
    curv, accel = tracker.update(pos, yaw, 0.03, 0.10, v_ego=4.0, lat_action_t=0.35, cfg=cfg, active=False)
    self.assertAlmostEqual(curv, 0.03)
    self.assertAlmostEqual(tracker.psi_done, 0.0)
    self.assertFalse(tracker.in_exit_half(cfg.unwind_frac))

  def test_spatial_tracker_exit_half_handover(self):
    cfg = TurnPlanConfig(unwind_frac=0.65)
    tracker = SpatialTurnTracker(dt=0.05)
    radius = 8.0
    v_ego = 4.0
    total_rad = 0.5 * math.pi
    turned = 0.0
    saw_exit_half = False
    while turned < total_rad:
      rem = max(0.0, total_rad - turned)
      s_vals = np.linspace(0.0, 20.0, 33)
      pos = np.zeros((33, 3), dtype=np.float64)
      yaw = np.zeros(33, dtype=np.float64)
      for i, s in enumerate(s_vals):
        th = min(s / radius, rem)
        straight = max(0.0, s - rem * radius)
        pos[i, 0] = radius * math.sin(th) + straight * math.cos(rem)
        pos[i, 1] = radius * (1.0 - math.cos(th)) + straight * math.sin(rem)
        yaw[i] = th
      curv, _ = tracker.update(pos, yaw, action_curv=0.02, actual_curv=1.0 / radius, v_ego=v_ego,
                               lat_action_t=0.35, cfg=cfg, turn_sign=1.0)
      if tracker.in_exit_half(cfg.unwind_frac):
        saw_exit_half = True
      turned += (v_ego / radius) * 0.05

    self.assertTrue(saw_exit_half)
    self.assertAlmostEqual(tracker.weight, 0.0)
    self.assertAlmostEqual(curv, 0.02)

  def test_turn_pre_accel_bounds_and_gating(self):
    cfg = TurnPlanConfig()
    accel = turn_pre_accel(peak_curv=0.125, s_peak=14.0, rem_yaw=math.radians(85.0), v_ego=8.0, cfg=cfg)
    self.assertIsNotNone(accel)
    assert accel is not None
    self.assertLess(accel, -0.5)
    self.assertGreaterEqual(accel, PRE_SLOW_MIN_ACCEL)

    self.assertIsNone(turn_pre_accel(peak_curv=0.125, s_peak=14.0, rem_yaw=math.radians(85.0), v_ego=3.0, cfg=cfg))
    self.assertIsNone(turn_pre_accel(peak_curv=0.03, s_peak=14.0, rem_yaw=math.radians(15.0), v_ego=8.0, cfg=cfg))
    self.assertIsNone(turn_pre_accel(0.125, 14.0, math.radians(85.0), 8.0, TurnPlanConfig(pre_slow_gain=0.0)))

  def test_closed_loop_90deg_turns_beat_weak_action(self):
    for radius, v_init, direction in ((7.5, 3.5, 1.0), (8.0, 8.0, 1.0), (11.0, 6.5, -1.0)):
      base_cte, _, _ = _sim_90deg_turn(use_tracker=False, radius=radius, v_init=v_init, direction=direction)
      cte, in_cut, end_deg = _sim_90deg_turn(use_tracker=True, radius=radius, v_init=v_init, direction=direction)
      self.assertLess(cte, 0.6)
      self.assertLess(cte, base_cte * 0.25)
      self.assertLess(in_cut, 0.3)
      self.assertAlmostEqual(end_deg, 90.0, delta=2.0)

  def test_lane_turn_latch_hold_and_release(self):
    # Import LaneTurnController directly; stub C-extension dependencies only in unbuilt worktrees.
    try:
      from openpilot.sunnypilot.selfdrive.controls.lib.lane_turn_desire import LATCH_HOLD_SECONDS, LaneTurnController, TurnDirection
    except Exception:
      class _FakeTurnDir:
        none = 0
        turnLeft = 1
        turnRight = 2

      class _FakeParams:
        def get(self, key, return_default=False):
          return 20.0

        def get_bool(self, key):
          return True

      fake_cereal = types.ModuleType("openpilot.cereal")
      fake_custom = types.ModuleType("openpilot.cereal.custom")
      fake_custom.ModelDataV2SP = types.SimpleNamespace(TurnDirection=_FakeTurnDir)
      fake_cereal.custom = fake_custom
      fake_params = types.ModuleType("openpilot.common.params")
      fake_params.Params = _FakeParams
      fake_rt = types.ModuleType("openpilot.common.realtime")
      fake_rt.DT_MDL = 0.05
      with patch.dict(sys.modules, {
        "openpilot.cereal": fake_cereal,
        "openpilot.cereal.custom": fake_custom,
        "openpilot.common.params": fake_params,
        "openpilot.common.realtime": fake_rt,
      }):
        mod = importlib.import_module("openpilot.sunnypilot.selfdrive.controls.lib.lane_turn_desire")
        LaneTurnController = mod.LaneTurnController
        TurnDirection = mod.TurnDirection
        LATCH_HOLD_SECONDS = mod.LATCH_HOLD_SECONDS

    ctrl = LaneTurnController(None)
    ctrl.enabled = True

    ctrl.update_lane_turn(False, False, True, False, 5.0)
    self.assertEqual(ctrl.get_turn_direction(), TurnDirection.turnLeft)
    ctrl.update_lane_turn(False, False, False, False, 5.0)
    self.assertEqual(ctrl.get_turn_direction(), TurnDirection.none)

    ctrl.set_latch_enabled(True)
    ctrl.set_latch_context(lateral_active=True, exit_half=False)
    ctrl.update_lane_turn(False, False, True, False, 5.0)
    ctrl.update_lane_turn(False, False, False, False, 5.0)
    self.assertEqual(ctrl.get_turn_direction(), TurnDirection.turnLeft)

    ctrl.set_latch_context(lateral_active=True, exit_half=True)
    ctrl.update_lane_turn(False, False, False, False, 5.0)
    self.assertEqual(ctrl.get_turn_direction(), TurnDirection.none)

    ctrl.set_latch_context(lateral_active=True, exit_half=False)
    ctrl.update_lane_turn(False, False, False, True, 5.0)
    ctrl.update_lane_turn(False, True, False, False, 5.0)
    self.assertEqual(ctrl.get_turn_direction(), TurnDirection.none)

    ctrl.update_lane_turn(False, False, True, False, 5.0)
    steps = int(round(LATCH_HOLD_SECONDS / 0.05))
    for _ in range(steps):
      ctrl.update_lane_turn(False, False, False, False, 5.0)
    self.assertEqual(ctrl.get_turn_direction(), TurnDirection.turnLeft)
    ctrl.update_lane_turn(False, False, False, False, 5.0)
    self.assertEqual(ctrl.get_turn_direction(), TurnDirection.none)


if __name__ == "__main__":
  unittest.main()
