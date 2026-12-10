"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math
import time

import openpilot.cereal.messaging as messaging
from openpilot.cereal import log, custom

from opendbc.car import structs
from openpilot.common.params import Params
from openpilot.common.swaglog import cloudlog
from openpilot.sunnypilot import PARAMS_UPDATE_PERIOD
from openpilot.sunnypilot.livedelay.helpers import get_lat_delay
from openpilot.sunnypilot.modeld_v2.modeld_base import ModelStateBase
from openpilot.sunnypilot.selfdrive.controls.lib.blinker_pause_lateral import BlinkerPauseLateral
from openpilot.sunnypilot.selfdrive.controls.lib.latcontrol_torque_v0 import LatControlTorque as LatControlTorqueV0
from openpilot.sunnypilot.selfdrive.controls.lib.pidd import LatControlPidd, pidd_selected

PATH_CURVATURE_LOOKAHEAD_M = 15.0
PATH_CURVATURE_MIN_SPEED = 1.0  # m/s


def path_curvature_at_distance(model_v2, target_dist: float = PATH_CURVATURE_LOOKAHEAD_M) -> float:
  vx = model_v2.velocity.x
  n = len(vx)
  if n < 2 or vx[0] < PATH_CURVATURE_MIN_SPEED:
    return 0.0

  px = model_v2.position.x
  py = model_v2.position.y
  oz = model_v2.orientationRate.z
  if len(px) < n or len(py) < n or len(oz) < n:
    return 0.0

  dist = 0.0
  prev_x = px[0]
  prev_y = py[0]
  for i in range(1, n):
    cx = px[i]
    cy = py[i]
    seg = math.hypot(cx - prev_x, cy - prev_y)
    next_dist = dist + seg
    if next_dist >= target_dist:
      alpha = (target_dist - dist) / seg if seg > 1e-6 else 0.0
      v0 = vx[i - 1]
      v1 = vx[i]
      k0 = oz[i - 1] / (v0 if v0 > PATH_CURVATURE_MIN_SPEED else PATH_CURVATURE_MIN_SPEED)
      k1 = oz[i] / (v1 if v1 > PATH_CURVATURE_MIN_SPEED else PATH_CURVATURE_MIN_SPEED)
      return k0 + alpha * (k1 - k0)
    dist = next_dist
    prev_x = cx
    prev_y = cy

  v_last = vx[n - 1]
  return oz[n - 1] / (v_last if v_last > PATH_CURVATURE_MIN_SPEED else PATH_CURVATURE_MIN_SPEED)


class ControlsExt(ModelStateBase):
  def __init__(self, CP: structs.CarParams, params: Params):
    ModelStateBase.__init__(self)
    self.CP = CP
    self.params = params
    self._param_update_time: float = 0.0
    self.blinker_pause_lateral = BlinkerPauseLateral()
    self.lat_active = False
    self._lead_frame = -1
    self._leads: tuple[dict, dict] = ({}, {})
    self._model_frame = -1
    self._path_curvature: float = 0.0

    cloudlog.info("controlsd_ext is waiting for CarParamsSP")
    self.CP_SP = messaging.log_from_bytes(params.get("CarParamsSP", block=True), custom.CarParamsSP)
    cloudlog.info("controlsd_ext got CarParamsSP")
    self.pidd: LatControlPidd | None = None

    self.sm_services_ext = ['radarState', 'selfdriveStateSP']
    self.pm_services_ext = ['carControlSP']

  def initialize_lateral_control(self, lac, CI, dt):
    if pidd_selected(self.CP):
      self.pidd = LatControlPidd(self.CP, self.CP_SP, CI, dt)
      return self.pidd

    if self.CP.lateralTuning.which() == 'torque' and self.params.get("TorqueControlTune") == 0.0:
      return LatControlTorqueV0(self.CP, self.CP_SP, CI, dt)
    return lac

  def get_params_sp(self, sm: messaging.SubMaster) -> None:
    if time.monotonic() - self._param_update_time > PARAMS_UPDATE_PERIOD:
      self.blinker_pause_lateral.get_params()

      if self.CP.lateralTuning.which() == 'torque':
        self.lat_delay = get_lat_delay(self.params, sm["lateralDelay"].lateralDelay)

      self._param_update_time = time.monotonic()

  def get_lat_active(self, sm: messaging.SubMaster) -> bool:
    self.lat_active = self._get_lat_active(sm)
    return self.lat_active

  def _get_lat_active(self, sm: messaging.SubMaster) -> bool:
    if self.blinker_pause_lateral.update(sm['carState']):
      return False

    ss_sp = sm['selfdriveStateSP']
    if ss_sp.mads.available:
      return bool(ss_sp.mads.active)

    # MADS not available, use stock state to engage
    return bool(sm['selfdriveState'].active)

  @staticmethod
  def get_lead_data(src: log.RadarState.LeadData) -> dict:
    return {
      'dRel': src.dRel,
      'yRel': src.yRel,
      'vRel': src.vRel,
      'aRel': src.deprecated.aRel,
      'vLead': src.vLead,
      'dPath': src.deprecated.dPath,
      'vLat': src.deprecated.vLat,
      'vLeadK': src.vLeadK,
      'aLeadK': src.aLeadK,
      'fcw': src.deprecated.fcw,
      'status': src.present,
      'aLeadTau': src.aLeadTau,
      'modelProb': src.modelProb,
      'radar': src.radar,
      'radarTrackId': src.radarTrackId,
    }

  def state_control_ext(self, sm: messaging.SubMaster) -> custom.CarControlSP:
    if sm.recv_frame['radarState'] != self._lead_frame:
      self._lead_frame = sm.recv_frame['radarState']
      self._leads = (self.get_lead_data(sm['radarState'].leadOne), self.get_lead_data(sm['radarState'].leadTwo))

    # MADS state
    mads_src = sm['selfdriveStateSP'].mads
    mads = {
      'state': mads_src.state,
      'enabled': mads_src.enabled,
      'active': mads_src.active,
      'available': mads_src.available,
    }

    # ICBM state
    icbm_src = sm['selfdriveStateSP'].intelligentCruiseButtonManagement
    icbm = {
      'state': icbm_src.state,
      'sendButton': icbm_src.sendButton,
      'vTarget': icbm_src.vTarget,
    }

    if sm.recv_frame['modelV2'] != self._model_frame:
      self._model_frame = sm.recv_frame['modelV2']
      self._path_curvature = path_curvature_at_distance(sm['modelV2'])

    return custom.CarControlSP.new_message(leadOne=self._leads[0], leadTwo=self._leads[1], mads=mads,
                                           intelligentCruiseButtonManagement=icbm, pathCurvature=self._path_curvature)

  @staticmethod
  def publish_ext(CC_SP: custom.CarControlSP, sm: messaging.SubMaster, pm: messaging.PubMaster) -> None:
    cc_sp_send = messaging.new_message('carControlSP')
    cc_sp_send.valid = sm['carState'].canValid
    cc_sp_send.carControlSP = CC_SP

    pm.send('carControlSP', cc_sp_send)

  def update_pidd_torque_params(self, sm: messaging.SubMaster) -> None:
    torque_params = sm['lateralTorqueParameters']
    if self.pidd is not None and sm.all_checks(['lateralTorqueParameters']) and torque_params.useParams:
      self.pidd.update_torque_parameters(torque_params.latAccelFactorFiltered, torque_params.latAccelOffsetFiltered,
                                         torque_params.frictionCoefficientFiltered)

  def run_ext(self, sm: messaging.SubMaster, pm: messaging.PubMaster) -> None:
    self.update_pidd_torque_params(sm)
    CC_SP = self.state_control_ext(sm)
    self.publish_ext(CC_SP, sm, pm)
