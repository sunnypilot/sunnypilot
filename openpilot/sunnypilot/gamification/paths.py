"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

import os
from pathlib import Path

GAMIFICATION_PARAM_KEY = "DrivingGamification"


def gamification_root() -> Path:
  if env_root := os.environ.get("GAMIFICATION_ROOT"):
    return Path(env_root)
  try:
    from openpilot.common.hardware.hw import Paths
    return Path(Paths.gamification_root())
  except Exception:
    if os.path.isdir("/data"):
      return Path("/data/sunnypilot/gamification")
    return Path.home() / ".comma" / "gamification"


def db_path() -> Path:
  return gamification_root() / "gamification.db"


def ui_snapshot_path() -> Path:
  return gamification_root() / "ui_snapshot.json"


def backup_path() -> Path:
  return gamification_root() / "gamification_backup.json"


def seen_trip_path() -> Path:
  return gamification_root() / "seen_trip.txt"


def is_gamification_enabled(params=None) -> bool:
  """Safely read DrivingGamification param, defaulting to True if unavailable (e.g. prebuilt)."""
  try:
    if params is None:
      from openpilot.common.params import Params
      params = Params()
    return bool(params.get_bool(GAMIFICATION_PARAM_KEY))
  except Exception:
    return True
