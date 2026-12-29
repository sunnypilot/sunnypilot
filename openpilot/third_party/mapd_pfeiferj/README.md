# MAPD implementation by pfeiferj
https://github.com/pfeiferj/openpilot-mapd/releases/

The bundled v1.12.0 binary includes `patches/road-geometry.patch` and
`patches/isolated-short-speed-limits.patch`.

The road-geometry patch publishes `MapRoadGeometry` from the full current way
and selected directed next ways, before curvature smoothing drops the first and
last two nodes. An unavailable or disconnected continuation stops the polyline
at the last known node while preserving its valid prefix; an invalid current
way still clears the geometry. No road is extrapolated. Geometry copying gets a
fresh bounded Cap'n Proto read budget so earlier matcher traversals cannot
discard the selected road.

The matcher bounding box uses the existing road-width distance threshold and
accounts for longitude scale at the current latitude. It does not increase the
final distance allowance or change the one-way heading checks. This fixes
recorded A5 lane positions rejected by a prefilter narrower than the road.
`MapCurvatures` and `MapTargetVelocities` calculations are unchanged; they use
the corrected current-way match.

The isolated speed-limit patch normalizes a short speed-limit section only when
it is an isolated excursion between equal, known effective limits, such as
100 km/h → short 80 km/h → 100 km/h. The known case is OSM way 468909404 on V-21:
a 2-node, `oneway=yes`, `maxspeed=80` way about 25.9 m long between 100 km/h
ways. Both the current limit (`MapSpeedLimit`) and the upcoming search
(`NextMapSpeedLimit`) use the normalized sequence, so crossing it cannot
produce a brief 100 → 80 → 100 dip. The upcoming search keeps accumulating
distance across a suppressed section and reports the next genuine change at
its real boundary.

Suppression requires a unique predecessor, a connected directed `NextWays`
chain, and valid direction-aware speed tags on the section and both neighbours.
Missing or ambiguous topology or tags leave the limit untouched. The duration
threshold is 3 seconds, computed from the section length and the matching
neighbouring posted speed (not the vehicle's live speed). For 100 km/h
neighbours that is about 83 m; for 50 km/h it is about 42 m. The 25.9 m known
case is about 0.93 seconds at 100 km/h. A short section whose neighbours differ,
whose direction or topology is ambiguous, or whose travel time exceeds 3
seconds remains visible.

`MapCurvatures` and `MapTargetVelocities` are unchanged by the speed-limit
patch. No OSM data is edited and the SLC lookahead resolver is not modified.

Run `bash build.sh` with Go installed to test and rebuild the Linux ARM64 binary
from pinned upstream commit `46cd71ade6f630f1564c83bf1763f9d949a9ff30`. The
script selects Go 1.27.2 from `.go-version`, applies every patch in `patches/`,
and updates `openpilot/sunnypilot/mapd/tests/mapd_hash` alongside the binary.
The full upstream suite runs on ARM64. On other host architectures the script
runs the architecture-independent speed-limit filter tests, because upstream's
floating-point snapshots are ARM64-specific. Cross-compiling from x86_64 with
Go 1.27.2 produces the same ARM64 binary and hash.
