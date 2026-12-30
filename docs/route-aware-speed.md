# Route-aware speed (V1)

V1 adds a destination picker to the mici on-road view and a curve-aware speed target computed from the active
`navRoute`. It is deliberately separate from the speed-limit resolver.

## Data flow

1. `openpilot/selfdrive/navigation/destination.py` is the only destination writer. It stores the existing
   `NavDestination` JSON parameter.
2. `navd` requests a full route and also asks for Mapbox `annotations=maxspeed,distance`. The annotation is optional;
   when it is absent, `NavRouteSpeedLimits` is removed and route-wide posted limits are unavailable.
3. `openpilot/selfdrive/navigation/route_profile.py` samples the full route every 2 m with linear interpolation,
   computes Menger curvature, applies the existing lateral-acceleration limit (`curve_speed.MAX_LAT_ACCEL`), and runs
   backward braking and forward acceleration envelopes using the existing planner limits (1.5 m/s² acceleration,
   1.2 m/s² deceleration and 0.6 m/s³ jerk). The driver's manual cruise speed caps the result.
4. `openpilot/sunnypilot/selfdrive/controls/lib/route_speed.py` tracks progress along the route and provides the
   planner target. It clears the target when the route changes, the destination is cleared, the route is invalid, or
   the ego leaves the route. A missing GPS fix makes the target inactive rather than leaving a stale cap.
5. `LongitudinalPlannerSP.update_targets` adds `LongitudinalPlanSource.routeSpeed` to the same min-speed selection as
   cruise, SCC vision/map and speed-limit assist. The resolver, its policy, offsets, lookahead and manual cruise
   behavior are untouched.
6. The mici navigation panel shows posted legal limits separately: Mapbox route-wide maxspeed, OSM live current
   limit, and the resolver result are separate labels. The destination dialog shows the same separation.

## Unknown map data

- OSM is only consumed as the live current/upcoming limit from `liveMapDataSP`; no route-wide OSM query exists.
- Mapbox maxspeed is only used when the annotation is actually returned. Missing or partial values are gaps, not
  fabricated limits, and the preview marks Mapbox explicitly.
- With no posted data or no route match, the route-speed target is inactive and the existing behavior remains.

## Route matching limits

After a GPS gap or rejected off-route fixes, route matching expands its forward search using the fastest observed
speed during the gap. The search is capped at 2 km; beyond that distance without a successful match, route speed stays
inactive until a new route id resets the tracker. Repeated updates for the same route do not reset route progress.

When overlapping route legs are within 3 m of the same best lateral match, the tracker chooses the earliest route
position. This prevents a GPS jump from skipping far ahead on an outbound leg, but an exact out-and-back route can be
ambiguous after a long GPS gap: the tracker may remain on the outbound leg after the car has turned around. GPS bearing
is not currently used to distinguish those legs. Since the 3 m tie slack applies in every search window, progress can
also lag by up to about 3 m near a densely sampled route vertex.

## Preview

`python -m openpilot.tools.route_preview` serves a local page at `http://127.0.0.1:8765/` (`--port` can override it).
The page defaults to an OSRM route over OSM geometry from the V-21 through way `468909404` and onto the curved
motorway-link ramp at way `23388202`. It includes the 25.9 m `maxspeed=80` section filtered by `08c08ac3a2`, the
filtered 100 km/h live current limit, and a connected real curve-speed example. It does not fabricate a route-wide
Mapbox annotation.
It works without credentials. Other coordinates use Mapbox (when
`MAPBOX_TOKEN` is set) or the Comma API when a device token is available. The backend reads credentials and never
serializes them into the page or API payload.
The page draws the route over OpenStreetMap tiles and a speed-vs-distance chart in km/h. The chart axes fit the
available samples: x spans the route distance, and y spans the used speed range. A is posted limits, B is the
resolver projection, C is the curve target with the manual ceiling, and D is the combined min target. Layer B is an
approximation of the existing resolver behavior, not the live resolver. Set the chart's start/end distance fields to
zoom in, or hover over a point to read the interpolated A/B/C/D speeds and nearby OSM live point. Tile images load
directly from `tile.openstreetmap.org`, so the browser needs internet access and the tile service receives the approximate map
viewport. This is a developer preview; keep requests modest. Without tile access, the route line remains visible.

## Tests

Pure profile, preview, destination and status tests run without live credentials:

```bash
pytest openpilot/selfdrive/navigation/tests/test_route_profile.py \
       openpilot/selfdrive/navigation/tests/test_route_preview.py \
       openpilot/selfdrive/navigation/tests/test_destination.py \
       openpilot/selfdrive/navigation/tests/test_route_status.py
```

Planner target selection is covered by
`openpilot/sunnypilot/selfdrive/controls/lib/tests/test_route_speed_target.py`.
