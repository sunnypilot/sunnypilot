from openpilot.selfdrive.navigation.route_status import RouteState, RouteStatusTracker

DESTINATION = {"latitude": 37.775, "longitude": -122.42}
ROUTE_A = [[-122.42, 37.775], [-122.41, 37.775]]
ROUTE_B = [[-122.42, 37.775], [-122.41, 37.776], [-122.40, 37.776]]


def test_cleared_state():
  tracker = RouteStatusTracker()
  status = tracker.update(None, ROUTE_A, True, 0.0)
  assert status.state is RouteState.CLEARED
  assert not status.is_active


def test_set_then_unavailable_after_grace_period():
  tracker = RouteStatusTracker(waiting_timeout_s=5.0)
  assert tracker.update(DESTINATION, None, False, 0.0).state is RouteState.SET
  assert tracker.update(DESTINATION, None, False, 4.0).state is RouteState.SET
  status = tracker.update(DESTINATION, None, False, 6.0)
  assert status.state is RouteState.UNAVAILABLE
  assert not status.is_active


def test_active_and_recomputed():
  tracker = RouteStatusTracker(recomputed_hold_s=2.0)
  tracker.update(DESTINATION, None, False, 0.0)
  assert tracker.update(DESTINATION, ROUTE_A, True, 1.0).state is RouteState.ACTIVE
  assert tracker.update(DESTINATION, ROUTE_A, True, 2.0).state is RouteState.ACTIVE
  assert tracker.update(DESTINATION, ROUTE_B, True, 3.0).state is RouteState.RECOMPUTED
  assert tracker.update(DESTINATION, ROUTE_B, True, 4.0).state is RouteState.RECOMPUTED
  assert tracker.update(DESTINATION, ROUTE_B, True, 6.0).state is RouteState.ACTIVE


def test_new_destination_invalidates_old_route():
  tracker = RouteStatusTracker()
  tracker.update(DESTINATION, None, False, 0.0)
  tracker.update(DESTINATION, ROUTE_A, True, 1.0)
  new_destination = {"latitude": 38.0, "longitude": -122.0}
  assert tracker.update(new_destination, ROUTE_A, True, 2.0).state is RouteState.SET
  assert tracker.update(new_destination, None, False, 3.0).state is RouteState.SET
  assert tracker.update(new_destination, None, False, 20.0).state is RouteState.UNAVAILABLE


def test_invalid_instruction_clears_active_route():
  tracker = RouteStatusTracker(waiting_timeout_s=0.0)
  tracker.update(DESTINATION, None, False, 0.0)
  assert tracker.update(DESTINATION, ROUTE_A, True, 1.0).state is RouteState.ACTIVE
  assert tracker.update(DESTINATION, ROUTE_A, False, 2.0).state is RouteState.UNAVAILABLE
