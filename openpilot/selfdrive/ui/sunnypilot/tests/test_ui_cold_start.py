"""Check each layout in a fresh interpreter under both UI modes."""

import os
import subprocess
import sys
import tempfile
from unittest import TestCase


COLD_START_CHECK = '''
import importlib
import os
import sys

prefix = 'openpilot.selfdrive.ui.' + ('mici.' if sys.argv[1] == 'mici' else '')
layout = importlib.import_module(prefix + 'layouts.main')
base = importlib.import_module(prefix + 'onroad.augmented_road_view')
road = importlib.import_module('openpilot.selfdrive.ui.onroad.augmented_road_view')
enabled = os.environ['SUNNYPILOT_UI'] == '1'
assert issubclass(layout.AugmentedRoadView, base.AugmentedRoadView)
if not enabled:
  assert layout.AugmentedRoadView is base.AugmentedRoadView
for status in (road.UIStatus.LAT_ONLY, road.UIStatus.LONG_ONLY):
  assert road.BORDER_COLORS[status] == road.BORDER_COLORS_SP[status]
'''


class TestUIColdStart(TestCase):
  def test_layouts_in_both_modes(self):
    for mode in ('0', '1'):
      for family in ('regular', 'mici'):
        with self.subTest(mode=mode, family=family), tempfile.TemporaryDirectory(prefix='ui-cold-start-') as params:
          env = os.environ.copy()
          env.update(SUNNYPILOT_UI=mode, PARAMS_ROOT=params, PYTHONDONTWRITEBYTECODE='1')
          result = subprocess.run([sys.executable, '-c', COLD_START_CHECK, family], env=env, text=True,
                                  capture_output=True, timeout=60, check=False)
          self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
