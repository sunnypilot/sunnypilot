"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from types import SimpleNamespace
from typing import cast

import numpy as np
from tinygrad.tensor import Tensor

from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.modeld_v2.modeld import ModelState


class TestClearTurnDesire(OpenpilotTestCase):
  def test_clears_only_turn_history(self):
    desire_q = Tensor(np.ones((100, 1, 8), np.float32)).contiguous().realize()
    img_q = Tensor(np.ones((10, 8), np.float32)).contiguous().realize()
    model = SimpleNamespace(constants=SimpleNamespace(DESIRE_LEN=8), adapter=SimpleNamespace(input_queues={'desire_q': desire_q, 'img_q': img_q}))
    ModelState.clear_turn_desire(cast(ModelState, model))
    history = desire_q.numpy()
    assert (history[..., 1:3] == 0).all()
    assert (history[..., [0, 3, 4, 5, 6, 7]] == 1).all()
    assert (img_q.numpy() == 1).all()
