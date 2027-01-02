"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import asyncio
import base64
import os
import tempfile
from types import SimpleNamespace
from unittest import mock

from cryptography.hazmat.primitives import serialization
from cryptography.hazmat.primitives.asymmetric import rsa

from openpilot.cereal import custom
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.sunnypilot.layouts.settings import sunnylink as big_ui
from openpilot.selfdrive.ui.sunnypilot.mici.layouts import sunnylink as mici_ui
from openpilot.sunnypilot.sunnylink.backups import manager, utils
from openpilot.sunnypilot.sunnylink.backups.AESCipher import AESCipher

Status = custom.BackupManagerSP.Status
CONFIG = '{"IsMetric": "MQ=="}'


class BackupTestCase(OpenpilotTestCase):
  def _patch(self, target, name, value):
    patcher = mock.patch.object(target, name, value)
    patcher.start()
    self.addCleanup(patcher.stop)


class TestBackupEncryption(BackupTestCase):
  def setUp(self):
    super().setUp()
    root = tempfile.TemporaryDirectory()
    self.addCleanup(root.cleanup)
    os.mkdir(f"{root.name}/comma")
    key = rsa.generate_private_key(public_exponent=65537, key_size=2048)
    with open(f"{root.name}/comma/id_rsa", "wb") as f:
      f.write(key.private_bytes(serialization.Encoding.PEM, serialization.PrivateFormat.TraditionalOpenSSL, serialization.NoEncryption()))
    with open(f"{root.name}/comma/id_rsa.pub", "wb") as f:
      f.write(key.public_key().public_bytes(serialization.Encoding.PEM, serialization.PublicFormat.SubjectPublicKeyInfo))
    self._patch(utils.Paths, "persist_root", staticmethod(lambda: root.name))

  def test_current_backup(self):
    for aes_256 in (True, False):
      assert utils.decrypt_compressed_data(utils.encrypt_compressed_data(CONFIG, aes_256), aes_256) == CONFIG

  def test_legacy_backup(self):
    for aes_256 in (True, False):
      key, iv = utils.KeyDerivation.derive_legacy_aes_key_iv(utils.get_key_path(aes_256), aes_256)
      backup = base64.b64encode(AESCipher(key, iv).encrypt(utils.compress_dat(CONFIG.encode()))).decode()
      assert utils.decrypt_compressed_data(backup, aes_256) == CONFIG


class TestBackupManagerStatus(BackupTestCase):
  def test_failed_restore_stays_failed(self):
    class Done(BaseException):
      pass

    requests = ["latest", None, None]
    params = mock.Mock()
    params.get_bool.return_value = False
    params.get.side_effect = lambda key: requests.pop(0) if key == "BackupManager_RestoreVersion" else "dongle"
    self._patch(manager, "Params", lambda: params)
    for name in ("SunnylinkApi", "cloudlog", "Ratekeeper"):
      self._patch(manager, name, mock.Mock())
    self._patch(manager.messaging, "PubMaster", mock.Mock())

    backup_manager = manager.BackupManagerSP()
    self._patch(backup_manager.api, "api_get", mock.Mock(return_value=None))
    statuses = []

    def report():
      statuses.append(backup_manager.restore_status)
      if not requests:
        raise Done

    backup_manager._report_status = report
    with self.assertRaises(Done):
      asyncio.run(backup_manager.main_thread())
    assert statuses[0] == Status.inProgress
    assert all(s == Status.failed for s in statuses[1:])


class TestRestoreProgressUI(BackupTestCase):
  def _run(self, ui, layout_cls, status, pending):
    params = mock.Mock()
    params.get.return_value = "latest" if pending else None
    msg = SimpleNamespace(backupStatus=Status.idle, restoreStatus=status, backupProgress=100.0, restoreProgress=100.0)
    self._patch(ui, "ui_state", SimpleNamespace(sm={"backupManagerSP": msg}, params=params, is_onroad=lambda: False, engaged=False))
    gui_app = mock.Mock()
    self._patch(ui, "gui_app", gui_app)
    for name in ("alert_dialog", "ConfirmDialog", "BigDialog", "BigConfirmationDialog"):
      if hasattr(ui, name):
        self._patch(ui, name, mock.Mock())
    layout = mock.Mock(_backup_in_progress=False, _restore_in_progress=True, _reboot=layout_cls._reboot)
    layout_cls.handle_backup_restore_progress(layout)
    return layout, params, gui_app

  def test_restore_result(self):
    for ui, layout_cls, success, failure in ((big_ui, big_ui.SunnylinkLayout, "ConfirmDialog", "alert_dialog"),
                                             (mici_ui, mici_ui.SunnylinkLayoutMici, "BigConfirmationDialog", "BigDialog")):
      for status, pending, shown in ((Status.completed, True, None), (Status.failed, True, None), (Status.completed, False, success),
                                     (Status.failed, False, failure), (Status.idle, False, failure)):
        with self.subTest(ui=ui.__name__, status=status, pending=pending):
          layout, params, gui_app = self._run(ui, layout_cls, status, pending)
          assert layout._restore_in_progress == pending
          assert getattr(ui, success).called == (shown == success)
          assert getattr(ui, failure).called == (shown == failure)

          if shown == success:
            kwargs = getattr(ui, success).call_args.kwargs
            if ui is big_ui:
              kwargs["callback"](None)
            else:
              kwargs["confirm_callback"]()
            params.put_bool.assert_called_once_with("DoReboot", True, block=True)
            gui_app.request_close.assert_not_called()
