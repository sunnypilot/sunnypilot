"""Read the existing SLC lookahead settings from the device config."""
import json
import os
from pathlib import Path

SLC_CONFIG_PATH = Path(os.getenv("SUNNYPILOT_SLC_CONFIG", "/data/sunnypilot/slc.json"))


def _read_config() -> dict:
  try:
    with SLC_CONFIG_PATH.open() as config_file:
      config = json.load(config_file)
  except (FileNotFoundError, ValueError, OSError):
    return {}
  return config if isinstance(config, dict) else {}


def get_slc_lookahead_speed_factor_down() -> float:
  config = _read_config()
  value = config.get("speedLimitLookaheadFactorDown",
                     config.get("lookaheadSpeedFactorDown", config.get("lookaheadSpeedFactor", 0.0)))
  try:
    return max(0.0, min(10.0, float(value)))
  except (TypeError, ValueError):
    return 0.0


def get_slc_lookahead_lower_limits() -> bool:
  config = _read_config()
  return bool(config.get("speedLimitLowerLookaheadEnabled", config.get("lookaheadLowerLimits", True)))
