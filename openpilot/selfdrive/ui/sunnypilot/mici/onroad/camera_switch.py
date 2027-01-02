"""Compact sunnypilot road view camera-switch behavior."""

from openpilot.selfdrive.ui.mici.onroad.augmented_road_view import AugmentedRoadView
from openpilot.selfdrive.ui.sunnypilot.onroad.camera_switch import CameraSwitchCancellation


class AugmentedRoadViewSP(CameraSwitchCancellation, AugmentedRoadView):
  """Compact road view with pending camera-switch cancellation."""
