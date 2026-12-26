"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.common.params import Params
from openpilot.common.version import dev_training_version_sp

DEV_TRAINING_GATED_PARAMS = frozenset((
  "AlphaLongitudinalEnabled",
  "JoystickDebugMode",
  "LongitudinalManeuverMode",
  "LateralManeuverMode",
))


def has_completed_dev_training(params: Params) -> bool:
  return params.get("CompletedDevTrainingVersionSP") == dev_training_version_sp


def mark_dev_training_completed(params: Params) -> None:
  params.put("CompletedDevTrainingVersionSP", dev_training_version_sp, block=True)
