import pytest

from openpilot.selfdrive.navigation.destination import (
  InvalidDestination, clear_destination, destination_from_text, get_destination, set_destination, validate_coordinates,
)


class FakeParams:
  def __init__(self):
    self.values = {}
    self.put_calls = []

  def get(self, key):
    return self.values.get(key)

  def put(self, key, value, block=False):
    self.put_calls.append((key, value, block))
    self.values[key] = value

  def remove(self, key):
    self.values.pop(key, None)


def test_setter_writes_the_existing_nav_destination_param_once():
  params = FakeParams()
  stored = set_destination(37.775, -122.42, params)
  assert stored == {"latitude": 37.775, "longitude": -122.42}
  assert params.put_calls == [("NavDestination", stored, True)]
  assert get_destination(params) == stored


def test_clear_removes_the_same_param():
  params = FakeParams()
  set_destination(1.0, 2.0, params)
  clear_destination(params)
  assert get_destination(params) is None


def test_validation_rejects_bad_values():
  for lat, lon in [(91, 0), (-91, 0), (0, 181), (0, -181), (float("nan"), 0), (float("inf"), 0)]:
    with pytest.raises(InvalidDestination):
      validate_coordinates(lat, lon)
  with pytest.raises(InvalidDestination):
    destination_from_text("north", "west")


def test_invalid_stored_destination_is_not_active():
  params = FakeParams()
  params.values["NavDestination"] = {"latitude": 200, "longitude": 0}
  assert get_destination(params) is None
  params.values["NavDestination"] = "not a dict"
  assert get_destination(params) is None
