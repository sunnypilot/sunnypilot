"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from opendbc.car import structs
from opendbc.car.hyundai.values import HyundaiFlags
from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.selfdrive.car.interfaces import _cleanup_unsupported_params


class TestCleanupUnsupportedParams(OpenpilotTestCase):
  def test_hyundai_long_tuning_canfd(self):
    params = Params()
    for flags, kept in ((0, True), (HyundaiFlags.CANFD, False)):
      params.put_bool("HyundaiLongitudinalTuning", True, block=True)
      CP = structs.CarParams(brand="hyundai", flags=int(flags))
      _cleanup_unsupported_params(CP, structs.CarParamsSP(), params)
      assert params.get_bool("HyundaiLongitudinalTuning") == kept
