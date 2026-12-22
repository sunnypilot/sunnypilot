"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

import math
from types import SimpleNamespace

from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.selfdrive.controls.lib.corner_apex import (
  DT_CTRL,
  MAX_DELTA_LAT_ACCEL,
  OUTWARD_RELIEF_MAX_MDL_FRAC,
  T_IDXS,
  X_IDXS,
  CornerApexShaper,
)


def _make_cs(
  *,
  steering_pressed: bool = False,
  left_blinker: bool = False,
  right_blinker: bool = False,
  left_blindspot: bool = False,
  right_blindspot: bool = False,
) -> SimpleNamespace:
  return SimpleNamespace(
    steeringPressed=steering_pressed,
    leftBlinker=left_blinker,
    rightBlinker=right_blinker,
    leftBlindspot=left_blindspot,
    rightBlindspot=right_blindspot,
  )


def _make_model(
  *,
  v: float = 20.0,
  ly0: float = -1.75,
  ry0: float = 1.75,
  lp: float = 0.9,
  rp: float = 0.9,
  re_left: float = -5.0,
  re_right: float = 5.0,
  a_near: float = 0.0,
  a_far: float = 0.0,
  lane_k: float = 0.0,
  plan_cut_y: float = 0.0,
) -> SimpleNamespace:
  xs = X_IDXS
  ly = tuple(ly0 + 0.5 * lane_k * x * x for x in xs)
  ry = tuple(ry0 + 0.5 * lane_k * x * x for x in xs)
  cs = tuple(0.5 * (li + ri) for li, ri in zip(ly, ry, strict=True))
  py = tuple(c + plan_cut_y * min(1.0, x / 10.0) for x, c in zip(xs, cs, strict=True))

  rates = []
  vels = []
  for t in T_IDXS:
    a = a_near if t < 1.5 else a_far
    rates.append(a / max(v, 1.0))
    vels.append(v)

  return SimpleNamespace(
    laneLines=[
      SimpleNamespace(x=xs, y=tuple(y - 3.5 for y in ly)),
      SimpleNamespace(x=xs, y=ly),
      SimpleNamespace(x=xs, y=ry),
      SimpleNamespace(x=xs, y=tuple(y + 3.5 for y in ry)),
    ],
    laneLineProbs=[0.0, lp, rp, 0.0],
    roadEdges=[
      SimpleNamespace(x=xs, y=tuple(re_left for _ in xs)),
      SimpleNamespace(x=xs, y=tuple(re_right for _ in xs)),
    ],
    position=SimpleNamespace(t=T_IDXS, x=xs, y=py),
    orientationRate=SimpleNamespace(z=tuple(rates)),
    velocity=SimpleNamespace(x=tuple(vels)),
  )


class TestCornerApexShaper(OpenpilotTestCase):
  def test_inactive_when_disabled_or_inhibited(self) -> None:
    shaper = CornerApexShaper(enabled=False)
    shaper.update_model(_make_model(a_far=2.5))
    delta = shaper.update(True, 20.0, 0.0, 0.0, _make_cs(), False)
    assert delta == 0.0
    assert shaper.mode == "inactive"

    shaper.enabled = True
    assert shaper.update(False, 20.0, 0.0, 0.0, _make_cs(), False) == 0.0
    assert shaper.update(True, 4.0, 0.0, 0.0, _make_cs(), False) == 0.0
    assert shaper.update(True, 20.0, 0.0, 0.0, _make_cs(left_blinker=True), False) == 0.0
    assert shaper.update(True, 20.0, 0.0, 0.0, _make_cs(steering_pressed=True), False) == 0.0
    assert shaper.update(True, 20.0, 0.0, 0.0, _make_cs(), True) == 0.0

  def test_pre_entry_sets_up_wide_and_respects_bsm(self) -> None:
    shaper = CornerApexShaper(enabled=True)
    # Upcoming right curve (a_far > 0) -> outside pre-entry shifts left (negative y / negative delta_a).
    shaper.update_model(_make_model(v=20.0, ly0=-1.80, ry0=1.80, a_near=0.0, a_far=2.4))
    for _ in range(40):
      shaper.update(True, 20.0, 0.0, 0.0, _make_cs(), False, dt=DT_CTRL)
    assert shaper.mode == "pre_entry"
    assert shaper.target_offset_y < -0.10
    assert shaper.delta_lat_accel < 0.0

    # Left blind spot blocks shifting left (outside of right curve).
    shaper_bsm = CornerApexShaper(enabled=True)
    shaper_bsm.update_model(_make_model(v=20.0, ly0=-1.80, ry0=1.80, a_near=0.0, a_far=2.4))
    for _ in range(40):
      shaper_bsm.update(True, 20.0, 0.0, 0.0, _make_cs(left_blindspot=True), False, dt=DT_CTRL)
    assert shaper_bsm.target_offset_y >= -1e-6

  def test_early_entry_delay_resists_premature_turn_in_without_reversing(self) -> None:
    shaper = CornerApexShaper(enabled=True)
    v = 20.0
    # Near lane is straight (lane_k=0) while model commands premature 1.8 m/s^2 right turn.
    shaper.update_model(_make_model(v=v, ly0=-1.75, ry0=1.75, a_near=1.5, a_far=2.2, lane_k=0.0))
    a_mdl = 1.8
    k_mdl = a_mdl / (v * v)
    for _ in range(60):
      shaper.update(True, v, 0.0, k_mdl, _make_cs(), False, dt=DT_CTRL)
    assert shaper.mode == "early_entry_delay"
    assert shaper.delta_lat_accel < -0.15
    assert abs(shaper.delta_lat_accel) <= OUTWARD_RELIEF_MAX_MDL_FRAC * a_mdl + 1e-6
    assert abs(shaper.delta_lat_accel) <= MAX_DELTA_LAT_ACCEL + 1e-6

  def test_plan_cut_guard_and_bsm_inhibit(self) -> None:
    shaper = CornerApexShaper(enabled=True)
    v = 20.0
    # Model path dives 0.55 m right (inside) of lane center during a right turn.
    lane_k = 1.5 / (v * v)
    shaper.update_model(_make_model(v=v, ly0=-1.75, ry0=1.75, a_near=1.5, a_far=1.5, lane_k=lane_k, plan_cut_y=0.55))
    for _ in range(60):
      shaper.update(True, v, lane_k, lane_k, _make_cs(), False, dt=DT_CTRL)
    assert shaper.mode == "plan_cut_guard"
    assert shaper.delta_lat_accel < -0.15

    # Outside (left) blind spot inhibits outward relief.
    shaper_bsm = CornerApexShaper(enabled=True)
    shaper_bsm.update_model(_make_model(v=v, ly0=-1.75, ry0=1.75, a_near=1.5, a_far=1.5, lane_k=lane_k, plan_cut_y=0.55))
    for _ in range(60):
      shaper_bsm.update(True, v, lane_k, lane_k, _make_cs(left_blindspot=True), False, dt=DT_CTRL)
    assert shaper_bsm.mode != "plan_cut_guard"
    assert shaper_bsm.delta_lat_accel >= -1e-6

  def test_outside_guard_assists_inward_when_washing_wide(self) -> None:
    shaper = CornerApexShaper(enabled=True)
    v = 20.0
    k_turn = 2.1 / (v * v)
    # Right turn (a_cur > 0), ego washed left toward outside line (ly0=-1.02, ry0=2.48 -> outside clearance 1.02 m).
    shaper.update_model(_make_model(v=v, ly0=-1.02, ry0=2.48, a_near=2.1, a_far=2.1, lane_k=k_turn))
    for _ in range(60):
      shaper.update(True, v, k_turn, k_turn, _make_cs(), False, dt=DT_CTRL)
    assert shaper.mode == "outside_guard"
    assert shaper.delta_lat_accel > 0.10

  def test_inside_guard_single_line_fallback_and_tight_lane(self) -> None:
    shaper = CornerApexShaper(enabled=True)
    v = 18.0
    k_turn = 1.6 / (v * v)
    # First seed filtered lane width on a tight 2.75 m road with both lines confident.
    shaper.update_model(_make_model(v=v, ly0=-1.375, ry0=1.375, lp=0.9, rp=0.9, a_near=1.6, a_far=1.6, lane_k=k_turn))
    # Then drop outside (left) line confidence while cutting inside right line (ry0=1.08 m).
    shaper.update_model(_make_model(v=v, ly0=-2.00, ry0=1.08, lp=0.1, rp=0.9, a_near=1.6, a_far=1.6, lane_k=k_turn))
    for _ in range(60):
      shaper.update(True, v, k_turn, k_turn, _make_cs(), False, dt=DT_CTRL)
    assert shaper.mode == "inside_guard"
    assert shaper.delta_lat_accel < -0.10
    assert math.isfinite(shaper.delta_curvature)
