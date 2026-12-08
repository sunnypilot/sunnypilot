"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from dataclasses import dataclass
import json
import math
import os
import numpy as np

# Low-speed turn plan blending and speed-dependent lateral smoothing for angle-steered cars.
# On Chronos / Model Y rlogs (routes 00000082-00000085), the action head understeered normal 5-7 m/s corners
# (0.85x peak) while spiking 1.5-2.6x on slow crawl turns; 0.85x plan_time below 6 m/s (fading to pure action
# by 11 m/s) with 0.10 s low-speed LP cut shadow turn RMS by 37% and MAE by 51% while avoiding early right-turn
# inside curb cuts.
DEFAULT_SCALE = 0.85
DEFAULT_V_FULL = 6.0  # m/s (~13.4 mph)
DEFAULT_V_END = 11.0  # m/s (~24.6 mph)
DEFAULT_TAU_LOW = 0.10  # s
DEFAULT_TAU_HIGH = 0.05  # s

CONFIG_PATH = "/data/media/0/turn_plan_smooth.json"
ENV_DISABLE = "TURN_PLAN_SMOOTH"


@dataclass(frozen=True)
class TurnPlanConfig:
  enabled: bool = True
  scale: float = DEFAULT_SCALE
  v_full: float = DEFAULT_V_FULL
  v_end: float = DEFAULT_V_END
  tau_low: float = DEFAULT_TAU_LOW
  tau_high: float = DEFAULT_TAU_HIGH


def _clamp_float(val, lo: float, hi: float, default: float) -> float:
  try:
    f = float(val)
  except (TypeError, ValueError):
    return default
  if not math.isfinite(f):
    return default
  return max(lo, min(hi, f))


def load_turn_plan_config(is_angle_control: bool, config_path: str = CONFIG_PATH) -> TurnPlanConfig:
  """Load runtime turn-plan configuration without requiring a Params schema / libparams_c.so rebuild."""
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

  enabled = bool(raw.get("enabled", True))
  scale = _clamp_float(raw.get("scale", DEFAULT_SCALE), 0.5, 1.1, DEFAULT_SCALE)
  v_full = _clamp_float(raw.get("v_full", DEFAULT_V_FULL), 0.0, 20.0, DEFAULT_V_FULL)
  v_end = _clamp_float(raw.get("v_end", DEFAULT_V_END), v_full + 0.5, 30.0, max(DEFAULT_V_END, v_full + 0.5))
  tau_low = _clamp_float(raw.get("tau_low", DEFAULT_TAU_LOW), 0.0, 0.30, DEFAULT_TAU_LOW)
  tau_high = _clamp_float(raw.get("tau_high", DEFAULT_TAU_HIGH), 0.0, 0.20, DEFAULT_TAU_HIGH)
  return TurnPlanConfig(
    enabled=enabled,
    scale=scale,
    v_full=v_full,
    v_end=v_end,
    tau_low=tau_low,
    tau_high=tau_high,
  )


def save_turn_plan_enabled(enabled: bool, config_path: str = CONFIG_PATH) -> None:
  """Persist toggle state atomically while preserving any custom tuning overrides."""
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
  """1.0 at/below v_full, 0.0 at/above v_end, linear in between."""
  return float(np.interp(v_ego, [v_full, v_end], [1.0, 0.0]))


def blend_turn_plan(action_curv: float, plan_curv: float, v_ego: float, cfg: TurnPlanConfig) -> float:
  """Blend action curvature toward scaled plan curvature at low speeds."""
  if not cfg.enabled or not math.isfinite(plan_curv):
    return float(action_curv)
  w = turn_plan_weight(v_ego, cfg.v_full, cfg.v_end)
  if w <= 0.0:
    return float(action_curv)
  return float(w * (cfg.scale * plan_curv) + (1.0 - w) * action_curv)


def effective_lat_smooth_seconds(base_tau: float, v_ego: float, cfg: TurnPlanConfig) -> float:
  """Return speed-dependent curvature low-pass time constant, never below base_tau."""
  if not cfg.enabled:
    return float(base_tau)
  w = turn_plan_weight(v_ego, cfg.v_full, cfg.v_end)
  turn_tau = w * cfg.tau_low + (1.0 - w) * cfg.tau_high
  return float(max(base_tau, turn_tau))
