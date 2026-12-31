from typing import NamedTuple

from opendbc.can.dbc import SignalType
from opendbc.can.parser import CANParser
from opendbc.car import structs, Bus
from opendbc.car.hyundai.hyundaicanfd import CanBus
from opendbc.car.hyundai.values import CAR, DBC, HyundaiFlags

from opendbc.sunnypilot.car.hyundai.escc import EsccRadarInterfaceBase
from opendbc.sunnypilot.car.hyundai.values import HyundaiFlagsSP

Ecu = structs.CarParams.Ecu


class RadarTracks(NamedTuple):
  dbc: str
  start_addr: int
  msg_count: int
  msg_size: int
  slots: tuple[str, ...]  # tracks per message
  state: str
  valid_states: tuple[int, ...]  # measured, coasted


RADAR_TRACKS_210 = RadarTracks("hyundai_radar_210_21f_generated", 0x210, 16, 32, ("1_", "2_"), "STATE_ALT", (2, 3))
RADAR_TRACKS_3A5 = RadarTracks("hyundai_radar_3a5_3c4_generated", 0x3A5, 32, 24, ("",), "STATE", (3, 4))

# family and LAT_DIST sign checked against the camera's lead on a route
RADAR_TRACKS_PLATFORMS = {
  CAR.HYUNDAI_TUCSON_4TH_GEN,
  CAR.HYUNDAI_SANTA_CRUZ_1ST_GEN,
  CAR.KIA_SPORTAGE_5TH_GEN,
  CAR.KIA_EV6,
  CAR.GENESIS_GV60_EV_1ST_GEN,
  CAR.HYUNDAI_IONIQ_5,
  CAR.KIA_CARNIVAL_4TH_GEN,
  CAR.KIA_K4_2025,
  CAR.HYUNDAI_KONA_2ND_GEN,
  CAR.HYUNDAI_SONATA_2024,
  CAR.HYUNDAI_IONIQ_6,
  CAR.KIA_K5_2025,
  CAR.KIA_NIRO_EV_2ND_GEN,
  CAR.KIA_NIRO_HEV_2ND_GEN,
  CAR.KIA_SORENTO_2024,
}

RADAR_TRACKS_LKA_STEERING_PLATFORMS = {
  CAR.GENESIS_GV80_2025,
  CAR.HYUNDAI_IONIQ_5,
  CAR.HYUNDAI_IONIQ_5_PE,
}


def radar_track_addrs(tracks: RadarTracks) -> range:
  return range(tracks.start_addr, tracks.start_addr + tracks.msg_count)


def has_radar_tracks(fingerprint: dict[int, int], tracks: RadarTracks) -> bool:
  return all(fingerprint.get(addr) == tracks.msg_size for addr in radar_track_addrs(tracks))


def get_radar_tracks_flags(candidate: str, platforms: set[CAR], fingerprint: dict[int, int], car_fw) -> int:
  if candidate not in platforms or not radar_lat_sign(car_fw):
    return 0
  if has_radar_tracks(fingerprint, RADAR_TRACKS_210):
    return HyundaiFlagsSP.RADAR_TRACKS.value
  if has_radar_tracks(fingerprint, RADAR_TRACKS_3A5):
    return HyundaiFlagsSP.RADAR_TRACKS.value | HyundaiFlagsSP.RADAR_TRACKS_3A5.value
  return 0


def radar_lat_sign(car_fw) -> float:
  # LAT_DIST direction is per radar: "NX4__ ..." radars are positive right, "CV1_ RDR ..." radars positive left
  for fw in car_fw:
    if fw.ecu != Ecu.fwdRadar or not fw.fwVersion.startswith(b"\xf1\x00"):
      continue
    tokens = fw.fwVersion[2:].split()
    if len(tokens) > 1 and tokens[1] == b"RDR":
      return 1.0
    if tokens and tokens[0].endswith(b"__"):
      return -1.0
  return 0.0


def _decode_only(cp: CANParser, signals: tuple[str, ...]) -> CANParser:
  # ~0.7 ms device per radar update without this; the wide CAN FD frames carry signals we never read
  for state in cp.message_states.values():
    state.signals = [s for s in state.signals if s.name in signals or s.type != SignalType.DEFAULT]
  return cp


class RadarInterfaceExt(EsccRadarInterfaceBase):
  msg_src: str
  trigger_msg: int
  rcp: CANParser | None
  pts: dict[int, structs.RadarData.RadarPoint]

  def __init__(self, CP: structs.CarParams, CP_SP: structs.CarParamsSP):
    EsccRadarInterfaceBase.__init__(self, CP, CP_SP)
    self.CP = CP
    self.CP_SP = CP_SP

    self.track_id = 0
    self.lat_sign = radar_lat_sign(CP.carFw)
    self.tracks = None
    if CP_SP.flags & HyundaiFlagsSP.RADAR_TRACKS and self.lat_sign:
      self.tracks = RADAR_TRACKS_3A5 if CP_SP.flags & HyundaiFlagsSP.RADAR_TRACKS_3A5 else RADAR_TRACKS_210

  @property
  def use_radar_interface_ext(self) -> bool:
    return self.use_escc or self.tracks is not None or self.CP.flags & (HyundaiFlags.CAMERA_SCC | HyundaiFlags.CANFD_CAMERA_SCC)

  def get_msg_src(self) -> str:
    if self.use_escc:
      return "ESCC"
    return "SCC_CONTROL" if self.CP.flags & HyundaiFlags.CANFD_CAMERA_SCC else "SCC11"

  def get_radar_ext_can_parser(self) -> CANParser | None:
    if self.tracks is not None:
      t = self.tracks
      messages = [(f"RADAR_TRACK_{addr:x}", 20) for addr in radar_track_addrs(t)]
      cp = CANParser(t.dbc, messages, CanBus(self.CP).ACAN)
      return _decode_only(cp, tuple(slot + sig for slot in t.slots for sig in (t.state, "LONG_DIST", "LAT_DIST", "REL_SPEED")))

    if self.ESCC.enabled:
      lead_src, bus = "ESCC", 0
    elif self.CP.flags & (HyundaiFlags.CAMERA_SCC | HyundaiFlags.CANFD_CAMERA_SCC):
      lead_src = "SCC_CONTROL" if self.CP.flags & HyundaiFlags.CANFD_CAMERA_SCC else "SCC11"
      bus = CanBus(self.CP).CAM if self.CP.flags & HyundaiFlags.CANFD_CAMERA_SCC else 2
    else:
      return None

    messages = [(lead_src, 50)]
    return CANParser(DBC[self.CP.carFingerprint][Bus.pt], messages, bus)

  def get_trigger_msg(self, default_trigger_msg) -> int:
    if self.tracks is not None:
      return self.tracks.start_addr + self.tracks.msg_count - 1
    if self.ESCC.enabled:
      return self.ESCC.trigger_msg
    if self.CP.flags & (HyundaiFlags.CAMERA_SCC | HyundaiFlags.CANFD_CAMERA_SCC):
      return 0x1A0 if self.CP.flags & HyundaiFlags.CANFD_CAMERA_SCC else 0x420
    return default_trigger_msg

  def initialize_radar_ext(self, default_trigger_msg) -> None:
    if self.ESCC.enabled:
      self.use_escc = True

    self.rcp = self.get_radar_ext_can_parser()
    self.trigger_msg = self.get_trigger_msg(default_trigger_msg)

  def update_ext(self, rcp: CANParser, ret: structs.RadarData) -> structs.RadarData:
    if not rcp.can_valid:
      ret.errors.canError = True
      return ret

    if self.tracks is not None:
      return self.update_radar_tracks(rcp, ret, self.tracks)

    for ii in range(1):
      msg_src = self.get_msg_src()
      msg = rcp.vl[msg_src]

      if ii not in self.pts:
        self.pts[ii] = structs.RadarData.RadarPoint()
        self.pts[ii].trackId = self.track_id
        self.track_id += 1

      valid = msg['ACC_ObjDist'] < 204.6 if self.CP.flags & HyundaiFlags.CANFD_CAMERA_SCC else msg['ACC_ObjStatus']
      if valid:
        self.pts[ii].dRel = msg['ACC_ObjDist']
        self.pts[ii].yRel = float('nan')  # FIXME-SP: Only some cars have lateral position from SCC
        self.pts[ii].vRel = msg['ACC_ObjRelSpd']

      else:
        del self.pts[ii]

    ret.points = list(self.pts.values())
    return ret

  def update_radar_tracks(self, rcp: CANParser, ret: structs.RadarData, t: RadarTracks) -> structs.RadarData:
    for addr in radar_track_addrs(t):
      msg = rcp.vl[f"RADAR_TRACK_{addr:x}"]

      for i, slot in enumerate(t.slots):
        key = addr * len(t.slots) + i

        if msg[f"{slot}{t.state}"] not in t.valid_states:
          self.pts.pop(key, None)
          continue

        if key not in self.pts:
          self.pts[key] = structs.RadarData.RadarPoint()
          self.pts[key].trackId = self.track_id
          self.track_id += 1

        self.pts[key].dRel = msg[f"{slot}LONG_DIST"]
        self.pts[key].yRel = self.lat_sign * msg[f"{slot}LAT_DIST"]
        self.pts[key].vRel = msg[f"{slot}REL_SPEED"]

    ret.points = list(self.pts.values())
    return ret
