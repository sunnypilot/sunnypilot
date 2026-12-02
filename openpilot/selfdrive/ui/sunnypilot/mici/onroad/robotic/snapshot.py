"""UI adapter that turns openpilot messages into the engine's DrivingSnapshot."""
from dataclasses import dataclass

from opendbc.car.structs import car
from openpilot.cereal import log
from openpilot.selfdrive.ui.mici.onroad.alert_renderer import Alert
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.music_analyzer import MusicState
from openpilot.selfdrive.ui.ui_state import UIStatus

EventName = log.OnroadEvent.EventName
GearShifter = car.CarState.GearShifter

SET_SPEED_NA = 255


@dataclass
class DrivingSnapshot:
  """Pure-data snapshot of driving signals for deterministic mood evaluation & testing."""
  started: bool = True
  engaged: bool = False
  status: UIStatus = UIStatus.DISENGAGED
  v_ego: float = 0.0
  a_ego: float = 0.0
  standstill: bool = False
  reverse: bool = False
  steering_angle_deg: float = 0.0
  yaw_rate: float = 0.0
  pitch_rad: float = 0.0
  pitch_rate: float = 0.0
  curvature: float = 0.0
  set_speed_kph: float = SET_SPEED_NA
  is_metric: bool = False
  left_blinker: bool = False
  right_blinker: bool = False
  left_blindspot: bool = False
  right_blindspot: bool = False
  blind_spot_enabled: bool = True
  pre_lane_change_left: bool = False
  pre_lane_change_right: bool = False
  lane_change: bool = False
  lane_change_blocked: bool = False
  dm_alert_level: int = 0
  alert: Alert | None = None
  music: MusicState | None = None


class _GyroBiasEstimator:
  """Tracks the stationary yaw-gyro bias so a DC offset is not read as a permanent corner."""

  def __init__(self):
    self.bias = 0.0
    self._seeded = False

  def correct(self, yaw_rate: float, v_ego: float, dt: float) -> float:
    if v_ego < 0.5:
      if not self._seeded:
        self.bias = yaw_rate
        self._seeded = True
      elif dt > 0.0:
        self.bias += (yaw_rate - self.bias) * min(1.0, dt / 2.0)
    return yaw_rate - self.bias


_GYRO_BIAS = _GyroBiasEstimator()


def snapshot_from_ui_state(ui_state, alert: Alert | None) -> DrivingSnapshot:
  """Build a DrivingSnapshot safely from ui_state.sm."""
  sm = ui_state.sm
  cs = sm["carState"]
  controls = sm["controlsState"]
  dm = sm["driverMonitoringState"]
  events = sm["onroadEvents"]

  v_cruise_cluster = cs.vCruiseCluster
  set_speed_kph = controls.deprecated.vCruise if v_cruise_cluster == 0.0 else v_cruise_cluster

  pre_left = any(e.name == EventName.preLaneChangeLeft for e in events)
  pre_right = any(e.name == EventName.preLaneChangeRight for e in events)
  lane_change = any(e.name == EventName.laneChange for e in events)
  lane_blocked = any(e.name == EventName.laneChangeBlocked for e in events)

  v_ego_cluster = cs.vEgoCluster
  v_ego = v_ego_cluster if v_ego_cluster != 0.0 else cs.vEgo

  yaw_rate = 0.0
  pitch_rad = 0.0
  pitch_rate = 0.0
  if sm.valid.get("modelV2"):
    mv2 = sm["modelV2"]
    if len(mv2.orientation.y) > 0:
      pitch_rad = float(mv2.orientation.y[0])
    if len(mv2.orientationRate.y) > 0 and len(mv2.orientationRate.z) > 0:
      pitch_rate = float(mv2.orientationRate.y[0])
      yaw_rate = float(mv2.orientationRate.z[0])
  if sm.valid.get("gyroscope"):
    gyro_msg = sm["gyroscope"]
    gyro_which = gyro_msg.which()
    gv = gyro_msg.gyroUncalibrated.v if gyro_which == "gyroUncalibrated" else (gyro_msg.gyro.v if gyro_which == "gyro" else ())
    if len(gv) >= 3:
      pitch_rate = 0.5 * pitch_rate + 0.5 * float(gv[1]) if pitch_rate != 0.0 else float(gv[1])
      yaw_rate = 0.5 * yaw_rate + 0.5 * float(gv[2]) if yaw_rate != 0.0 else float(gv[2])

  yaw_rate = _GYRO_BIAS.correct(yaw_rate, max(0.0, float(v_ego)), 1.0 / 60.0)

  return DrivingSnapshot(
    started=ui_state.started,
    engaged=ui_state.engaged,
    status=ui_state.status,
    v_ego=max(0.0, float(v_ego)),
    a_ego=float(cs.aEgo),
    standstill=bool(cs.standstill),
    reverse=cs.gearShifter == GearShifter.reverse,
    steering_angle_deg=float(cs.steeringAngleDeg),
    yaw_rate=yaw_rate,
    pitch_rad=pitch_rad,
    pitch_rate=pitch_rate,
    curvature=float(controls.curvature) if sm.valid.get("controlsState") else 0.0,
    set_speed_kph=float(set_speed_kph),
    is_metric=bool(ui_state.is_metric),
    left_blinker=bool(cs.leftBlinker),
    right_blinker=bool(cs.rightBlinker),
    left_blindspot=bool(cs.leftBlindspot),
    right_blindspot=bool(cs.rightBlindspot),
    blind_spot_enabled=bool(getattr(ui_state, "blindspot", True)),
    pre_lane_change_left=pre_left,
    pre_lane_change_right=pre_right,
    lane_change=lane_change,
    lane_change_blocked=lane_blocked,
    dm_alert_level=int(dm.alertLevel.raw) if sm.valid["driverMonitoringState"] else 0,
    alert=alert,
  )
