"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import time

from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase

from openpilot.sunnypilot.system.updated.updated import UpdaterSP


class TestUpdaterSP(OpenpilotTestCase):
  def setUp(self):
    super().setUp()
    self.params = Params()

  def tearDown(self):
    self.params.remove("UpdaterTargetBranch")
    self.params.remove("IsOffroad")
    super().tearDown()

  def test_branch_switch_refused_onroad(self, mocker):
    self.params.put("UpdaterTargetBranch", "staging", block=True)
    self.params.put_bool("IsOffroad", False, block=True)
    mocker.patch.object(UpdaterSP, "get_branch", return_value="master")

    assert UpdaterSP().refuse_onroad_branch_switch()
    assert self.params.get("UpdaterTargetBranch") == "master"

  def test_branch_switch_allowed_offroad(self, mocker):
    self.params.put("UpdaterTargetBranch", "staging", block=True)
    self.params.put_bool("IsOffroad", True, block=True)
    get_branch = mocker.patch.object(UpdaterSP, "get_branch", return_value="master")

    assert not UpdaterSP().refuse_onroad_branch_switch()
    assert self.params.get("UpdaterTargetBranch") == "staging"
    get_branch.assert_not_called()

  def test_check_queries_only_the_target_branch(self, mocker):
    self.params.put("UpdaterTargetBranch", "master", block=True)
    self.params.put_bool("IsOffroad", True, block=True)

    updater = UpdaterSP()
    updater._branches_updated_at = time.monotonic()

    calls = []
    def fake_run(cmd, cwd=None):
      calls.append(cmd)
      return "abc1234\trefs/heads/master\n"

    mocker.patch("openpilot.sunnypilot.system.updated.updated.run", side_effect=fake_run)
    mocker.patch.object(UpdaterSP, "get_branch", return_value="master")
    mocker.patch.object(UpdaterSP, "get_commit_hash", return_value="abc1234")

    updater.check_for_update()

    assert calls == [["git", "ls-remote", "origin", "refs/heads/master"]]
