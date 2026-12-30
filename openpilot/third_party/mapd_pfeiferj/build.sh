#!/usr/bin/env bash
# Rebuild the bundled ARM64 binary from the pinned upstream release and patches.
set -euo pipefail
script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
export GOENV=off
export GOFLAGS=
export GOEXPERIMENT=
export GOTOOLCHAIN="go$(cat "$script_dir/.go-version")"
if [[ "$(go env GOVERSION)" != "$GOTOOLCHAIN" ]]; then
  echo "mapd requires $GOTOOLCHAIN" >&2
  exit 1
fi
build_dir="$(mktemp -d)"
trap 'rm -rf "$build_dir"' EXIT
git clone --quiet https://github.com/pfeiferj/openpilot-mapd.git "$build_dir"
git -C "$build_dir" checkout --quiet 46cd71ade6f630f1564c83bf1763f9d949a9ff30
for patch in "$script_dir"/patches/*.patch; do
  git -C "$build_dir" apply --unidiff-zero "$patch"
done
cd "$build_dir"
if [[ "$(go env GOARCH)" == "arm64" ]]; then
  go test ./...
else
  # Upstream's math snapshots contain ARM64-specific floating-point values.
  # The filter tests are architecture-independent, so still gate the build on
  # them when cross-compiling from another host architecture.
  go test -run 'Test(KnownShortSpeedLimitExcursionIsNormalized|ShortSpeedLimitAtNextWaysBoundaryUsesFollowingWay|KnownShortSpeedLimitWithParsed100IsSuppressed|ShortSpeedLimitWithDifferentNeighborsRemains|LongIsolatedSpeedLimitRemains|IsolatedSpeedLimitDurationCutoffUsesNeighborSpeed|DirectionSpecificSpeedLimitsUseTravelDirection|DirectionSpecificLimitIsOnlySuppressedInTravelDirection|LaterGenuineSpeedLimitAfterSuppressedSection|CurrentWayExcursionDoesNotDip|ShortCurrentLimitWithoutNextWayIsNotSuppressed)$' .
fi
CGO_ENABLED=0 GOOS=linux GOARCH=arm64 GOARM64=v8.0 go build -buildvcs=false -trimpath -ldflags='-extldflags=-static -s -w' -o "$build_dir/mapd"
install -m 755 "$build_dir/mapd" "$script_dir/mapd.tmp"
mv -f "$script_dir/mapd.tmp" "$script_dir/mapd"
digest="$(python3 -c 'import hashlib, sys; print(hashlib.sha256(open(sys.argv[1], "rb").read()).hexdigest())' "$script_dir/mapd")"
printf '%s' "$digest" > "$script_dir/../../sunnypilot/mapd/tests/mapd_hash"
echo "Bundled mapd SHA-256: $digest"
