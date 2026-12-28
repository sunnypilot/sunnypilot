"""Short per-uploader delays for PUTs with unconfirmed responses."""
import time
from collections.abc import KeysView

UPLOAD_ACK_RETRY_DELAY = 60  # seconds


class UploadRetry:
  def __init__(self):
    self._retry_after: dict[str, float] = {}

  def defer(self, fn: str) -> None:
    # The store may have received the body. Allow time for the URL endpoint
    # to register it and return 412 before uploading the same data again.
    self._retry_after[fn] = time.monotonic() + UPLOAD_ACK_RETRY_DELAY

  def pending(self) -> KeysView[str]:
    """Expire old entries once per scan, including files the deleter removed."""
    if self._retry_after:
      now = time.monotonic()
      self._retry_after = {fn: deadline for fn, deadline in self._retry_after.items() if deadline > now}
    return self._retry_after.keys()
