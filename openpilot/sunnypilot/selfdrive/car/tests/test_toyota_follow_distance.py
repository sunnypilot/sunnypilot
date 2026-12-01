import time
from unittest.mock import Mock, call, patch

from opendbc.can import CANPacker, CANParser
from opendbc.car import Bus, gen_empty_fingerprint, structs
from opendbc.car.can_definitions import CanData
from opendbc.car.toyota.interface import CarInterface
from opendbc.car.toyota.values import CAR, SECOC_CAR
from openpilot.cereal import log
from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.car.card import Car
from openpilot.selfdrive.car.helpers import convert_to_capnp
from openpilot.selfdrive.pandad import can_list_to_can_capnp
from openpilot.selfdrive.selfdrived.selfdrived import SelfdriveD
from openpilot.sunnypilot.selfdrive.car.toyota_follow_distance import ToyotaFollowDistance, uses_factory_follow_distance
from openpilot.sunnypilot.sunnylink.utils import save_param_from_base64_encoded_string


PERSONALITY = "LongitudinalPersonality"
Personality = log.LongitudinalPersonality
EventName = log.OnroadEvent.EventName
ButtonType = structs.CarState.ButtonEvent.Type


class TestToyotaFollowDistance(OpenpilotTestCase):
  def setUp(self):
    super().setUp()
    self.setup_platform(CAR.TOYOTA_RAV4_PRIME)

  def setup_platform(self, platform, *, alpha_long=False):
    fingerprint = gen_empty_fingerprint()
    CP = CarInterface.get_params(platform, fingerprint, [], alpha_long, False, False)
    CP_SP = CarInterface.get_params_sp(CP, platform, fingerprint, [], alpha_long, False, False)
    self.CI = CarInterface(CP, CP_SP)
    parser = self.CI.can_parsers[Bus.pt]
    parser.vl["PCM_CRUISE"]  # Register cruise engagement for the synthetic frames.
    self.dbc_name = parser.dbc_name
    self.packer = CANPacker(self.dbc_name)
    self.timestamp = 0
    self.params = Mock(spec=Params)
    self.params.get.return_value = Personality.standard
    self.sync = ToyotaFollowDistance(self.CI, self.params)

  def update(self, distance=None, *, cruise_active=False, bus=0, corrupt=False):
    frames = [CanData(*self.packer.make_can_msg("PCM_CRUISE", 0, {"CRUISE_ACTIVE": int(cruise_active)}))]
    if distance is not None:
      address, data, _ = self.packer.make_can_msg("PCM_CRUISE_2", bus, {"PCM_FOLLOW_DISTANCE": distance})
      if corrupt:
        data = bytes([data[0] ^ 1]) + data[1:]
      frames.append(CanData(address, data, bus))

    self.timestamp += 10_000_000
    CS, _ = self.CI.update([(self.timestamp, frames)])
    self.sync.update()
    return CS

  def test_initial_distance_and_restart(self):
    for distance, expected in ((1, Personality.relaxed), (2, Personality.standard), (3, Personality.aggressive)):
      with self.subTest(distance=distance):
        self.params.reset_mock()
        self.params.get.return_value = (expected + 1) % 3
        self.sync = ToyotaFollowDistance(self.CI, self.params)
        self.update(distance)
        self.params.put.assert_called_once_with(PERSONALITY, expected)

        self.params.reset_mock()
        self.params.get.return_value = expected
        self.sync = ToyotaFollowDistance(self.CI, self.params)
        self.update()
        self.update(distance)
        self.params.put.assert_not_called()

  def test_transitions_and_cruise_state(self):
    self.update(1)
    self.update(1, cruise_active=True)
    self.update(2, cruise_active=True)
    self.update(3, cruise_active=True)
    self.update(3, cruise_active=False)
    self.update(1, cruise_active=False)
    assert self.params.put.call_args_list == [call(PERSONALITY, personality) for personality in
                                             (Personality.relaxed, Personality.standard, Personality.aggressive, Personality.relaxed)]

  def test_missing_invalid_and_recovered_distance(self):
    self.update()
    self.update(0)
    self.update(1, bus=2)
    self.update(3, corrupt=True)
    self.params.put.assert_not_called()
    self.update(1)
    self.update()
    self.update(0)
    self.update(1)
    self.update(2)
    assert self.params.put.call_args_list == [call(PERSONALITY, Personality.relaxed), call(PERSONALITY, Personality.standard)]

  def test_existing_acc_command_only_requests_gap_changes_on_non_secoc(self):
    for platform in (*sorted(SECOC_CAR), CAR.TOYOTA_RAV4_TSS2_2023):
      with self.subTest(platform=platform):
        self.setup_platform(platform, alpha_long=True)
        parser = CANParser(self.dbc_name, [("ACC_CONTROL", 0)], 0)
        CC = structs.CarControl.new_message()
        CC.hudControl.leadDistanceBars = 1
        CC_SP = structs.CarControlSP()
        sent_distances = []
        for distance in (0, 1, 2, 3, None):
          CS = self.update(distance, cruise_active=True)
          assert CS.cruiseState.enabled
          for _ in range(6):
            _, frames = self.CI.apply(CC.as_reader(), CC_SP, self.timestamp)
            parser.update([(self.timestamp, frames)])
            sent_distances.extend(parser.vl_all["ACC_CONTROL"]["DISTANCE"])
        assert len(sent_distances) == 10
        assert set(sent_distances) == ({0} if platform in SECOC_CAR else {0, 1})

  def test_scope_and_distance_mapping_on_each_secoc_platform(self):
    for platform in sorted(SECOC_CAR):
      with self.subTest(platform=platform):
        self.setup_platform(platform, alpha_long=True)
        assert uses_factory_follow_distance(self.CI.CP)
        for distance in (1, 2, 3):
          self.update(distance)
        assert self.params.put.call_args_list == [
          call(PERSONALITY, Personality.relaxed), call(PERSONALITY, Personality.standard), call(PERSONALITY, Personality.aggressive),
        ]
        self.CI.CP.openpilotLongitudinalControl = False
        assert not uses_factory_follow_distance(self.CI.CP)

    self.setup_platform(CAR.TOYOTA_RAV4_PRIME)
    self.CI.CP.passive = True
    assert not uses_factory_follow_distance(self.CI.CP)
    self.CI.CP.passive = False
    self.CI.CP.brand = "unknown"
    assert not uses_factory_follow_distance(self.CI.CP)
    cp = CarInterface.get_non_essential_params(CAR.TOYOTA_RAV4_TSS2_2023)
    assert not uses_factory_follow_distance(cp)
    assert not uses_factory_follow_distance(None)

  def test_manual_remote_write_respects_vehicle_scope(self):
    params = Params()
    params.put(PERSONALITY, Personality.standard, block=True)
    params.put("CarParamsPersistent", self.CI.CP.to_bytes(), block=True)
    with self.assertRaisesRegex(ValueError, "factory following distance"):
      save_param_from_base64_encoded_string(PERSONALITY, "MA==")
    assert params.get(PERSONALITY) == Personality.standard

    other_CP = structs.CarParams.new_message(carFingerprint=CAR.TOYOTA_RAV4_TSS2_2023, openpilotLongitudinalControl=True)
    params.put("CarParamsPersistent", other_CP.to_bytes(), block=True)
    save_param_from_base64_encoded_string(PERSONALITY, "MA==")
    assert params.get(PERSONALITY) == Personality.aggressive

  def test_card_sync_persists_for_an_independent_params_reader(self):
    params = Params()
    params.put(PERSONALITY, Personality.standard, block=True)
    params.put_bool("OpenpilotEnabledToggle", True, block=True)
    card = Car(self.CI, Mock())
    pcm_frame = CanData(*self.packer.make_can_msg("PCM_CRUISE_2", 0, {"PCM_FOLLOW_DISTANCE": 1}))
    can_msg = can_list_to_can_capnp([pcm_frame])
    with patch("openpilot.selfdrive.car.card.messaging.drain_sock_raw", return_value=[can_msg]):
      card.state_update()

    reader = Params()
    deadline = time.monotonic() + 2
    while reader.get(PERSONALITY) != Personality.relaxed and time.monotonic() < deadline:
      time.sleep(0.01)
    assert reader.get(PERSONALITY) == Personality.relaxed

  def test_parameter_change_notifies_once_and_gap_event_cannot_override(self):
    params = Params()
    params.put(PERSONALITY, Personality.standard, block=True)
    selfdrive = SelfdriveD(self.CI.CP, convert_to_capnp(self.CI.CP_SP))
    gap_release = structs.CarState.ButtonEvent.new_message(type=ButtonType.gapAdjustCruise, pressed=False)
    CS = structs.CarState.new_message(buttonEvents=[gap_release])

    params.put(PERSONALITY, Personality.relaxed, block=True)
    with patch("openpilot.selfdrive.selfdrived.selfdrived.time.sleep"):
      selfdrive.params_thread(Mock(is_set=Mock(side_effect=[False, True])))
    selfdrive.update_events(CS)
    assert selfdrive.personality == Personality.relaxed
    assert EventName.personalityChanged not in selfdrive.events.names

    selfdrive.initialized = True
    params.put(PERSONALITY, Personality.aggressive, block=True)
    with patch("openpilot.selfdrive.selfdrived.selfdrived.time.sleep"):
      selfdrive.params_thread(Mock(is_set=Mock(side_effect=[False, True])))
    with patch.object(selfdrive.params, "put") as put:
      selfdrive.update_events(CS)
      assert selfdrive.personality == Personality.aggressive
      assert selfdrive.events.names.count(EventName.personalityChanged) == 1
      selfdrive.update_events(CS)
      assert EventName.personalityChanged not in selfdrive.events.names
      put.assert_not_called()

      selfdrive.factory_follow_distance = False
      selfdrive.update_events(CS)
      assert selfdrive.personality == Personality.relaxed
      assert selfdrive.events.names.count(EventName.personalityChanged) == 1
      put.assert_called_once_with(PERSONALITY, Personality.relaxed)
