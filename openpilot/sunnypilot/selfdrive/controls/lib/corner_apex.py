"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

import math
from typing import Any

from openpilot.common.params import Params

DT_CTRL = 0.01  # s
DT_MDL = 0.05  # s
IDX_N = 33
T_IDXS = tuple(10.0 * ((i / 32.0) ** 2) for i in range(IDX_N))  # s
X_IDXS = tuple(192.0 * ((i / 32.0) ** 2) for i in range(IDX_N))  # m

MIN_SPEED_MS = 6.5  # m/s
FULL_SPEED_MS = 11.0  # m/s
MIN_LANE_PROB = 0.55
FULL_LANE_PROB = 0.75
MIN_LANE_WIDTH = 2.90  # m
FULL_LANE_WIDTH = 3.25  # m
MIN_LANE_WIDTH_INSIDE = 2.50  # m
FULL_LANE_WIDTH_INSIDE = 2.85  # m
MAX_LANE_WIDTH = 4.80  # m
DEFAULT_LANE_WIDTH = 3.25  # m

MIN_LINE_MARGIN = 1.20  # m
MIN_ROAD_EDGE_MARGIN = 1.40  # m

APPROACH_CURVE_ON = 1.15  # m/s^2
APPROACH_CURVE_FULL = 2.25  # m/s^2
STRAIGHT_FADE_START = 0.50  # m/s^2
STRAIGHT_FADE_END = 1.05  # m/s^2
PRE_ENTRY_OFFSET_M = 0.24  # m
KP_PRE_ENTRY = 1.15  # (m/s^2)/m
KD_PRE_ENTRY = 0.70  # (m/s^2)/(m/s)
MAX_PRE_ENTRY_LAT_ACCEL = 0.32  # m/s^2

EARLY_DELAY_LOOKAHEAD_S = 0.95  # s
EARLY_DELAY_MIN_DIST_M = 12.0  # m
EARLY_DELAY_MAX_DIST_M = 28.0  # m
EARLY_DELAY_EXCESS_ON = 0.25  # m/s^2
EARLY_DELAY_CUR_FADE_START = 1.20  # m/s^2
EARLY_DELAY_CUR_FADE_END = 2.10  # m/s^2
EARLY_DELAY_OUTSIDE_SAFE_MIN = 1.45  # m
EARLY_DELAY_OUTSIDE_SAFE_FULL = 1.70  # m
MAX_ENTRY_DELAY_LAT_ACCEL = 0.55  # m/s^2

PLAN_CUT_TURN_ON = 0.70  # m/s^2
PLAN_CUT_TURN_FULL = 1.30  # m/s^2
PLAN_CUT_START_M = 0.22  # m
PLAN_CUT_FULL_M = 0.65  # m
MAX_PLAN_CUT_LAT_ACCEL = 0.55  # m/s^2

GUARD_CURVE_ON = 1.25  # m/s^2
GUARD_CURVE_FULL = 2.00  # m/s^2
OUTSIDE_GUARD_START_M = 1.20  # m
OUTSIDE_GUARD_FULL_M = 0.98  # m
OUTSIDE_GUARD_MIN_EGO_OFFSET_M = 0.15  # m
MAX_GUARD_LAT_ACCEL = 0.35  # m/s^2

INSIDE_GUARD_CURVE_ON = 0.75  # m/s^2
INSIDE_GUARD_CURVE_FULL = 1.40  # m/s^2
INSIDE_GUARD_START_M = 1.35  # m
INSIDE_GUARD_FULL_M = 1.05  # m
INSIDE_GUARD_OUTSIDE_SAFE_MIN = 1.45  # m
INSIDE_GUARD_OUTSIDE_SAFE_FULL = 1.70  # m
INSIDE_GUARD_RE_SAFE_MIN = 1.50  # m
MAX_INSIDE_GUARD_LAT_ACCEL = 0.65  # m/s^2
OUTWARD_RELIEF_MAX_MDL_FRAC = 0.80  # never reverse model turn direction

MAX_DELTA_LAT_ACCEL = 0.65  # m/s^2
MAX_DELTA_LAT_JERK = 1.80  # m/s^3
OVERRIDE_FADE_JERK = 3.00  # m/s^3

TAU_Y_EGO = 0.12  # s
TAU_Y_DOT = 0.25  # s
TAU_A_CUR = 0.12  # s
TAU_Y_TARGET = 0.25  # s
TAU_LANE_CURV = 0.12  # s
TAU_LANE_WIDTH = 6.0  # s
TAU_PLAN_CUT = 0.10  # s


def _clamp(val: float, lo: float, hi: float) -> float:
  if val < lo:
    return lo
  if val > hi:
    return hi
  return val


def _smoothstep(x: float, edge0: float, edge1: float) -> float:
  if x <= edge0:
    return 0.0
  if x >= edge1:
    return 1.0
  t = (x - edge0) / (edge1 - edge0)
  return t * t * (3.0 - 2.0 * t)


def _lpf(prev: float, target: float, tau: float, dt: float) -> float:
  if tau <= 0.0:
    return target
  alpha = 1.0 - math.exp(-dt / tau)
  return prev + alpha * (target - prev)


def _get_field(obj: Any, name: str, default: Any = None) -> Any:
  if obj is None:
    return default
  if isinstance(obj, dict):
    return obj.get(name, default)
  return getattr(obj, name, default)


def _line_y_seq(line: Any) -> Any:
  if isinstance(line, dict):
    return line.get("y", ())
  if hasattr(line, "y"):
    return line.y
  return line


def _line_x_seq(line: Any) -> Any:
  if isinstance(line, dict):
    return line.get("x", ())
  if hasattr(line, "x"):
    return line.x
  return ()


def _interp_seq(x: float, xs: tuple[float, ...], ys: tuple[float, ...]) -> float:
  n = len(xs)
  if n == 0:
    return 0.0
  if x <= xs[0]:
    return ys[0]
  if x >= xs[-1]:
    return ys[-1]
  for i in range(1, n):
    x1 = xs[i]
    if x <= x1:
      x0 = xs[i - 1]
      dx = x1 - x0
      if dx <= 1e-6:
        return ys[i]
      return ys[i - 1] + (x - x0) * (ys[i] - ys[i - 1]) / dx
  return ys[-1]


def _estimate_lane_curvature(xs: tuple[float, ...], cs: tuple[float, ...], dist_m: float) -> float:
  if len(xs) < 4 or xs[-1] < 8.0:
    return 0.0
  d = min(dist_m, xs[-1])
  if d < 8.0:
    return 0.0
  c0 = cs[0]
  # Average two chord ratios to cancel offset and heading while damping single-bin vision jitter.
  k_sum = 0.0
  k_cnt = 0
  for frac1, frac2 in ((0.45, 0.90), (0.55, 1.00)):
    x1 = d * frac1
    x2 = d * frac2
    if x1 > 1.0 and (x2 - x1) > 1.0:
      c1 = _interp_seq(x1, xs, cs)
      c2 = _interp_seq(x2, xs, cs)
      k_sum += 2.0 * (((c2 - c0) / x2) - ((c1 - c0) / x1)) / (x2 - x1)
      k_cnt += 1
  return (k_sum / k_cnt) if k_cnt > 0 else 0.0


class CornerApexShaper:
  def __init__(self, params: Params | None = None, *, enabled: bool | None = None) -> None:
    self.params = params
    if enabled is not None:
      self.enabled = bool(enabled)
    elif params is not None:
      self.enabled = params.get_bool("CornerApexShaping")
    else:
      self.enabled = False

    self._model_valid: bool = False
    self._ly0: float = -1.65
    self._ry0: float = 1.65
    self._lp: float = 0.0
    self._rp: float = 0.0
    self._lane_prob_min: float = 0.0
    self._lane_width: float = DEFAULT_LANE_WIDTH
    self._lane_width_filt: float = DEFAULT_LANE_WIDTH
    self._lane_width_initialized: bool = False
    self._re_left: float = -10.0
    self._re_right: float = 10.0
    self._a_near: float = 0.0
    self._a_far: float = 0.0
    self._lane_xs: tuple[float, ...] = ()
    self._lane_ly: tuple[float, ...] = ()
    self._lane_ry: tuple[float, ...] = ()
    self._lane_cs: tuple[float, ...] = ()
    self._has_lane_geom: bool = False
    self._plan_xs: tuple[float, ...] = ()
    self._plan_ys: tuple[float, ...] = ()
    self._has_plan_geom: bool = False
    self._k_lane_near_filt: float = 0.0
    self._plan_cut_filt: float = 0.0

    self._y_ego_filt: float = 0.0
    self._y_dot_filt: float = 0.0
    self._y_initialized: bool = False
    self._a_cur_filt: float = 0.0
    self._y_target_filt: float = 0.0
    self._delta_lat_accel: float = 0.0

    self.target_offset_y: float = 0.0
    self.y_ego: float = 0.0
    self.delta_lat_accel: float = 0.0
    self.delta_curvature: float = 0.0
    self.mode: str = "inactive"

  def get_params(self) -> None:
    if self.params is not None:
      self.enabled = self.params.get_bool("CornerApexShaping")

  def reset(self) -> None:
    self._y_dot_filt = 0.0
    self._y_target_filt = 0.0
    self._delta_lat_accel = 0.0
    self._a_cur_filt = 0.0
    self._k_lane_near_filt = 0.0
    self._plan_cut_filt = 0.0
    self.target_offset_y = 0.0
    self.delta_lat_accel = 0.0
    self.delta_curvature = 0.0
    self.mode = "inactive"

  def _centerline_for_dir(self, s_dir: float) -> tuple[float, ...]:
    outside_prob = self._lp if s_dir > 0.0 else self._rp
    if outside_prob >= MIN_LANE_PROB:
      return self._lane_cs
    half_w = 0.5 * self._lane_width_filt
    if s_dir > 0.0:
      return tuple(ry - half_w for ry in self._lane_ry)
    return tuple(ly + half_w for ly in self._lane_ly)

  def _outside_clearance_for_dir(self, s_dir: float) -> float:
    inside_clearance = self._ry0 if s_dir > 0.0 else (-self._ly0)
    measured_outside = (-self._ly0) if s_dir > 0.0 else self._ry0
    outside_prob = self._lp if s_dir > 0.0 else self._rp
    if outside_prob >= MIN_LANE_PROB:
      return measured_outside
    est_outside = max(0.0, self._lane_width_filt - inside_clearance)
    if outside_prob >= 0.25:
      return min(est_outside, measured_outside)
    return est_outside

  def update_model(self, model_v2: Any, dt_mdl: float = DT_MDL) -> None:
    if model_v2 is None:
      self._model_valid = False
      return

    lane_lines = _get_field(model_v2, "laneLines", None)
    lane_probs = _get_field(model_v2, "laneLineProbs", None)
    if lane_lines is None or lane_probs is None or len(lane_lines) < 3 or len(lane_probs) < 3:
      self._model_valid = False
      return

    ly_arr = _line_y_seq(lane_lines[1])
    ry_arr = _line_y_seq(lane_lines[2])
    if len(ly_arr) == 0 or len(ry_arr) == 0:
      self._model_valid = False
      return

    ly0 = float(ly_arr[0])
    ry0 = float(ry_arr[0])
    lp = float(lane_probs[1])
    rp = float(lane_probs[2])
    if not (math.isfinite(ly0) and math.isfinite(ry0) and math.isfinite(lp) and math.isfinite(rp)):
      self._model_valid = False
      return

    self._ly0 = ly0
    self._ry0 = ry0
    self._lp = lp
    self._rp = rp
    self._lane_width = ry0 - ly0
    self._lane_prob_min = lp if lp < rp else rp

    if lp >= 0.65 and rp >= 0.65 and MIN_LANE_WIDTH_INSIDE <= self._lane_width <= 4.60:
      clamped_w = _clamp(self._lane_width, 2.55, 4.40)
      if not self._lane_width_initialized:
        self._lane_width_filt = clamped_w
        self._lane_width_initialized = True
      else:
        self._lane_width_filt = _lpf(self._lane_width_filt, clamped_w, TAU_LANE_WIDTH, dt_mdl)

    n_line = min(len(ly_arr), len(ry_arr))
    if n_line >= 6:
      lx_raw = _line_x_seq(lane_lines[1])
      x_src = lx_raw if len(lx_raw) >= n_line else X_IDXS
      n_geom = min(n_line, len(x_src))
      xs_list: list[float] = []
      ly_list: list[float] = []
      ry_list: list[float] = []
      cs_list: list[float] = []
      for i in range(n_geom):
        xi = float(x_src[i])
        li = float(ly_arr[i])
        ri = float(ry_arr[i])
        if not (math.isfinite(xi) and math.isfinite(li) and math.isfinite(ri)):
          continue
        xs_list.append(xi)
        ly_list.append(li)
        ry_list.append(ri)
        cs_list.append(0.5 * (li + ri))
        if xi > 35.0:
          break
      if len(xs_list) >= 4 and xs_list[-1] >= 10.0:
        self._lane_xs = tuple(xs_list)
        self._lane_ly = tuple(ly_list)
        self._lane_ry = tuple(ry_list)
        self._lane_cs = tuple(cs_list)
        self._has_lane_geom = True
      else:
        self._lane_xs = ()
        self._lane_ly = ()
        self._lane_ry = ()
        self._lane_cs = ()
        self._has_lane_geom = False
    else:
      self._lane_xs = ()
      self._lane_ly = ()
      self._lane_ry = ()
      self._lane_cs = ()
      self._has_lane_geom = False

    position = _get_field(model_v2, "position", None)
    pos_x = _get_field(position, "x", None) if position is not None else None
    pos_y = _get_field(position, "y", None) if position is not None else None
    if pos_x is not None and pos_y is not None and len(pos_x) >= 6 and len(pos_y) >= 6:
      n_pos = min(len(pos_x), len(pos_y))
      px_list: list[float] = []
      py_list: list[float] = []
      for i in range(n_pos):
        pxi = float(pos_x[i])
        pyi = float(pos_y[i])
        if not (math.isfinite(pxi) and math.isfinite(pyi)):
          continue
        px_list.append(pxi)
        py_list.append(pyi)
        if pxi > 35.0:
          break
      if len(px_list) >= 4 and px_list[-1] >= 10.0:
        self._plan_xs = tuple(px_list)
        self._plan_ys = tuple(py_list)
        self._has_plan_geom = True
      else:
        self._plan_xs = ()
        self._plan_ys = ()
        self._has_plan_geom = False
    else:
      self._plan_xs = ()
      self._plan_ys = ()
      self._has_plan_geom = False

    road_edges = _get_field(model_v2, "roadEdges", ())
    if road_edges is not None and len(road_edges) >= 2:
      re0 = _line_y_seq(road_edges[0])
      re1 = _line_y_seq(road_edges[1])
      if len(re0) > 0 and len(re1) > 0:
        rl = float(re0[0])
        rr = float(re1[0])
        self._re_left = rl if math.isfinite(rl) else -10.0
        self._re_right = rr if math.isfinite(rr) else 10.0
      else:
        self._re_left = -10.0
        self._re_right = 10.0
    else:
      self._re_left = -10.0
      self._re_right = 10.0

    # Positive y_ego means ego sits right of lane center.
    if lp >= MIN_LANE_PROB and rp >= MIN_LANE_PROB:
      y_ego_raw = -0.5 * (ly0 + ry0)
    elif rp >= MIN_LANE_PROB:
      y_ego_raw = 0.5 * self._lane_width_filt - ry0
    elif lp >= MIN_LANE_PROB:
      y_ego_raw = -0.5 * self._lane_width_filt - ly0
    else:
      y_ego_raw = -0.5 * (ly0 + ry0)
    self.y_ego = y_ego_raw
    if not self._y_initialized:
      self._y_ego_filt = y_ego_raw
      self._y_dot_filt = 0.0
      self._y_initialized = True
    else:
      prev = self._y_ego_filt
      self._y_ego_filt = _lpf(prev, y_ego_raw, TAU_Y_EGO, dt_mdl)
      y_dot_raw = (self._y_ego_filt - prev) / (dt_mdl if dt_mdl > 1e-3 else DT_MDL)
      self._y_dot_filt = _lpf(self._y_dot_filt, _clamp(y_dot_raw, -3.0, 3.0), TAU_Y_DOT, dt_mdl)

    orient_rate = _get_field(model_v2, "orientationRate", None)
    velocity = _get_field(model_v2, "velocity", None)
    rates = _get_field(orient_rate, "z", ()) if orient_rate is not None else ()
    vels = _get_field(velocity, "x", ()) if velocity is not None else ()
    pos_t = _get_field(position, "t", None) if position is not None else None
    t_arr = pos_t if (pos_t is not None and len(pos_t) > 0) else T_IDXS
    n = min(len(rates), len(vels), len(t_arr))

    near_sum = 0.0
    near_cnt = 0
    mid_sum = 0.0
    mid_cnt = 0
    far_sum = 0.0
    far_cnt = 0
    for i in range(n):
      ti = float(t_arr[i])
      if ti > 3.60:
        break
      al = float(rates[i]) * float(vels[i])
      if not math.isfinite(al):
        continue
      if 0.35 <= ti <= 1.30:
        near_sum += al
        near_cnt += 1
      if 1.00 <= ti <= 2.40:
        mid_sum += al
        mid_cnt += 1
      if 2.00 <= ti <= 3.60:
        far_sum += al
        far_cnt += 1

    self._a_near = (near_sum / near_cnt) if near_cnt > 0 else 0.0
    a_mid = (mid_sum / mid_cnt) if mid_cnt > 0 else self._a_near
    a_far_tail = (far_sum / far_cnt) if far_cnt > 0 else a_mid
    self._a_far = a_far_tail if abs(a_far_tail) >= abs(a_mid) else a_mid
    self._model_valid = True

  def update(
    self,
    lat_active: bool,
    v_ego: float,
    current_curvature: float,
    model_desired_curvature: float,
    cs: Any,
    lane_change_active: bool,
    dt: float = DT_CTRL,
  ) -> float:
    if not self.enabled or not lat_active or not math.isfinite(v_ego):
      self.reset()
      return 0.0

    steering_pressed = bool(_get_field(cs, "steeringPressed", False))
    blinker_or_lc = bool(
      lane_change_active
      or _get_field(cs, "leftBlinker", False)
      or _get_field(cs, "rightBlinker", False)
    )
    base_ok = not (steering_pressed or not self._model_valid or blinker_or_lc or v_ego < MIN_SPEED_MS)
    w_speed = _smoothstep(v_ego, MIN_SPEED_MS, FULL_SPEED_MS) if base_ok else 0.0

    if (
      not base_ok
      or self._lane_prob_min < MIN_LANE_PROB
      or self._lane_width < MIN_LANE_WIDTH
      or self._lane_width > MAX_LANE_WIDTH
    ):
      w_gates_both = 0.0
    else:
      w_conf = _smoothstep(self._lane_prob_min, MIN_LANE_PROB, FULL_LANE_PROB)
      w_w_lo = _smoothstep(self._lane_width, MIN_LANE_WIDTH, FULL_LANE_WIDTH)
      w_w_hi = 1.0 - _smoothstep(self._lane_width, MAX_LANE_WIDTH - 0.50, MAX_LANE_WIDTH)
      w_gates_both = w_speed * w_conf * w_w_lo * w_w_hi

    v_sq = v_ego * v_ego
    a_cur = _lpf(self._a_cur_filt, current_curvature * v_sq, TAU_A_CUR, dt)
    self._a_cur_filt = a_cur
    a_mdl = model_desired_curvature * v_sq
    a_near = self._a_near
    a_far = self._a_far

    # Once committed to a turn, outside pre-entry setup must stay 0.0.
    turn_commit_mag = max(abs(a_cur), abs(a_mdl), 0.55 * abs(a_near))
    w_straight = 1.0 - _smoothstep(turn_commit_mag, STRAIGHT_FADE_START, STRAIGHT_FADE_END)
    # Outside guardian requires physical turn commitment (a_cur), not premature a_mdl.
    w_in_turn_cur = _smoothstep(abs(a_cur), GUARD_CURVE_ON, GUARD_CURVE_FULL)
    w_in_turn_any = _smoothstep(max(abs(a_cur), abs(a_mdl)), GUARD_CURVE_ON, GUARD_CURVE_FULL)
    w_in_turn_inside = _smoothstep(max(abs(a_cur), abs(a_mdl)), INSIDE_GUARD_CURVE_ON, INSIDE_GUARD_CURVE_FULL)

    delta_a_cmd = 0.0
    y_target_raw = 0.0
    mode = "inactive"
    allow_outward_relief = False

    left_bsm = bool(_get_field(cs, "leftBlindspot", False))
    right_bsm = bool(_get_field(cs, "rightBlindspot", False))

    def _inside_gate_weight(s_dir: float) -> float:
      if not base_ok:
        return 0.0
      in_prob = self._rp if s_dir > 0.0 else self._lp
      if in_prob < MIN_LANE_PROB:
        return 0.0
      out_prob = self._lp if s_dir > 0.0 else self._rp
      eff_w = self._lane_width if out_prob >= MIN_LANE_PROB else self._lane_width_filt
      if eff_w < MIN_LANE_WIDTH_INSIDE or eff_w > MAX_LANE_WIDTH:
        return 0.0
      w_c = _smoothstep(in_prob, MIN_LANE_PROB, FULL_LANE_PROB)
      w_lo = _smoothstep(eff_w, MIN_LANE_WIDTH_INSIDE, FULL_LANE_WIDTH_INSIDE)
      w_hi = 1.0 - _smoothstep(eff_w, MAX_LANE_WIDTH - 0.50, MAX_LANE_WIDTH)
      return w_speed * w_c * w_lo * w_hi

    def _cap_outward_relief(relief_a: float, s_dir: float) -> float:
      if abs(a_mdl) > 0.15 and a_mdl * s_dir > 0.0:
        max_relief = OUTWARD_RELIEF_MAX_MDL_FRAC * abs(a_mdl)
        if abs(relief_a) > max_relief:
          return -s_dir * max_relief
      return relief_a

    if w_gates_both > 0.0:
      half_w = 0.5 * self._lane_width
      y_min_safe = min(0.0, max(-half_w + MIN_LINE_MARGIN, (self.y_ego + self._re_left) + MIN_ROAD_EDGE_MARGIN))
      y_max_safe = max(0.0, min(half_w - MIN_LINE_MARGIN, (self.y_ego + self._re_right) - MIN_ROAD_EDGE_MARGIN))
      if left_bsm:
        y_min_safe = max(y_min_safe, 0.0)
      if right_bsm:
        y_max_safe = min(y_max_safe, 0.0)

      w_approach = _smoothstep(abs(a_far), APPROACH_CURVE_ON, APPROACH_CURVE_FULL)
      w_pre = w_gates_both * w_straight * w_approach
      if w_pre > 0.01:
        s_far = 1.0 if a_far >= 0.0 else -1.0
        y_target_raw = _clamp(-s_far * PRE_ENTRY_OFFSET_M * w_pre, y_min_safe, y_max_safe)
        self._y_target_filt = _lpf(self._y_target_filt, y_target_raw, TAU_Y_TARGET, dt)
        e_y = _clamp(self._y_target_filt - self._y_ego_filt, -0.50, 0.50)
        pre_a = (KP_PRE_ENTRY * e_y - KD_PRE_ENTRY * self._y_dot_filt) * w_pre
        delta_a_cmd = _clamp(pre_a, -MAX_PRE_ENTRY_LAT_ACCEL, MAX_PRE_ENTRY_LAT_ACCEL)
        mode = "pre_entry"
      else:
        self._y_target_filt = _lpf(self._y_target_filt, 0.0, TAU_Y_TARGET, dt)
    else:
      self._y_target_filt = _lpf(self._y_target_filt, 0.0, TAU_Y_TARGET, dt)

    if base_ok:
      s_mdl = 1.0 if a_mdl >= 0.0 else -1.0
      w_gates_in_mdl = _inside_gate_weight(s_mdl)

      if self._has_lane_geom and w_gates_in_mdl > 0.0 and abs(a_mdl) > EARLY_DELAY_EXCESS_ON:
        look_dist = _clamp(v_ego * EARLY_DELAY_LOOKAHEAD_S, EARLY_DELAY_MIN_DIST_M, EARLY_DELAY_MAX_DIST_M)
        cs_dir = self._centerline_for_dir(s_mdl)
        k_lane_raw = _estimate_lane_curvature(self._lane_xs, cs_dir, look_dist)
        self._k_lane_near_filt = _lpf(self._k_lane_near_filt, k_lane_raw, TAU_LANE_CURV, dt)
        a_lane_near = self._k_lane_near_filt * v_sq
        a_lane_in_dir = max(0.0, a_lane_near * s_mdl)
        early_excess = abs(a_mdl) - a_lane_in_dir
        outside_clearance_mdl = self._outside_clearance_for_dir(s_mdl)
        outside_re_mdl = (-self._re_left) if s_mdl > 0.0 else self._re_right
        outside_bsm_mdl = left_bsm if s_mdl > 0.0 else right_bsm
        w_entry_phase = 1.0 - _smoothstep(abs(a_cur), EARLY_DELAY_CUR_FADE_START, EARLY_DELAY_CUR_FADE_END)
        w_out_safe_mdl = (
          0.0 if (outside_bsm_mdl or outside_re_mdl < INSIDE_GUARD_RE_SAFE_MIN)
          else _smoothstep(outside_clearance_mdl, EARLY_DELAY_OUTSIDE_SAFE_MIN, EARLY_DELAY_OUTSIDE_SAFE_FULL)
        )
        if early_excess > EARLY_DELAY_EXCESS_ON and w_entry_phase > 0.01 and w_out_safe_mdl > 0.01:
          delay_mag = _clamp(0.65 * (early_excess - EARLY_DELAY_EXCESS_ON), 0.0, MAX_ENTRY_DELAY_LAT_ACCEL)
          delay_a = -s_mdl * delay_mag * w_gates_in_mdl * w_entry_phase * w_out_safe_mdl
          delay_a = _cap_outward_relief(delay_a, s_mdl)
          if abs(delay_a) > abs(delta_a_cmd):
            delta_a_cmd = delay_a
            mode = "early_entry_delay"
            allow_outward_relief = True

      s_turn = 1.0 if (a_mdl if abs(a_mdl) >= abs(a_cur) else a_cur) >= 0.0 else -1.0
      w_gates_in_turn = _inside_gate_weight(s_turn)
      outside_clearance = self._outside_clearance_for_dir(s_turn)
      inside_clearance = self._ry0 if s_turn > 0.0 else (-self._ly0)
      outside_re = (-self._re_left) if s_turn > 0.0 else self._re_right
      inside_bsm = right_bsm if s_turn > 0.0 else left_bsm
      outside_bsm = left_bsm if s_turn > 0.0 else right_bsm

      w_turn_cut = _smoothstep(max(abs(a_cur), abs(a_mdl)), PLAN_CUT_TURN_ON, PLAN_CUT_TURN_FULL)
      if self._has_lane_geom and self._has_plan_geom and w_gates_in_turn > 0.0 and w_turn_cut > 0.01:
        cs_turn = self._centerline_for_dir(s_turn)
        d_max = min(self._lane_xs[-1], self._plan_xs[-1])
        d1 = min(_clamp(v_ego * 0.70, 9.0, 16.0), d_max)
        d2 = min(_clamp(v_ego * 1.15, 14.0, 25.0), d_max)
        cut1 = (_interp_seq(d1, self._plan_xs, self._plan_ys) - _interp_seq(d1, self._lane_xs, cs_turn)) * s_turn
        cut2 = (_interp_seq(d2, self._plan_xs, self._plan_ys) - _interp_seq(d2, self._lane_xs, cs_turn)) * s_turn
        plan_cut_raw = 0.60 * cut1 + 0.40 * cut2
        self._plan_cut_filt = _lpf(self._plan_cut_filt, plan_cut_raw, TAU_PLAN_CUT, dt)
        if (
          not outside_bsm
          and self._plan_cut_filt > PLAN_CUT_START_M
          and outside_clearance > INSIDE_GUARD_OUTSIDE_SAFE_MIN
          and outside_re >= INSIDE_GUARD_RE_SAFE_MIN
        ):
          w_cut = _smoothstep(self._plan_cut_filt, PLAN_CUT_START_M, PLAN_CUT_FULL_M)
          w_out_safe = _smoothstep(outside_clearance, INSIDE_GUARD_OUTSIDE_SAFE_MIN, INSIDE_GUARD_OUTSIDE_SAFE_FULL)
          cut_a = -s_turn * MAX_PLAN_CUT_LAT_ACCEL * w_gates_in_turn * w_turn_cut * w_cut * w_out_safe
          cut_a = _cap_outward_relief(cut_a, s_turn)
          if abs(cut_a) > abs(delta_a_cmd):
            delta_a_cmd = cut_a
            mode = "plan_cut_guard"
            allow_outward_relief = True
      else:
        self._plan_cut_filt = _lpf(self._plan_cut_filt, 0.0, TAU_PLAN_CUT, dt)

      if w_in_turn_inside > 0.01 or w_in_turn_any > 0.01:
        ego_outside_offset = self._y_ego_filt * (-s_turn)
        if (
          w_gates_both > 0.0
          and w_in_turn_cur > 0.01
          and not inside_bsm
          and outside_clearance < OUTSIDE_GUARD_START_M
          and ego_outside_offset > OUTSIDE_GUARD_MIN_EGO_OFFSET_M
        ):
          w_out = _smoothstep(OUTSIDE_GUARD_START_M - outside_clearance, 0.0, OUTSIDE_GUARD_START_M - OUTSIDE_GUARD_FULL_M)
          guard_a = s_turn * MAX_GUARD_LAT_ACCEL * w_gates_both * w_in_turn_cur * w_out
          outward_vel = max(0.0, self._y_dot_filt * (-s_turn))
          guard_a += s_turn * _clamp(0.45 * outward_vel, 0.0, 0.12) * w_gates_both * w_in_turn_cur * w_out
          guard_a = _clamp(guard_a, -MAX_GUARD_LAT_ACCEL, MAX_GUARD_LAT_ACCEL)
          if abs(guard_a) > abs(delta_a_cmd):
            delta_a_cmd = guard_a
            mode = "outside_guard"
            allow_outward_relief = False
        elif (
          w_gates_in_turn > 0.0
          and w_in_turn_inside > 0.01
          and not outside_bsm
          and inside_clearance < INSIDE_GUARD_START_M
          and outside_clearance > INSIDE_GUARD_OUTSIDE_SAFE_MIN
          and outside_re >= INSIDE_GUARD_RE_SAFE_MIN
        ):
          w_in_paint = _smoothstep(INSIDE_GUARD_START_M - inside_clearance, 0.0, INSIDE_GUARD_START_M - INSIDE_GUARD_FULL_M)
          w_out_safe = _smoothstep(outside_clearance, INSIDE_GUARD_OUTSIDE_SAFE_MIN, INSIDE_GUARD_OUTSIDE_SAFE_FULL)
          in_guard_a = -s_turn * MAX_INSIDE_GUARD_LAT_ACCEL * w_gates_in_turn * w_in_turn_inside * w_in_paint * w_out_safe
          inward_vel = max(0.0, self._y_dot_filt * s_turn)
          in_guard_a += -s_turn * _clamp(0.50 * inward_vel, 0.0, 0.18) * w_gates_in_turn * w_in_turn_inside * w_in_paint * w_out_safe
          in_guard_a = _clamp(in_guard_a, -MAX_INSIDE_GUARD_LAT_ACCEL, MAX_INSIDE_GUARD_LAT_ACCEL)
          in_guard_a = _cap_outward_relief(in_guard_a, s_turn)
          if abs(in_guard_a) > abs(delta_a_cmd):
            delta_a_cmd = in_guard_a
            mode = "inside_guard"
            allow_outward_relief = True
        elif mode == "inactive" and w_in_turn_any > 0.01:
          mode = "hands_off_turn"
    else:
      self._plan_cut_filt = _lpf(self._plan_cut_filt, 0.0, TAU_PLAN_CUT, dt)

    # Only explicit inward-cut relief modes may oppose a committed turn.
    if turn_commit_mag >= STRAIGHT_FADE_END and not allow_outward_relief:
      s_commit = 1.0 if (a_mdl if abs(a_mdl) >= abs(a_cur) else a_cur) >= 0.0 else -1.0
      if delta_a_cmd * s_commit < 0.0:
        delta_a_cmd = 0.0

    delta_a_cmd = _clamp(delta_a_cmd, -MAX_DELTA_LAT_ACCEL, MAX_DELTA_LAT_ACCEL)
    self.target_offset_y = self._y_target_filt
    self.mode = mode

    max_jerk = OVERRIDE_FADE_JERK if steering_pressed else MAX_DELTA_LAT_JERK
    max_step = max_jerk * dt
    diff = delta_a_cmd - self._delta_lat_accel
    if diff > max_step:
      self._delta_lat_accel += max_step
    elif diff < -max_step:
      self._delta_lat_accel -= max_step
    else:
      self._delta_lat_accel = delta_a_cmd

    self.delta_lat_accel = self._delta_lat_accel
    v_safe_sq = max(v_ego, MIN_SPEED_MS) ** 2
    self.delta_curvature = self._delta_lat_accel / v_safe_sq
    return self.delta_curvature
