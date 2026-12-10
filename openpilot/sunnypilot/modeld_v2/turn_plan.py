"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

from dataclasses import dataclass
import json
import math
import os
import numpy as np

DEFAULT_V_FULL = 6.0  # m/s
DEFAULT_V_END = 11.0  # m/s
DEFAULT_TAU_LOW = 0.08  # s
DEFAULT_TAU_HIGH = 0.05  # s
DEFAULT_LOOKAHEAD_MIN = 3.0  # m
DEFAULT_LOOKAHEAD_GAIN = 0.5  # s
DEFAULT_UNWIND_FRAC = 0.65
DEFAULT_PRE_SLOW_GAIN = 1.0
DEFAULT_LATCH_DESIRE = False

MAX_LOOKAHEAD = 9.0  # m
MAX_TRACK_CURV = 0.20  # 1/m, matches clip_curvature ceiling
MIN_PLAN_ARC = 2.0  # m
HORIZON_ARC = 22.0  # m
PEAK_ARC_MAX = 20.0  # m
GEOM_SPAN = 2.0  # m
PP_SHARE = 0.75

PRE_SLOW_MIN_CURV = 0.055  # 1/m
PRE_SLOW_MIN_YAW = math.radians(30.0)
PRE_SLOW_LAT_ACCEL = 1.8  # m/s^2, leaves headroom under 3.0 m/s^2 clip_curvature cap
PRE_SLOW_MIN_ACCEL = -2.2  # m/s^2

CONFIG_PATH = "/data/media/0/turn_plan_smooth.json"
ENV_DISABLE = "TURN_PLAN_SMOOTH"


@dataclass(frozen=True)
class TurnPlanConfig:
  enabled: bool = True
  v_full: float = DEFAULT_V_FULL
  v_end: float = DEFAULT_V_END
  tau_low: float = DEFAULT_TAU_LOW
  tau_high: float = DEFAULT_TAU_HIGH
  lookahead_min: float = DEFAULT_LOOKAHEAD_MIN
  lookahead_gain: float = DEFAULT_LOOKAHEAD_GAIN
  unwind_frac: float = DEFAULT_UNWIND_FRAC
  pre_slow_gain: float = DEFAULT_PRE_SLOW_GAIN
  latch_desire: bool = DEFAULT_LATCH_DESIRE


def _clamp_float(val, lo: float, hi: float, default: float) -> float:
  try:
    f = float(val)
  except (TypeError, ValueError):
    return default
  if not math.isfinite(f):
    return default
  return max(lo, min(hi, f))


def load_turn_plan_config(is_angle_control: bool, config_path: str = CONFIG_PATH) -> TurnPlanConfig:
  if not is_angle_control:
    return TurnPlanConfig(enabled=False)

  if os.environ.get(ENV_DISABLE, "").strip().lower() in ("0", "false", "no", "off"):
    return TurnPlanConfig(enabled=False)

  try:
    with open(config_path) as f:
      raw = json.load(f)
  except (OSError, ValueError):
    return TurnPlanConfig()

  if not isinstance(raw, dict):
    return TurnPlanConfig()

  v_full = _clamp_float(raw.get("v_full", DEFAULT_V_FULL), 0.0, 20.0, DEFAULT_V_FULL)
  v_end = _clamp_float(raw.get("v_end", DEFAULT_V_END), v_full + 0.5, 30.0, max(DEFAULT_V_END, v_full + 0.5))
  return TurnPlanConfig(
    enabled=bool(raw.get("enabled", True)),
    v_full=v_full,
    v_end=v_end,
    tau_low=_clamp_float(raw.get("tau_low", DEFAULT_TAU_LOW), 0.0, 0.30, DEFAULT_TAU_LOW),
    tau_high=_clamp_float(raw.get("tau_high", DEFAULT_TAU_HIGH), 0.0, 0.20, DEFAULT_TAU_HIGH),
    lookahead_min=_clamp_float(raw.get("lookahead_min", DEFAULT_LOOKAHEAD_MIN), 2.0, 6.0, DEFAULT_LOOKAHEAD_MIN),
    lookahead_gain=_clamp_float(raw.get("lookahead_gain", DEFAULT_LOOKAHEAD_GAIN), 0.1, 1.5, DEFAULT_LOOKAHEAD_GAIN),
    unwind_frac=_clamp_float(raw.get("unwind_frac", DEFAULT_UNWIND_FRAC), 0.4, 0.9, DEFAULT_UNWIND_FRAC),
    pre_slow_gain=_clamp_float(raw.get("pre_slow_gain", DEFAULT_PRE_SLOW_GAIN), 0.0, 1.5, DEFAULT_PRE_SLOW_GAIN),
    latch_desire=bool(raw.get("latch_desire", DEFAULT_LATCH_DESIRE)),
  )


def save_turn_plan_enabled(enabled: bool, config_path: str = CONFIG_PATH) -> None:
  data: dict = {}
  try:
    with open(config_path) as f:
      loaded = json.load(f)
    if isinstance(loaded, dict):
      data = loaded
  except (OSError, ValueError):
    pass

  data["enabled"] = bool(enabled)
  parent = os.path.dirname(config_path)
  if parent:
    os.makedirs(parent, exist_ok=True)
  tmp_path = f"{config_path}.tmp.{os.getpid()}"
  with open(tmp_path, "w") as f:
    json.dump(data, f, indent=2)
    f.flush()
  os.replace(tmp_path, config_path)


def turn_plan_weight(v_ego: float, v_full: float = DEFAULT_V_FULL, v_end: float = DEFAULT_V_END) -> float:
  return float(np.interp(v_ego, [v_full, v_end], [1.0, 0.0]))


def effective_lat_smooth_seconds(base_tau: float, v_ego: float, cfg: TurnPlanConfig) -> float:
  if not cfg.enabled:
    return float(base_tau)
  w = turn_plan_weight(v_ego, cfg.v_full, cfg.v_end)
  turn_tau = w * cfg.tau_low + (1.0 - w) * cfg.tau_high
  return float(max(base_tau, turn_tau))


def _geom_curvature(s: np.ndarray, yaws: np.ndarray, s_q: float, span: float = GEOM_SPAN) -> float:
  lo = max(float(s[0]), s_q - span)
  hi = min(float(s[-1]), s_q + span)
  if hi - lo < 0.5:
    return 0.0
  return float((np.interp(hi, s, yaws) - np.interp(lo, s, yaws)) / (hi - lo))


def turn_pre_accel(peak_curv: float, s_peak: float, rem_yaw: float, v_ego: float, cfg: TurnPlanConfig) -> float | None:
  if cfg.pre_slow_gain <= 0.0 or abs(peak_curv) <= PRE_SLOW_MIN_CURV or abs(rem_yaw) <= PRE_SLOW_MIN_YAW:
    return None
  v_target = math.sqrt(PRE_SLOW_LAT_ACCEL / abs(peak_curv))
  if v_ego <= v_target:
    return None
  d_brake = max(s_peak - 2.0, 2.5)
  a_need = cfg.pre_slow_gain * (v_target * v_target - v_ego * v_ego) / (2.0 * d_brake)
  return float(np.clip(a_need, PRE_SLOW_MIN_ACCEL, 0.0))


class SpatialTurnTracker:
  def __init__(self, dt: float = 0.05):
    self.dt = dt
    self.turn_dir: float = 0.0
    self.psi_done: float = 0.0
    self.progress: float = 0.0
    self.weight: float = 0.0

  @property
  def active(self) -> bool:
    return self.weight > 0.1

  def in_exit_half(self, unwind_frac: float = DEFAULT_UNWIND_FRAC) -> bool:
    return self.turn_dir != 0.0 and self.progress >= unwind_frac

  def reset(self) -> None:
    self.turn_dir = 0.0
    self.psi_done = 0.0
    self.progress = 0.0
    self.weight = 0.0

  def update(self, plan_pos: np.ndarray, plan_yaw: np.ndarray, action_curv: float, actual_curv: float,
             v_ego: float, lat_action_t: float, cfg: TurnPlanConfig, active: bool = True,
             turn_sign: float = 0.0) -> tuple[float, float | None]:
    if not cfg.enabled or not active:
      self.reset()
      return float(action_curv), None

    v_w = turn_plan_weight(v_ego, cfg.v_full, cfg.v_end)
    if v_w <= 0.0:
      self.reset()
      return float(action_curv), None

    px = np.asarray(plan_pos[:, 0], dtype=np.float64)
    py = np.asarray(plan_pos[:, 1], dtype=np.float64)
    s = np.concatenate(([0.0], np.cumsum(np.hypot(np.diff(px), np.diff(py)))))
    total_arc = float(s[-1])
    if total_arc < MIN_PLAN_ARC:
      self.weight = 0.0
      return float(action_curv), None

    yaws = np.unwrap(np.asarray(plan_yaw, dtype=np.float64))
    yaws = yaws - yaws[0]
    rem_yaw = float(np.interp(min(total_arc, HORIZON_ARC), s, yaws))

    sample_s = np.arange(1.0, min(total_arc, PEAK_ARC_MAX), 1.0)
    geo_ks = np.array([_geom_curvature(s, yaws, float(sq)) for sq in sample_s], dtype=np.float64)
    peak_idx = int(np.argmax(np.abs(geo_ks)))
    peak_k = float(geo_ks[peak_idx])
    s_peak = float(sample_s[peak_idx])

    dir_ref = rem_yaw if abs(rem_yaw) > 0.1 else peak_k
    plan_dir = 1.0 if dir_ref > 0.0 else (-1.0 if dir_ref < 0.0 else 0.0)
    if (abs(rem_yaw) > math.radians(20.0) or abs(peak_k) > 0.05) and plan_dir != 0.0:
      if plan_dir != self.turn_dir:
        self.turn_dir = plan_dir
        self.psi_done = 0.0
    elif abs(rem_yaw) < math.radians(10.0) and abs(peak_k) < 0.025:
      self.psi_done = max(0.0, self.psi_done - 0.8 * self.dt)
      if self.psi_done < 0.02:
        self.turn_dir = 0.0

    if self.turn_dir != 0.0:
      self.psi_done = max(0.0, self.psi_done + self.turn_dir * actual_curv * v_ego * self.dt)
      rem_dir = max(0.0, self.turn_dir * rem_yaw)
      self.progress = float(self.psi_done / max(self.psi_done + rem_dir, math.radians(30.0)))
    else:
      self.progress = 0.0

    look = float(np.clip(cfg.lookahead_min + cfg.lookahead_gain * v_ego, cfg.lookahead_min, MAX_LOOKAHEAD))
    s_look = min(look, total_arc)
    lx = float(np.interp(s_look, s, px))
    ly = float(np.interp(s_look, s, py))
    k_pp = 2.0 * ly / max(lx * lx + ly * ly, 1e-3)

    s_lead = float(np.clip(v_ego * lat_action_t, 1.0, s_look))
    k_geo = _geom_curvature(s, yaws, s_lead)
    k_geo_mid = _geom_curvature(s, yaws, min(total_arc, max(s_lead, 0.5 * s_look)))
    k_geo_eff = k_geo_mid if abs(k_geo_mid) > abs(k_geo) and k_geo_mid * k_pp > 0.0 else k_geo

    k_track = PP_SHARE * k_pp + (1.0 - PP_SHARE) * k_geo_eff
    cap = min(MAX_TRACK_CURV, max(abs(peak_k) * 1.25, abs(action_curv), 0.04))
    k_track = float(np.clip(k_track, -cap, cap))

    cued = turn_sign != 0.0 and turn_sign * plan_dir > 0.0
    if cued:
      yaw_bp = [math.radians(15.0), math.radians(35.0)]
      curv_bp = [0.035, 0.075]
    else:
      yaw_bp = [math.radians(25.0), math.radians(50.0)]
      curv_bp = [0.050, 0.090]
    geom_w = max(
      float(np.interp(abs(rem_yaw), yaw_bp, [0.0, 1.0])),
      float(np.interp(abs(peak_k), curv_bp, [0.0, 1.0])),
    )
    exit_w = float(np.interp(self.progress, [cfg.unwind_frac, 0.95], [1.0, 0.0]))
    self.weight = float(v_w * geom_w * exit_w)

    out_curv = self.weight * k_track + (1.0 - self.weight) * float(action_curv)
    pre_accel = turn_pre_accel(peak_k, s_peak, rem_yaw, v_ego, cfg)
    return float(out_curv), pre_accel
