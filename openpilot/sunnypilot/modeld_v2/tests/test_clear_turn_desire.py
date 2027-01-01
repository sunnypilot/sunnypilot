"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import os
from types import SimpleNamespace
import unittest
from unittest import mock

import numpy as np
from tinygrad.device import Buffer
from tinygrad.engine.jit import TinyJit
from tinygrad.renderer import Compiler
from tinygrad.tensor import Tensor

from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.modeld_v2.modeld import ModelState, _clear_turns, is_turn_finished


def make_model(chestnut: bool, **queues: Tensor) -> ModelState:
  model = ModelState.__new__(ModelState)
  model.__dict__.update(chestnut=chestnut, constants=SimpleNamespace(DESIRE_LEN=8), adapter=SimpleNamespace(input_queues=queues),
                        _clear_turns_jit=TinyJit(_clear_turns))
  return model


def ones(*shape: int) -> Tensor:
  return Tensor(np.ones(shape, np.float32)).contiguous().realize()


def assert_only_turns_cleared(queue: Tensor) -> None:
  history = queue.numpy()
  assert (history[..., 1:3] == 0).all()
  assert (history[..., [0, 3, 4, 5, 6, 7]] == 1).all()


class TestClearTurnDesire(OpenpilotTestCase):
  @unittest.skipIf(os.environ.get('DEV', '').startswith('MOCKUSB'), "needs a host mapping")
  def test_clears_only_turn_history(self):
    desire_q, img_q = ones(100, 1, 8), ones(10, 8)
    make_model(False, desire_q=desire_q, img_q=img_q).clear_turn_desire()
    assert_only_turns_cleared(desire_q)
    assert (img_q.numpy() == 1).all()

  def test_chestnut_clears_on_device_after_queue_swap(self):
    model = make_model(True, desire_q=ones(100, 1, 8), img_q=ones(10, 8))
    for _ in range(2):
      model.clear_turn_desire()

    first, second = ones(100, 1, 8), ones(100, 1, 8)
    for queue in (first, second):
      model.adapter.input_queues['desire_q'] = queue
      with mock.patch.object(Compiler, 'compile_cached', side_effect=AssertionError("compiled after warmup")), \
           mock.patch.object(Buffer, 'as_memoryview', side_effect=AssertionError("copied to the host")):
        model.clear_turn_desire()
      assert_only_turns_cleared(queue)
      if queue is first:
        assert (second.numpy() == 1).all()
    assert (model.adapter.input_queues['img_q'].numpy() == 1).all()

  def test_stale_pulse_does_not_keep_an_unwound_turn_alive(self):
    still_turning = [0., 0.96, 0., 0., 0., 0., 0., 0.]
    assert is_turn_finished(still_turning, steering_angle_degrees=25.)
    assert not is_turn_finished(still_turning, steering_angle_degrees=-350.)
