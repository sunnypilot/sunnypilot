"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import time
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

from openpilot.cereal import custom
from openpilot.common.parameterized import parameterized
from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.sunnypilot.layouts.settings import sunnylink
from openpilot.selfdrive.ui.sunnypilot.mici.layouts import sunnylink as mici
from openpilot.sunnypilot.sunnylink import sunnylink_state
from openpilot.system.ui.widgets import DialogResult


class TestSunnylinkRestore(OpenpilotTestCase):
  @parameterized.expand([(sunnylink, sunnylink.SunnylinkLayout), (mici, mici.SunnylinkLayoutMici)])
  def test_restore_ignores_previous_result(self, module, layout):
    panel = object.__new__(layout)
    panel._backup_btn = mock.Mock()
    panel._restore_btn = mock.Mock()
    status = custom.BackupManagerSP.Status
    state = SimpleNamespace(backupStatus=status.completed, restoreStatus=status.idle, backupProgress=100., restoreProgress=100.,
                            restoreStartedMonoTime=0)
    with (mock.patch.object(module, "ui_state") as ui, mock.patch.object(module, "gui_app") as app,
          mock.patch.object(module, "ConfirmDialog" if module is sunnylink else "BigConfirmationDialog")):
      ui.sm = {"backupManagerSP": state}
      if module is sunnylink:
        panel._restore_handler(DialogResult.CONFIRM)
      else:
        panel._restore_handler()

      for previous in (status.idle, status.failed, status.completed):
        state.restoreStatus = previous
        panel.handle_backup_restore_progress()
      app.push_widget.assert_not_called()

      state.restoreStartedMonoTime = time.monotonic_ns()
      panel.handle_backup_restore_progress()
      app.push_widget.assert_called_once()

  @parameterized.expand([(True, "BackupManager_RestoreVersion"), (False, "BackupManager_CreateBackup")])
  def test_command_write_failure(self, restore, key):
    params = Params()
    path = Path(params.get_param_path(key))
    path.mkdir()
    self.addCleanup(path.rmdir)
    request = sunnylink_state.BackupRequest(params, restore=restore)
    assert request.write_failed.wait(2)
    assert request.status(custom.BackupManagerSP.new_message()) == custom.BackupManagerSP.Status.failed
