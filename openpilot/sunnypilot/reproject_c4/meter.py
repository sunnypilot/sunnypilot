"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

import numpy as np


KNOTS = (16.0, 50.0, 100.0, 150.0, 200.0, 237.0)  # the last at camerad's top: clipped wide pixels get their own value
# the match that changes nothing, laid out as compile_reproject_stage.py reads it
IDENTITY = np.array([
  *KNOTS,             # luma curve: output luma at each knot
  *[0] * 5,           # luma gain field over x, y, xy, x^2, y^2 (x and y -1 to 1 across the frame)
  *[0] * 5,           # luma offset field over the same terms
  *[1] * len(KNOTS),  # saturation at each knot of the luma under the chroma
  0, 0,               # U, V offset
  0, 0,               # U, V gradient in x
  0, 0,               # U, V gradient in y
  -1, 1, -1, 1,       # the fields' bounds x_lo, x_hi, y_lo, y_hi, past which x and y are held
], np.float32)
