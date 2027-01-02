from types import SimpleNamespace
from unittest import TestCase
from unittest.mock import Mock, patch

from openpilot.selfdrive.ui.mici.onroad import augmented_road_view as mici
from openpilot.selfdrive.ui.onroad import augmented_road_view as road, cameraview
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.camera_switch import AugmentedRoadViewSP as MiciRoadViewSP
from openpilot.selfdrive.ui.sunnypilot.onroad.camera_view import AugmentedRoadViewSP as RoadViewSP


def check_late_frame(module, view_class, start_wide, withdraw=False):
  narrow, wide = module.NARROW_ROAD_CAM, module.WIDE_CAM
  source, target = (wide, narrow) if start_wide else (narrow, wide)
  request_speed = module.ROAD_CAM_MIN_SPEED + 1 if start_wide else module.WIDE_CAM_MAX_SPEED - 1
  car = SimpleNamespace(vEgo=request_speed)
  sm = {'carState': car, 'carParams': SimpleNamespace(openpilotLongitudinalControl=True)}
  clients = {stream: Mock() for stream in cameraview.VisionStreamType}
  with patch.object(cameraview, 'VisionIpcClient', side_effect=lambda name, stream, **kwargs: clients[stream]) as factory, \
       patch.object(cameraview.ui_state, 'add_offroad_transition_callback'):
    # Exercise the real SP view methods and camera initialization without constructing graphics widgets.
    view = view_class.__new__(view_class)
    cameraview.CameraView.__init__(view, 'camerad', source)
    if view_class is MiciRoadViewSP:
      view._navigation = Mock()
    assert factory.call_count == len(clients)
    view.available_streams = {narrow, wide}
    active = view.client
    original = view.frame = Mock()
    late = Mock()
    clients[target].recv.side_effect = [None, late]

    def step():
      view._switch_stream_if_needed(sm)
      view._handle_switch()

    step()
    assert view.stream_type == source and view.frame is original
    assert view._switching

    # A late target frame must not be consumed after stock chooses the current stream.
    if withdraw:
      view.available_streams = {narrow}
    else:
      car.vEgo = (module.ROAD_CAM_MIN_SPEED + module.WIDE_CAM_MAX_SPEED) / 2
    step()
    assert view.stream_type == source and view.client is active and view.frame is original
    assert not view._switching and view._target_client is None and view._target_stream_type is None
    clients[target].recv.assert_called_once_with(timeout_ms=0)

    # A later valid request reuses the subscriber and can apply its next frame.
    view.available_streams = {narrow, wide}
    car.vEgo = request_speed
    step()
    assert view.stream_type == target and view.client is clients[target] and view.frame is late
    assert factory.call_count == len(clients)
    view.close()


class TestCameraSwitch(TestCase):
  def test_late_frame_in_hysteresis_band(self):
    for module, view_class in ((road, RoadViewSP), (mici, MiciRoadViewSP)):
      for start_wide in (False, True):
        with self.subTest(layout=module.__name__, start_wide=start_wide):
          check_late_frame(module, view_class, start_wide)

  def test_wide_stream_withdrawn(self):
    for module, view_class in ((road, RoadViewSP), (mici, MiciRoadViewSP)):
      with self.subTest(layout=module.__name__):
        check_late_frame(module, view_class, start_wide=False, withdraw=True)
