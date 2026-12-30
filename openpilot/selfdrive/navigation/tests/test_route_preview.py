import json
import io
import sys
from types import SimpleNamespace

import numpy as np

from openpilot.selfdrive.navigation.route_preview import (
  HTML_PAGE, V21_FIXTURE_PATH, build_preview_payload, load_fixture, match_osm_ways_to_route, preview_defaults,
  route_for_request,
)
from openpilot.selfdrive.navigation.route import cumulative_distance
from openpilot.selfdrive.navigation.route_profile import OsmLiveLimit
from openpilot.selfdrive.navigation.resolver_projection import project_resolver_values


def test_payload_serializes_all_four_pipeline_layers():
  fixture = load_fixture()
  route = np.asarray(fixture["coordinates"])
  payload = build_preview_payload(route, fixture["mapbox_annotation"], 80, 45, "map_data_only", 0.0, 0.0,
                                  OsmLiveLimit(current_ms=11.0, current_valid=True), fixture["start"], fixture["end"],
                                  speed_limits_enabled=True)
  assert payload["ok"]
  values = payload["layers"]["A_posted"]["values_ms"]
  assert len(values) == len(payload["distances_m"])
  assert payload["layers"]["A_posted"]["source"] == "mapbox"
  assert payload["layers"]["B_resolver"]["available"]
  assert len(payload["layers"]["B_resolver"]["values_ms"]) == len(payload["distances_m"])
  assert len(payload["layers"]["C_desired"]["values_ms"]) == len(payload["distances_m"])
  assert len(payload["layers"]["D_effective"]["values_ms"]) == len(payload["distances_m"])
  resolver = payload["layers"]["B_resolver"]["values_ms"]
  curve = payload["layers"]["C_desired"]["values_ms"]
  effective = payload["layers"]["D_effective"]["values_ms"]
  for b, c, d in zip(resolver, curve, effective, strict=True):
    assert d <= c + 1e-9
    if b is None:
      assert np.isclose(d, c)
    else:
      assert d <= b + 1e-9
  assert payload["osm"]["source"] == "osm"
  assert len(payload["osm"]["points"]) == 1
  assert any("B projects the speed-limit resolver" in assumption for assumption in payload["assumptions"])
  json.dumps(payload, allow_nan=False)  # no NaN/infinity may reach the page


def test_mapbox_attribution_and_gaps():
  fixture = load_fixture()
  route = np.asarray(fixture["coordinates"])
  payload = build_preview_payload(route, fixture["mapbox_annotation"], 80, 45, "map_data_only", 0.0, 0.0)
  posted = payload["layers"]["A_posted"]
  assert posted["source"] == "mapbox"
  assert posted["available"]
  assert posted["complete"] is False
  assert posted["gaps"]
  assert payload["layers"]["A_posted"]["values_ms"][-1] is None


def test_preview_offset_assumption_uses_kmh():
  fixture = load_fixture()
  payload = build_preview_payload(np.asarray(fixture["coordinates"]), fixture["mapbox_annotation"], 80, 45,
                                  "map_data_only", 0.0, 5.0)
  assert any("offset 18 km/h" in assumption for assumption in payload["assumptions"])


def test_preview_resolver_supports_percent_offset_and_breaks_at_unrestricted_gap():
  distances = np.asarray([0.0, 10.0, 20.0])
  values = project_resolver_values(distances, np.asarray([100 / 3.6, np.inf, 30 / 3.6]),
                                   "map_data_only", 0.0, 0.0, 0.0, offset_percent=10.0)
  assert np.isclose(values[0] * 3.6, 110.0)
  assert np.isnan(values[1])
  assert np.isclose(values[2] * 3.6, 33.0)
  upcoming = project_resolver_values(np.asarray([0.0, 50.0, 100.0]),
                                     np.asarray([np.nan, np.nan, 50 / 3.6]),
                                     "map_data_only", 100 / 3.6, 1.0, 0.0)
  assert np.allclose(upcoming * 3.6, [50.0, 50.0, 50.0])


def test_custom_route_matches_osm_tagged_ways_to_route_distance():
  route = np.asarray([[8.0, 49.0], [8.001, 49.0], [8.002, 49.0]])
  elements = [
    {"id": 10, "tags": {"highway": "primary", "maxspeed": "70", "ref": "B 10"},
     "geometry": [{"lon": 8.0, "lat": 49.0}, {"lon": 8.001, "lat": 49.0}]},
    {"id": 11, "tags": {"highway": "primary", "maxspeed": "50 mph"},
     "geometry": [{"lon": 8.001, "lat": 49.0}, {"lon": 8.002, "lat": 49.0}]},
  ]
  ways = match_osm_ways_to_route(route, elements)
  assert [way["way_id"] for way in ways] == [10, 11]
  assert np.allclose([way["maxspeed_kph"] for way in ways], [70.0, 80.4672])
  assert ways[0]["start_m"] == 0.0
  assert ways[-1]["end_m"] == cumulative_distance(route)[-1]


def test_missing_annotation_marks_a_and_b_unavailable():
  fixture = load_fixture()
  route = np.asarray(fixture["coordinates"])
  payload = build_preview_payload(route, None, 80, 45, "map_data_only", 0.0, 0.0)
  assert payload["ok"]
  assert payload["layers"]["A_posted"]["available"] is False
  assert payload["layers"]["B_resolver"]["available"] is False
  assert "No route-wide map speed limits" in payload["layers"]["B_resolver"]["reason"]
  assert payload["layers"]["C_desired"]["available"] is True


def test_car_state_only_policy_marks_b_unavailable():
  fixture = load_fixture()
  route = np.asarray(fixture["coordinates"])
  payload = build_preview_payload(route, fixture["mapbox_annotation"], 80, 45, "car_state_only", 0.0, 0.0)
  assert payload["layers"]["B_resolver"]["available"] is False
  assert "policy" in payload["layers"]["B_resolver"]["reason"]


def test_fixture_request_does_not_read_credentials(monkeypatch):
  fixture = load_fixture()
  monkeypatch.setenv("MAPBOX_TOKEN", "super-secret-mapbox-token")
  payload = route_for_request(fixture["start"], fixture["end"], 80, 45, "map_data_only", 0.0, 0.0)
  serialized = json.dumps(payload, allow_nan=False)
  assert payload["ok"]
  assert "super-secret-mapbox-token" not in serialized
  assert "Stored fixture" in payload["status"]
  assert "backend only" in payload["credentials"]


def test_v21_fixture_uses_filtered_osm_limit_without_fabricating_route_wide_mapbox():
  fixture = load_fixture(V21_FIXTURE_PATH)
  payload = route_for_request(fixture["start"], fixture["end"], 100, 45, "map_data_only", 0.0, 0.0,
                              curve_speed_factor=1.4, speed_limits_enabled=True)
  assert payload["ok"]
  assert "V-21 filtered short-limit with exit curve" in payload["status"]
  assert np.isclose(payload["route"]["length_m"], 2400.0, atol=1.0)
  assert payload["layers"]["A_posted"]["available"] is False
  assert payload["layers"]["B_resolver"]["available"] is True
  assert payload["osm"]["points"] == [{"distance_m": 0.0, "speed_ms": 27.778, "label": "OSM current"}]
  desired = np.asarray(payload["layers"]["C_desired"]["values_ms"])
  effective = np.asarray(payload["layers"]["D_effective"]["values_ms"])
  min_speed_index = int(np.argmin(desired))
  assert np.min(desired) * 3.6 < 80.0  # curved motorway-link ramp produces a lower route target
  assert payload["distances_m"][min_speed_index] > 900.0  # the deepest curve follows the filtered short-limit way
  resolver = np.asarray([np.nan if value is None else value for value in payload["layers"]["B_resolver"]["values_ms"]])
  assert np.all(effective <= desired + 1e-9)
  assert np.all(effective[np.isfinite(resolver)] <= resolver[np.isfinite(resolver)] + 1e-9)


def test_custom_coordinates_without_credentials_report_status(monkeypatch):
  monkeypatch.setattr("openpilot.selfdrive.navigation.route_preview._route_credentials", lambda: (None, None, "none"))
  monkeypatch.setattr("openpilot.selfdrive.navigation.route_preview.urlopen", lambda *_args, **_kwargs: io.BytesIO(
    json.dumps({"routes": [{"geometry": {"coordinates": [[2.0, 1.0], [4.0, 3.0]]}}]}).encode()))
  monkeypatch.setattr("openpilot.selfdrive.navigation.route_preview.fetch_osm_ways_cached",
                      lambda _route: ([], "OSM lookup mocked"))
  payload = route_for_request({"latitude": 1.0, "longitude": 2.0}, {"latitude": 3.0, "longitude": 4.0},
                              80, 45, "map_data_only", 0.0, 0.0)
  assert payload["ok"] is True
  assert "OpenStreetMap routing" in payload["status"]
  assert "token" not in json.dumps(payload).lower()


def test_preview_defaults_follow_device_speed_limit_policy_and_mode(monkeypatch):
  class FakeParams:
    values = {
      "DongleId": b"device",
      "SpeedLimitLookaheadFactorDown": b"125",
      "SpeedLimitLookaheadFactorUp": b"250",
      "SpeedLimitPolicy": b"2",
      "SpeedLimitMode": b"1",
      "SpeedLimitOffsetType": b"0",
      "SpeedLimitValueOffset": b"0",
    }

    def get(self, key, return_default=False):
      return self.values.get(key)

    def get_bool(self, key):
      return key == "IsMetric"

  monkeypatch.setitem(sys.modules, "openpilot.common.params", SimpleNamespace(Params=FakeParams))
  defaults = preview_defaults()
  assert defaults["policy"] == "car_state_priority"
  assert defaults["speed_limits_enabled"] is False
  assert defaults["lookahead_down"] == 1.25
  assert defaults["lookahead_up"] == 2.5

  FakeParams.values["SpeedLimitMode"] = b"4"
  assert preview_defaults()["speed_limits_enabled"] is True


def test_preview_defaults_ignore_device_speed_limit_mode_off_device(monkeypatch):
  class FakeParams:
    values = {
      "DongleId": None,
      "SpeedLimitPolicy": b"2",
      "SpeedLimitMode": b"1",
    }

    def get(self, key, return_default=False):
      return self.values.get(key)

  monkeypatch.setitem(sys.modules, "openpilot.common.params", SimpleNamespace(Params=FakeParams))
  defaults = preview_defaults()
  assert defaults["policy"] == "map_data_only"
  assert defaults["speed_limits_enabled"] is True
  assert defaults["source"] == "preview defaults"


def test_html_exposes_layers_and_no_credentials():
  assert "OSM tagged limits" in HTML_PAGE
  assert "mapd-resolved limits" in HTML_PAGE
  assert "Curve target" in HTML_PAGE
  assert "Final target" in HTML_PAGE
  assert 'min="0.1" max="2" step="0.05"' in HTML_PAGE
  assert "onClick: Chart.defaults.plugins.legend.onClick" in HTML_PAGE
  assert "searchParams.get('route')" in HTML_PAGE
  assert "'openstreetmap.org', 'www.openstreetmap.org'" in HTML_PAGE
  assert "target_ms: current.layers.D_effective.values_ms" in HTML_PAGE
  assert "policy: previewSettings?.policy" in HTML_PAGE
  assert "previewSettings?.speed_limits_enabled" in HTML_PAGE
  assert 'id="offset_kph"' in HTML_PAGE
  assert 'url: `/tiles/${zoom}/${tx}/${ty}.png`' in HTML_PAGE
  assert "function speedColor(kph)" in HTML_PAGE
  assert "Number.isFinite(values[i])" in HTML_PAGE
  assert "km/h" in HTML_PAGE
  assert 'id="chart_from"' in HTML_PAGE
  assert 'id="chart_to"' in HTML_PAGE
  assert 'id="chart_range_tooltip"' in HTML_PAGE
  assert 'id="chart_hover"' in HTML_PAGE
  assert "onHover: (event, _active, chart)" in HTML_PAGE
  assert 'value="49.000549"' in HTML_PAGE
  assert 'value="8.419218"' in HTML_PAGE
  assert "Route-aware speed preview" in HTML_PAGE
  assert "access_token" not in HTML_PAGE
  assert "MAPBOX_TOKEN" not in HTML_PAGE
