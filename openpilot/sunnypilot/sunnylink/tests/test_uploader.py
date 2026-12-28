"""Offline tests for the sunnylink upload URL handshake."""
import unittest
from unittest.mock import Mock, patch

from openpilot.sunnypilot.sunnylink import uploader


class TestSunnylinkUploader(unittest.TestCase):
  url_body = '{"url":"https://example.invalid/upload","headers":{"X-Test":"yes"}}'

  def setUp(self):
    self.api = self.enterContext(patch.object(uploader, "SunnylinkApi")).return_value
    self.enterContext(patch.object(uploader, "Params"))
    self.enterContext(patch.object(uploader, "cloudlog"))
    self.enterContext(patch.object(uploader, "fake_upload", False))
    self.enterContext(patch.object(uploader.os.path, "getsize", return_value=10))
    self.put = self.enterContext(patch.object(uploader.requests, "put"))
    self.stream = self.enterContext(patch.object(uploader, "get_upload_stream"))
    self.mark = self.enterContext(patch.object(uploader, "setxattr"))
    self.client = uploader.Uploader("test", "")

  def upload(self):
    return self.client.upload("qlog", "route/qlog.zst", "route/qlog", 0, False)

  def test_url_refused(self):
    for status, body in ((403, '{"error":"Forbidden"}'), (403, self.url_body), (401, ""), (500, "server error")):
      with self.subTest(status=status, body=body):
        reply = Mock(status_code=status, text=body, content=body.encode())
        self.api.get.return_value = reply
        self.assertIs(self.client.do_upload("route/qlog.zst", "route/qlog"), reply)
        self.assertFalse(self.upload())
    self.assertEqual(self.client.last_filename, "")
    self.stream.assert_not_called()
    self.put.assert_not_called()
    self.mark.assert_not_called()

  def test_incomplete_authorization(self):
    for body in ("not JSON", "[]", "{}", '{"url":"https://example.invalid/upload"}', '{"url":"","headers":{}}'):
      with self.subTest(body=body):
        self.api.get.return_value = Mock(status_code=200, text=body)
        self.assertIsNone(self.client.do_upload("route/qlog.zst", "route/qlog"))
        self.assertFalse(self.upload())
    self.stream.assert_not_called()
    self.put.assert_not_called()
    self.mark.assert_not_called()

  def test_disabled_or_non_utf8_error(self):
    for response in (None, Mock(status_code=403, content=b"\xff")):
      self.api.get.return_value = response
      self.assertFalse(self.upload())
    self.stream.assert_not_called()
    self.put.assert_not_called()
    self.mark.assert_not_called()

  @patch.object(uploader, "fake_upload", True)
  def test_fake_upload_still_requires_permission(self):
    self.api.get.return_value = Mock(status_code=403, text=self.url_body, content=b"Forbidden")
    self.assertFalse(self.upload())
    self.mark.assert_not_called()
    self.api.get.return_value = Mock(status_code=200, text=self.url_body)
    self.assertTrue(self.upload())
    self.stream.assert_not_called()
    self.put.assert_not_called()

  def test_already_uploaded(self):
    self.api.get.return_value = Mock(status_code=412)
    self.assertTrue(self.upload())
    self.stream.assert_not_called()
    self.put.assert_not_called()
    self.mark.assert_called_once_with("route/qlog", uploader.UPLOAD_ATTR_NAME, uploader.UPLOAD_ATTR_VALUE)

  def test_put_success(self):
    self.api.get.return_value = Mock(status_code=200, text=self.url_body)
    stream = Mock()
    self.stream.return_value = stream, 10
    self.put.return_value = Mock(status_code=201, request=Mock(headers={"Content-Length": "10"}))
    self.assertTrue(self.upload())
    self.stream.assert_called_once_with("route/qlog", True)
    self.put.assert_called_once_with("https://example.invalid/upload", data=stream, headers={"X-Test": "yes"}, timeout=10)
    stream.close.assert_called_once_with()
    self.mark.assert_called_once_with("route/qlog", uploader.UPLOAD_ATTR_NAME, uploader.UPLOAD_ATTR_VALUE)
