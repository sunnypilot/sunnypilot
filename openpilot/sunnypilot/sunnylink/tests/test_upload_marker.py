"""Upload markers can race with local recording cleanup."""
import unittest
from unittest.mock import patch

from openpilot.sunnypilot.sunnylink import uploader


class TestSunnylinkMarker(unittest.TestCase):
  def test_empty_file_removed_before_marking(self):
    self.enterContext(patch.object(uploader, "SunnylinkApi"))
    self.enterContext(patch.object(uploader, "Params"))
    self.enterContext(patch.object(uploader.os.path, "getsize", return_value=0))
    event = self.enterContext(patch.object(uploader.cloudlog, "event"))
    missing = FileNotFoundError("recording removed")
    self.enterContext(patch.object(uploader, "setxattr", side_effect=missing))
    queue = uploader.Uploader("test", "")
    self.assertTrue(queue.upload("qlog", "route/qlog.zst", "route/qlog", 0, False))
    self.assertEqual(event.call_args.args[0], "uploader_setxattr_failed")
    self.assertIs(event.call_args.kwargs["exc"][0], missing)
