"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

# the stage is memory-bound, so its tables pack all they hold for each comma 4 output byte into one int32
IDX_MASK = 0x3fffff  # 3X frame byte index: a 3X frame's data ends at ~3.7 M, under the 4.2 M this reaches
ALPHA_SHIFT = 22  # narrow blend weight, 0-255, in the 8 bits above the index
INVALID_BIT = 1 << 30  # no 3X lens sees this byte, so the stage writes the fill; bit 31 stays clear so valid words are < INVALID_BIT
