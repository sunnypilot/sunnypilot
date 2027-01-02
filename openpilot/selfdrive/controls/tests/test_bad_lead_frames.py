import math

from opendbc.car.car_helpers import interfaces
from opendbc.car.honda.values import CAR as HONDA
from openpilot.cereal import messaging
from openpilot.common.gps import get_gps_location_service
from openpilot.common.parameterized import parameterized
from openpilot.common.params import Params
from openpilot.common.realtime import DT_MDL
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.controls.lib.longcontrol import LongCtrlState
from openpilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlanner
from openpilot.selfdrive.modeld.constants import ModelConstants


class Messages(dict):
  logMonoTime = {"modelV2": 0}
  updated = {"modelV2": True, "liveMapDataSP": False}

  def __init__(self, services):
    super().__init__({service: getattr(messaging.new_message(service), service) for service in services})
    self.valid = self.alive = dict.fromkeys(services, True)
    self.recv_frame = dict.fromkeys(services, 1)
    self.frame = 1


class TestBadLeadFrames(OpenpilotTestCase):
  def setUp(self):
    super().setUp()
    car = HONDA.HONDA_CIVIC
    self.car_params = interfaces[car].get_non_essential_params(car)
    self.car_params_sp = interfaces[car].get_non_essential_params_sp(self.car_params, car)
    self.car_params.openpilotLongitudinalControl = True
    self.planner = LongitudinalPlanner(self.car_params, self.car_params_sp, init_v=20.0)
    self.messages = Messages(["carControl", "carState", "controlsState", "radarState", "modelV2", "selfdriveState", "vehicleParameters",
                              "liveMapDataSP", "carStateSP", "selfdriveStateSP", get_gps_location_service(Params())])
    self.messages["carState"].vEgo = 20.0
    self.messages["carState"].vCruise = 72.0
    self.messages["controlsState"].longControlState = LongCtrlState.pid
    self.messages["selfdriveState"].enabled = True
    model = self.messages["modelV2"]
    model.position.x, model.position.t = [0.0, 220.0], [0.0, 10.0]
    model.velocity.x = [20.0] * ModelConstants.IDX_N
    model.orientationRate.z = [0.0] * ModelConstants.IDX_N
    model.leadsV3 = [{"a": [0.0] * 6}] * 3

  def drive(self, frames, model_accel=0.0, stopped_lead=False):
    self.messages["radarState"].leadOne = {"present": stopped_lead, "dRel": 40.0, "vRel": -20.0, "aLeadTau": 1.5, "modelProb": 0.95}
    self.messages["modelV2"].action.desiredAcceleration = model_accel
    targets = []
    for _ in range(frames):
      self.planner.update(self.messages)
      targets.append(float(self.planner.output_a_target))
    return targets

  @parameterized.expand([(1, 0.2), (2, 1.0), (3, 1.4), (5, 1.8)])
  def test_false_lead_is_released(self, bad_frames, max_speed_lost):
    self.drive(40)
    targets = self.drive(bad_frames, stopped_lead=True) + self.drive(40)
    speed_lost = -sum(targets) * DT_MDL
    assert speed_lost < max_speed_lost

  def test_real_lead_reaches_full_braking(self):
    self.drive(40)
    assert min(self.drive(8, stopped_lead=True)) < -3.4

  def test_invalid_model_accel_is_forgotten(self):
    self.drive(40)
    self.drive(1, model_accel=math.nan)
    assert self.drive(20, model_accel=-2.0)[-1] < -1.5
