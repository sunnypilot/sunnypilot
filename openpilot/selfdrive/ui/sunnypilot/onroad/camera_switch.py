"""Keep a pending road-camera switch aligned with stock camera selection."""

from openpilot.cereal.visionipc import VisionStreamType


class CameraSwitchCancellation:
  """Cancel a pending switch when stock selection keeps the current stream.

  The next class in each view's MRO supplies both camera methods.
  """

  def _switch_stream_if_needed(self, sm):
    self._sp_switch_requested = False
    super()._switch_stream_if_needed(sm)  # ty: ignore[missing-attribute]
    if not self._sp_switch_requested and self._switching:
      # Stock omits switch_stream when the current stream is selected. Discard
      # only the pending request; keep the active frame and all subscribers.
      self._target_client = None
      self._target_stream_type = None
      self._switching = False

  def switch_stream(self, stream_type: VisionStreamType) -> None:
    self._sp_switch_requested = True
    super().switch_stream(stream_type)  # ty: ignore[missing-attribute]
