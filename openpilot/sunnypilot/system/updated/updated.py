"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import datetime
import fcntl
import os
import re
import subprocess
import time

from openpilot.common.basedir import BASEDIR
from openpilot.common.params import Params
from openpilot.common.swaglog import cloudlog
from openpilot.common.time_helpers import system_time_valid

from openpilot.system.updated.updated import (LOCK_FILE, OVERLAY_INIT, OVERLAY_MERGED, STAGING_ROOT, Updater, UserRequest,
                                              WaitTimeHelper, init_overlay, run, set_consistent_flag, setup_git_options,
                                              write_time_to_param)

# new builds should show up within a minute
CHECK_INTERVAL_IDLE = 60
CHECK_INTERVAL_FAILED = 60
# only feeds the branch picker
BRANCH_LIST_REFRESH_INTERVAL = 10 * 60
PARAMS_WRITE_INTERVAL = 5 * 60
TIME_INVALID_RETRY_INTERVAL = 5

EXCLUDED_BRANCHES = ('release2', 'release2-staging')
LS_REMOTE_RE = r'(?P<commit_sha>\b[0-9a-f]{5,40}\b)(\s+)(refs\/heads\/)(?P<branch_name>.*$)'


class UpdaterSP(Updater):
  def __init__(self):
    super().__init__()
    self._branches_updated_at = 0.0

  def refuse_onroad_branch_switch(self) -> bool:
    requested = self.params.get("UpdaterTargetBranch")
    if requested is None or self.params.get_bool("IsOffroad"):
      return False

    current = self.get_branch(BASEDIR)
    if requested == current:
      return False

    cloudlog.warning(f"refusing branch switch {current} -> {requested}, branch switching is only allowed offroad")
    self.params.put("UpdaterTargetBranch", current, block=True)
    return True

  def refresh_branches(self) -> None:
    output = run(["git", "ls-remote", "--heads"], OVERLAY_MERGED)
    self.branches.clear()
    for line in output.split('\n'):
      match = re.fullmatch(LS_REMOTE_RE, line.strip())
      if match is not None and match.group('branch_name') not in EXCLUDED_BRANCHES:
        self.branches[match.group('branch_name')] = match.group('commit_sha')
    self._branches_updated_at = time.monotonic()

  def check_for_update(self) -> None:
    cloudlog.info("checking for updates")
    self.refuse_onroad_branch_switch()

    branch = self.target_branch
    try:
      output = run(["git", "ls-remote", "origin", f"refs/heads/{branch}"], OVERLAY_MERGED)
      self._has_internet = True
    except subprocess.CalledProcessError:
      self._has_internet = False
      raise

    commit = output.split()[0] if output.strip() else ""
    self.branches[branch] = commit

    if self._branches_updated_at == 0.0 or time.monotonic() - self._branches_updated_at >= BRANCH_LIST_REFRESH_INTERVAL:
      try:
        self.refresh_branches()
      except subprocess.CalledProcessError:
        cloudlog.warning("failed to refresh available branches")
      self.branches[branch] = commit

    cur_branch = self.get_branch(OVERLAY_MERGED)
    cur_commit = self.get_commit_hash(OVERLAY_MERGED)
    if (cur_branch, cur_commit) != (branch, commit):
      cloudlog.info(f"update available, {cur_branch} ({cur_commit[:7]}) -> {branch} ({commit[:7]})")
    else:
      cloudlog.info(f"up to date on {cur_branch} ({cur_commit[:7]})")


def main() -> None:
  params = Params()

  if params.get_bool("DisableUpdates"):
    cloudlog.warning("updates are disabled by the DisableUpdates param")
    exit(0)

  with open(LOCK_FILE, 'w') as ov_lock_fd:
    try:
      fcntl.flock(ov_lock_fd, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except OSError as e:
      raise RuntimeError("couldn't get overlay lock; is another instance running?") from e

    # Check if we just performed an update
    if os.path.isdir(os.path.join(STAGING_ROOT, "old_openpilot")):
      cloudlog.event("update installed")

    if not params.get("InstallDate"):
      t = datetime.datetime.now(datetime.UTC).replace(tzinfo=None)
      params.put("InstallDate", t, block=True)

    updater = UpdaterSP()
    update_failed_count = 0
    wait_helper = WaitTimeHelper()

    # invalidate old finalized update
    set_consistent_flag(False)

    # set initial state
    params.put("UpdaterState", "idle", block=True)

    overlay_ready = False
    last_state: tuple | None = None
    last_params_write = 0.0

    # Run the update loop
    while True:
      wait_helper.ready_event.clear()
      exception = None
      user_request = wait_helper.user_request

      try:
        if not overlay_ready:
          init_overlay()
          setup_git_options(OVERLAY_MERGED)
          overlay_ready = True

          updater.set_params(False, update_failed_count, None)

        if not system_time_valid():
          wait_helper.sleep(TIME_INVALID_RETRY_INTERVAL)
          continue

        update_failed_count += 1

        # only show this for user triggered checks
        if user_request != UserRequest.NONE:
          params.put("UpdaterState", "checking...", block=True)

        # check for update
        updater.check_for_update()

        # download update
        last_fetch = params.get("UpdaterLastFetchTime")
        timed_out = last_fetch is None or (datetime.datetime.now(datetime.UTC).replace(tzinfo=None) - last_fetch > datetime.timedelta(days=3))
        if params.get_bool("NetworkMetered") and not timed_out and user_request != UserRequest.FETCH:
          cloudlog.info("skipping fetch, connection metered")
        elif user_request == UserRequest.CHECK:
          cloudlog.info("skipping fetch, only checking")
        else:
          updater.fetch_update()
          write_time_to_param(params, "UpdaterLastFetchTime")
        update_failed_count = 0
      except subprocess.CalledProcessError as e:
        cloudlog.event(
          "update process failed",
          cmd=e.cmd,
          output=e.output,
          returncode=e.returncode
        )
        exception = f"command failed: {e.cmd}\n{e.output}"
        OVERLAY_INIT.unlink(missing_ok=True)
        overlay_ready = False
      except Exception as e:
        cloudlog.exception("uncaught updated exception, shouldn't happen")
        exception = str(e)
        OVERLAY_INIT.unlink(missing_ok=True)
        overlay_ready = False

      try:
        params.put("UpdaterState", "idle", block=True)
        state = (update_failed_count > 0, updater.update_available, updater.update_ready, exception)
        now = time.monotonic()
        if last_state is None or user_request != UserRequest.NONE or state != last_state or now - last_params_write >= PARAMS_WRITE_INTERVAL:
          updater.set_params(update_failed_count == 0, update_failed_count, exception)
          last_state = state
          last_params_write = now
      except Exception:
        cloudlog.exception("uncaught updated exception while setting params, shouldn't happen")

      # try again quickly while checks keep failing
      wait_helper.user_request = UserRequest.NONE
      wait_helper.sleep(CHECK_INTERVAL_FAILED if update_failed_count > 0 else CHECK_INTERVAL_IDLE)


if __name__ == "__main__":
  main()
