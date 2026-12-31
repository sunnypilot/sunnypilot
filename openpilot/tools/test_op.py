import os
import shutil
import subprocess
import tempfile
from pathlib import Path

from openpilot.common.basedir import BASEDIR
from openpilot.common.test import OpenpilotTestCase


class TestOp(OpenpilotTestCase):
  def test_dry_switch(self):
    with tempfile.TemporaryDirectory() as tmp:
      repo = Path(tmp)
      env = {"HOME": tmp, "PATH": os.environ["PATH"], "GIT_ALLOW_PROTOCOL": "file"}
      (repo / "tools").mkdir()
      op = shutil.copy(Path(BASEDIR) / "tools/op.sh", repo / "tools")
      (repo / "launch_openpilot.sh").touch()
      subprocess.run(["git", "init", "-q"], cwd=repo, env=env, check=True)
      config = repo / ".git/config"
      before = config.read_bytes()

      # A preview should work offline, even without a remote.
      for args, target in ((["topic"], "origin/topic"), (["upstream", "topic"], "upstream/topic")):
        result = subprocess.run([op, "--dry", "switch", *args], cwd=repo, env=env, capture_output=True, text=True)
        self.assertEqual(config.read_bytes(), before)
        assert result.returncode == 0, result.stderr
        assert target in result.stdout
