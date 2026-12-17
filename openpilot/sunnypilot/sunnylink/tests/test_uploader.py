"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.common.hardware.hw import Paths
from openpilot.sunnypilot.sunnylink.uploader import Uploader as SunnylinkUploader
from openpilot.system.loggerd.tests.loggerd_tests_common import UploaderTestCase


class TestSunnylinkUploader(UploaderTestCase):
  def test_driver_camera_upload_follows_setting(self):
    self.params.put_bool("AutoUploadDriverCamera", False, block=True)
    for name in ("qlog", "rlog", "dcamera.hevc", "fcamera.hevc"):
      self.make_file_with_data(self.seg_dir, name)

    uploader = SunnylinkUploader("0000000000000000", Paths.log_root())
    names = {name for name, _, _ in uploader.list_upload_files(metered=False)}
    assert "dcamera.hevc" not in names
    assert {"qlog", "rlog", "fcamera.hevc"} <= names

    self.params.put_bool("AutoUploadDriverCamera", True, block=True)
    try:
      names = {name for name, _, _ in uploader.list_upload_files(metered=False)}
      assert "dcamera.hevc" in names
      assert {"qlog", "rlog", "fcamera.hevc"} <= names
    finally:
      self.params.put_bool("AutoUploadDriverCamera", False, block=True)
