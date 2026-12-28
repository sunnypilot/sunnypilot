"""Check that Sunnylink and the standard uploader own their retries separately."""
import tempfile
import time
import unittest
from pathlib import Path
from unittest.mock import Mock, patch

from requests.exceptions import ReadTimeout

from openpilot.sunnypilot.sunnylink import uploader as sunny
from openpilot.system.loggerd import uploader as standard
from openpilot.system.loggerd.xattr_cache import getxattr


class TestUploadRetry(unittest.TestCase):
  def test_independent_acknowledgements(self):
    root = self.enterContext(tempfile.TemporaryDirectory())
    clip = Path(root) / "00000004--0ac3964c96--0" / "qcamera.ts"
    clip.parent.mkdir()
    clip.write_bytes(b"clip")
    api = self.enterContext(patch.object(sunny, "SunnylinkApi")).return_value
    api.get.return_value = Mock(status_code=200, text='{"url":"https://example.invalid","headers":{}}')
    other_api = self.enterContext(patch.object(standard, "Api")).return_value
    other_api.get.return_value = api.get.return_value
    for module in (sunny, standard):
      self.enterContext(patch.object(module, "Params")).return_value.get.return_value = None
    self.enterContext(patch.object(sunny, "fake_upload", False))
    self.enterContext(patch.object(standard, "fake_upload", True))
    put = self.enterContext(patch.object(sunny.requests, "put", side_effect=ReadTimeout()))
    link = sunny.Uploader("test", root)
    other = standard.Uploader("test", root)

    self.assertIs(link.step(0, False), False)
    self.assertIsNone(link.step(0, False))
    self.assertIs(other.step(0, False), True)
    self.assertIsNone(getxattr(str(clip), sunny.UPLOAD_ATTR_NAME))
    self.assertEqual(getxattr(str(clip), standard.UPLOAD_ATTR_NAME), standard.UPLOAD_ATTR_VALUE)

    api.get.return_value = Mock(status_code=412)
    with patch("openpilot.system.loggerd.upload_retry.time") as clock:
      clock.monotonic.return_value = time.monotonic() + 61
      self.assertIsNone(link.step(0, True))
      self.assertIs(link.step(0, False), True)
    put.assert_called_once()
    self.assertEqual(getxattr(str(clip), sunny.UPLOAD_ATTR_NAME), sunny.UPLOAD_ATTR_VALUE)
