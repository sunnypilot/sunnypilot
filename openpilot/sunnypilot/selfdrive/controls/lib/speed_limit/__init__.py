"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.common.constants import CV

LIMIT_ADAPT_ACC = -1.  # m/s^2 Ideal acceleration for the adapting (braking) phase when approaching speed limits.
LIMIT_MAX_MAP_DATA_AGE = 10.  # s Maximum time to hold to map data, then consider it invalid inside limits controllers.
SPEED_LIMIT_EQUAL_TOLERANCE = 0.1 * CV.KPH_TO_MS
LOOKAHEAD_FACTOR_SCALE = 100
LOOKAHEAD_FACTOR_MAX = 1000
LOOKAHEAD_FACTOR_STEP = 25

# Speed Limit Assist constants
PCM_LONG_REQUIRED_MAX_SET_SPEED = {
  True: (33.3333, 36.1111),  # km/h, (120, 130)
  False: (31.2928, 35.7632),  # mph, (70, 80)
}

CONFIRM_SPEED_THRESHOLD = {
  True: 80,   # km/h
  False: 50,  # mph
}

# Require confirmation for unusually large speed-limit drops, which are often bad map data.
CONFIRM_SPEED_DROP_PERCENTAGE = 45
