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

from openpilot.cereal import custom
from openpilot.common.parameterized import parameterized
from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.modeld_v2.modeld import ModelState, TurnExit, _clear_turns

TurnDirection = custom.ModelDataV2SP.TurnDirection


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

  @parameterized.expand([(TurnDirection.turnLeft, 1), (TurnDirection.turnRight, -1)])
  def test_stale_pulse_ends_with_the_wheel_but_not_before_the_turn(self, direction, sign):
    model_still_turning = [0., 0.48, 0.48, 0., 0., 0., 0., 0.]

    def clears(desire_direction, *steering_toward_turn):
      return [turn_exit.update(desire_direction, model_still_turning, sign * degrees) for degrees in steering_toward_turn]

    turn_exit = TurnExit()
    assert not any(clears(direction, 0, 150, 25))
    assert clears(TurnDirection.none, 25, 10) == [True, False]

    assert not any(clears(direction, -120, 5))
    assert clears(TurnDirection.none, 5, 30, 150, 60, 30, 10) == [False, False, False, False, True, False]
