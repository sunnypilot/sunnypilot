"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import json
import os
import tempfile

from openpilot.common.basedir import BASEDIR
from openpilot.common.hardware.comma import agnos
from openpilot.common.test import OpenpilotTestCase


class TestAgnosTici(OpenpilotTestCase):
  def test_refuses_other_bootloaders(self, mocker):
    manifest = os.path.join(BASEDIR, agnos.AGNOS_MANIFEST_FILE)

    mocker.patch.object(agnos, "is_tici", return_value=False)
    update = agnos.load_manifest(manifest)
    assert {"xbl", "abl"} <= {p["name"] for p in update}

    mocker.patch.object(agnos, "is_tici", return_value=True)
    clear = mocker.patch.object(agnos, "clear_partition_hash")
    flash = mocker.patch.object(agnos, "flash_partition")
    for fn in (lambda: agnos.flash_agnos_update(manifest, 0, mocker.Mock()),
               lambda: agnos.swap(manifest, 0, mocker.Mock()),
               lambda: agnos.verify_agnos_update(manifest, 0)):
      with self.assertRaises(RuntimeError):
        fn()
    clear.assert_not_called()
    flash.assert_not_called()

    allowed = [p for p in update if p["name"] in ("boot", "system")]
    allowed += [{"name": n, "hash_raw": h} for n, h in agnos.TICI_BOOTLOADERS.items()]
    with tempfile.NamedTemporaryFile("w", suffix=".json") as f:
      json.dump(allowed, f)
      f.flush()
      assert len(agnos.load_manifest(f.name)) == 7
