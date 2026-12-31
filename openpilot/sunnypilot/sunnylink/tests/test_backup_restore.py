"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import asyncio
import base64
import json
from unittest import mock

from openpilot.cereal import custom
from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.sunnylink.backups import manager


class TestBackupRestore(OpenpilotTestCase):
  def setup_method(self):
    api = self.enterContext(mock.patch.object(manager, "SunnylinkApi")).return_value
    api.api_get.return_value.json.return_value = {"config": "backup"}
    self.backup = manager.BackupManagerSP()
    self.backup.params.put("Brightness", 30, block=True)

  def _restore(self, values: dict[str, str]) -> bool:
    config = {key: base64.b64encode(value.encode()).decode() for key, value in values.items()}
    with mock.patch.object(manager, "decrypt_compressed_data", return_value=json.dumps(config)):
      return asyncio.run(self.backup.restore_backup())

  def test_no_settings_restored(self):
    for values in ({}, {"ObsoleteSetting": "1"}, {"Brightness": "None"}):
      with self.subTest(values=values):
        assert not self._restore(values)
        assert self.backup.restore_status == custom.BackupManagerSP.Status.failed
        assert self.backup.last_error
        assert self.backup.params.get("Brightness") == 30

  def test_partial_restore(self):
    assert self._restore({"ObsoleteSetting": "1", "Brightness": "None", "ismetric": "True"})
    assert self.backup.restore_status == custom.BackupManagerSP.Status.completed
    assert self.backup.params.get("Brightness") == 30
    assert self.backup.params.get_bool("IsMetric")

  def test_write_failure(self):
    with mock.patch("openpilot.common.params.params_put", return_value=-1):
      assert not self._restore({"Brightness": "50"})
    assert self.backup.restore_status == custom.BackupManagerSP.Status.failed
    assert self.backup.params.get("Brightness") == 30

  def test_retry_after_failure(self):
    with mock.patch.object(manager, "decrypt_compressed_data", return_value=None):
      assert not asyncio.run(self.backup.restore_backup())
    assert self.backup.last_error
    assert self._restore({"Brightness": "50"})
    assert self.backup.params.get("Brightness") == 50
    assert self.backup.restore_status == custom.BackupManagerSP.Status.completed
    assert not self.backup.last_error

  def test_backup_after_failed_restore(self):
    assert not self._restore({})
    assert self.backup.last_error
    self.backup.device_id = "test"
    with mock.patch.object(manager, "encrypt_compressed_data", return_value="backup"):
      assert asyncio.run(self.backup.create_backup())
    assert self.backup.backup_status == custom.BackupManagerSP.Status.completed
    assert not self.backup.last_error

  def test_failed_restore_stays_failed_between_commands(self):
    self.backup.params.put("BackupManager_RestoreVersion", "latest", block=True)
    with (mock.patch.object(manager, "decrypt_compressed_data", return_value="{}"),
          mock.patch.object(manager.Ratekeeper, "keep_time", side_effect=[None, asyncio.CancelledError]),
          self.assertRaises(asyncio.CancelledError)):
      asyncio.run(self.backup.main_thread())

    assert self.backup.restore_status == custom.BackupManagerSP.Status.failed
    assert self.backup.progress < 100
    assert self.backup.last_error

  def test_retry_queued_on_failure_is_not_removed(self):
    key = "BackupManager_RestoreVersion"
    self.backup.params.put(key, "latest", block=True)

    retried = False

    def retry_on_failure(service, msg):
      nonlocal retried
      if not retried and msg.backupManagerSP.restoreStatus == custom.BackupManagerSP.Status.failed:
        retried = True
        self.backup.params.put(key, "latest", block=True)

    config = json.dumps({"Brightness": base64.b64encode(b"50").decode()})
    with (mock.patch.object(manager, "decrypt_compressed_data", side_effect=["{}", config]),
          mock.patch.object(self.backup.pm, "send", side_effect=retry_on_failure),
          mock.patch.object(manager.Ratekeeper, "keep_time", side_effect=[None, asyncio.CancelledError]),
          self.assertRaises(asyncio.CancelledError)):
      asyncio.run(self.backup.main_thread())

    assert self.backup.params.get("Brightness") == 50
    assert self.backup.params.get(key) is None
