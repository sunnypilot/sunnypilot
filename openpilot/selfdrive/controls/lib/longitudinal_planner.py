#!/usr/bin/env python3
import math
import numpy as np

import openpilot.cereal.messaging as messaging
from opendbc.car.interfaces import ACCEL_MIN, ACCEL_MAX
from openpilot.common.constants import CV
from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.common.realtime import DT_MDL
from openpilot.selfdrive.modeld.constants import ModelConstants
from openpilot.selfdrive.controls.lib.accel_boost import AccelBoost
from openpilot.selfdrive.controls.lib.curve_speed import CurveSpeed
from openpilot.selfdrive.controls.lib.longcontrol import LongCtrlState
from openpilot.selfdrive.controls.lib.longitudinal_mpc_lib.long_mpc import LongitudinalMpc, LongitudinalPlanSource
from openpilot.selfdrive.controls.lib.longitudinal_mpc_lib.long_mpc import T_IDXS as T_IDXS_MPC
from openpilot.selfdrive.controls.lib.drive_helpers import CONTROL_N, get_accel_from_plan, should_stop
from openpilot.selfdrive.car.cruise import V_CRUISE_MAX, V_CRUISE_UNSET
from openpilot.common.swaglog import cloudlog

from openpilot.sunnypilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlannerSP
from openpilot.sunnypilot.selfdrive.controls.lib.soft_stop import SoftStop

J_CRUISE_VALS = [1.6, 1.2, 0.8, 0.6]
J_CRUISE_BP = [0., 10.0, 25., 40.]
A_CRUISE_MIN = -0.5
A_FORCE_DECEL_MIN = -1.2  # unresponsive driver, soft disable
MAX_TARGET_RISE_JERK = 2.0
UNCONFIRMED_RISE_JERK = 10.0
UNCONFIRMED_CHANGE_WEIGHT = 0.4
URGENT_TIME_TO_COLLISION = 3.0
URGENT_IGNORE_FRAMES = 2
URGENT_CONFIRM_FRAMES = 6
URGENT_FORGET_PER_FRAME = 0.1
RELEASE_SMOOTH_SECONDS = 0.3
MAX_RELEASE_LAG = 0.5
SMOOTH_MIN_SPEED = 3.0
HANDOFF_ROUNDING_SPEEDS = [3.0, 10.0]
HANDOFF_ROUNDING_WIDTHS = [0.0, 0.6]
CONTROL_N_T_IDX = ModelConstants.T_IDXS[:CONTROL_N]
LAUNCH_JERK_SPEEDS = [1.0, 3.0]
LAUNCH_JERK_LIMITS = [1.2, 5.0]


def get_cruise_accel(v_cruise, v_ego, a_cruise_prev, a_target_prev, dt, a_min=A_CRUISE_MIN):
  target_accel = np.clip(v_cruise - v_ego, a_min, ACCEL_MAX)
  j_cruise = np.interp(v_ego, J_CRUISE_BP, J_CRUISE_VALS)
  target_accel = float(np.clip(target_accel, min(a_cruise_prev, a_target_prev) - j_cruise * dt, a_cruise_prev + j_cruise * dt))

  return target_accel


def limit_launch_accel(a_target, a_target_prev, v_ego, dt):
  launch_jerk = np.interp(v_ego, LAUNCH_JERK_SPEEDS, LAUNCH_JERK_LIMITS)
  return float(min(a_target, max(a_target_prev, 0.0) + launch_jerk * dt))


def limit_target_rise(a_target, a_target_previous, rise_jerk, dt):
  return min(a_target, a_target_previous + rise_jerk * dt)


def smooth_release(a_target, a_target_previous, dt):
  rise = np.clip(a_target - a_target_previous, 0.0, MAX_RELEASE_LAG)
  return float(a_target - rise * np.exp(-dt / RELEASE_SMOOTH_SECONDS))


def round_handoff(a_target_mpc, a_target_model, v_ego):
  width = np.interp(v_ego, HANDOFF_ROUNDING_SPEEDS, HANDOFF_ROUNDING_WIDTHS)
  overlap = max(width - abs(a_target_mpc - a_target_model), 0.0)
  return min(a_target_mpc, a_target_model) - (overlap**2 / (4 * width) if overlap else 0.0)


def needs_urgent_braking(lead, a_target):
  closing_speed = -lead.vRel
  return lead.present and lead.dRel < URGENT_TIME_TO_COLLISION * closing_speed and closing_speed**2 > -2 * a_target * lead.dRel


class LongitudinalPlanner(LongitudinalPlannerSP):
  def __init__(self, CP, CP_SP, init_v=0.0, init_a=0.0, dt=DT_MDL):
    self.CP = CP
    self.mpc = LongitudinalMpc(dt=dt)
    LongitudinalPlannerSP.__init__(self, self.CP, CP_SP, self.mpc)
    self.fcw = False
    self.dt = dt
    self.accel_boost = AccelBoost()
    self.curve_speed = CurveSpeed(dt)
    self.soft_stop = SoftStop()

    self.v_desired_filter = FirstOrderFilter(init_v, 2.0, self.dt)
    self.a_cruise = init_a
    self.model_a_target = init_a
    self.urgent_frames = 0.0
    self.urgent_confirmed = False
    self.output_a_target = init_a
    self.output_should_stop = False

    self.v_desired_trajectory = np.zeros(CONTROL_N)
    self.a_desired_trajectory = np.zeros(CONTROL_N)
    self.j_desired_trajectory = np.zeros(CONTROL_N)

  def update(self, sm):
    LongitudinalPlannerSP.update(self, sm)

    v_ego = sm['carState'].vEgo
    personality = sm['selfdriveState'].personality
    v_cruise_kph = min(sm['carState'].vCruise, V_CRUISE_MAX)
    v_cruise = v_cruise_kph * CV.KPH_TO_MS
    a_cruise_min = A_CRUISE_MIN
    if sm['controlsState'].forceDecel:
      v_cruise = 0.0
      a_cruise_min = A_FORCE_DECEL_MIN

    long_control_off = sm['controlsState'].longControlState == LongCtrlState.off

    # Reset current state when not engaged, or user is controlling the speed
    reset_state = long_control_off if self.CP.openpilotLongitudinalControl else not sm['selfdriveState'].enabled
    # PCM cruise speed may be updated a few cycles later, check if initialized
    v_cruise_initialized = sm['carState'].vCruise != V_CRUISE_UNSET
    reset_state = reset_state or not v_cruise_initialized

    if reset_state:
      self.v_desired_filter.x = v_ego
      self.output_a_target = np.clip(sm['carState'].aEgo, ACCEL_MIN, ACCEL_MAX)
      self.a_cruise = self.output_a_target
      self.accel_boost.reset()
      self.curve_speed.reset()
      self.urgent_frames = 0.0
      self.urgent_confirmed = False

    # Prevent divergence, smooth in current v_ego
    self.v_desired_filter.x = max(0.0, self.v_desired_filter.update(v_ego))

    # No change cost when user is controlling the speed or when standstill, less the longer a close lead needs more braking now
    urgent_braking = needs_urgent_braking(sm['radarState'].leadOne, self.output_a_target)
    urgency = max(self.urgent_frames - URGENT_IGNORE_FRAMES, 0.0) / (URGENT_CONFIRM_FRAMES - URGENT_IGNORE_FRAMES)
    if urgent_braking:
      self.urgent_frames = min(self.urgent_frames + 1, URGENT_CONFIRM_FRAMES)
    else:
      self.urgent_frames = max(self.urgent_frames - URGENT_FORGET_PER_FRAME, 0.0)
    self.urgent_confirmed = self.urgent_frames == URGENT_CONFIRM_FRAMES or (self.urgent_confirmed and self.urgent_frames > 0)
    free_release = self.urgent_frames > 0 and not (urgent_braking or self.urgent_confirmed)
    accel_change_weight = 0.0 if reset_state or sm['carState'].standstill else (1 - urgency)**3
    if free_release:
      accel_change_weight = min(accel_change_weight, UNCONFIRMED_CHANGE_WEIGHT)

    # Get new v_cruise and a_target from Smart Cruise Control and Speed Limit Assist
    prev_output_a_target = self.output_a_target  # the cruise law's lower bound, before update_targets reseeds it
    v_cruise, self.output_a_target = LongitudinalPlannerSP.update_targets(self, sm, self.v_desired_filter.x, self.output_a_target, v_cruise)

    self.mpc.set_weights(accel_change_weight, personality=personality)
    if self.CP.openpilotLongitudinalControl:
      self.mpc.set_cur_state(self.v_desired_filter.x, self.output_a_target)
      self.mpc.update(sm['modelV2'], sm['radarState'], personality=personality)
    else:
      self.mpc.set_cur_state(v_ego, sm['carState'].aEgo)
      self.mpc.update(None, sm['radarState'], personality=personality)

    self.v_desired_trajectory = np.interp(CONTROL_N_T_IDX, T_IDXS_MPC, self.mpc.v_solution)
    self.a_desired_trajectory = np.interp(CONTROL_N_T_IDX, T_IDXS_MPC, self.mpc.a_solution)
    self.j_desired_trajectory = np.interp(CONTROL_N_T_IDX, T_IDXS_MPC[:-1], self.mpc.j_solution)

    # TODO counter is only needed because radar is glitchy, remove once radar is gone
    self.fcw = self.mpc.crash_cnt > 2 and not sm['carState'].standstill
    if self.fcw:
      cloudlog.info("FCW triggered")

    # Save starting point for next iteration
    a_prev = self.output_a_target

    action_t =  self.CP.longitudinalActuatorDelay + DT_MDL
    output_a_target_mpc = get_accel_from_plan(self.v_desired_trajectory, self.a_desired_trajectory, CONTROL_N_T_IDX,
                                              action_t=action_t)
    output_should_stop_mpc = should_stop(v_ego, output_a_target_mpc)
    curve_offset = self.curve_speed.update(sm['modelV2'], sm['vehicleParameters'].roll)
    output_a_target_e2e = sm['modelV2'].action.desiredAcceleration + curve_offset
    output_should_stop_e2e = sm['modelV2'].action.shouldStop

    self.a_cruise = get_cruise_accel(v_cruise, self.v_desired_filter.x, self.a_cruise, prev_output_a_target, self.dt, a_cruise_min)
    cruise_should_stop = should_stop(v_ego, self.a_cruise)

    output_a_target_e2e = self.accel_boost.update(sm, output_a_target_e2e, curve_offset)
    smooth = v_ego > SMOOTH_MIN_SPEED and not (reset_state or urgent_braking)
    if smooth:
      output_a_target_e2e = smooth_release(output_a_target_e2e, self.model_a_target, self.dt)
    self.model_a_target = output_a_target_e2e if math.isfinite(output_a_target_e2e) else prev_output_a_target
    has_lead = sm['radarState'].leadOne.present or sm['radarState'].leadTwo.present
    orientation = sm['carControl'].orientationNED
    pitch = orientation[1] if len(orientation) == 3 else 0.0
    output_a_target_e2e = self.soft_stop.update(output_a_target_e2e, v_ego, has_lead, pitch)

    candidates = [(output_a_target_mpc, self.mpc.source, output_should_stop_mpc),
                  (self.a_cruise, LongitudinalPlanSource.cruise, cruise_should_stop),
                  (output_a_target_e2e, LongitudinalPlanSource.e2e, output_should_stop_e2e)]

    output_a_target, self.mpc.source, _ = min(candidates, key=lambda c: c[0])
    output_a_target = min(output_a_target, round_handoff(output_a_target_mpc, output_a_target_e2e, v_ego))
    if smooth and not free_release:
      output_a_target = smooth_release(output_a_target, prev_output_a_target, self.dt)
    self.output_should_stop = any(should_stop for _, _, should_stop in candidates)
    output_a_target = limit_launch_accel(output_a_target, prev_output_a_target, v_ego, self.dt)
    if not reset_state:
      rise_jerk = UNCONFIRMED_RISE_JERK if free_release else MAX_TARGET_RISE_JERK
      output_a_target = limit_target_rise(output_a_target, prev_output_a_target, rise_jerk, self.dt)
    self.output_a_target = np.clip(output_a_target, ACCEL_MIN, ACCEL_MAX)

    self.v_desired_filter.x = self.v_desired_filter.x + self.dt * (self.output_a_target + a_prev) / 2.0

  def publish(self, sm, pm):
    plan_send = messaging.new_message('longitudinalPlan')

    plan_send.valid = sm.all_checks()

    longitudinalPlan = plan_send.longitudinalPlan
    longitudinalPlan.modelMonoTime = sm.logMonoTime['modelV2']
    longitudinalPlan.processingDelay = (plan_send.logMonoTime - sm.logMonoTime['modelV2']) / 1e9
    longitudinalPlan.solverExecutionTime = self.mpc.solve_time

    longitudinalPlan.speeds = self.v_desired_trajectory.tolist()
    longitudinalPlan.accels = self.a_desired_trajectory.tolist()
    longitudinalPlan.jerks = self.j_desired_trajectory.tolist()

    longitudinalPlan.hasLead = sm['radarState'].leadOne.present or sm['radarState'].leadTwo.present
    longitudinalPlan.longitudinalPlanSource = self.mpc.source
    longitudinalPlan.fcw = self.fcw

    longitudinalPlan.aTarget = float(self.output_a_target)
    longitudinalPlan.shouldStop = bool(self.output_should_stop)
    longitudinalPlan.allowBrake = True

    pm.send('longitudinalPlan', plan_send)

    self.publish_longitudinal_plan_sp(sm, pm)
