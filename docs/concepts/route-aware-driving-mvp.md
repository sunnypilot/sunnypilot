# Route-aware driving MVP

## Goal

Build a DIY point-to-point driver-assistance experience around the existing openpilot vehicle-control foundation. The device should stay small and focused on driving. The companion app should handle configuration, destination entry, route presentation, and diagnostics.

This is a supervised driver-assistance system. The driver remains responsible for the vehicle and can override the system at any time.

## Product principles

- Keep the on-device binary and installed data small. Do not put a full map database or general-purpose navigation UI on the device for the MVP.
- Keep vehicle control, driver monitoring, and safety behavior on the device.
- Make the system the primary source of the speed target. Provide a clear, immediate driver override and preserve the configured manual speed ceiling.
- Use one speed-policy implementation for both driving and the app's route preview.
- Show where speed information came from and when it is uncertain or unavailable.
- Keep route credentials out of app-rendered UI, logs, and debug exports.

## MVP components

### On-device driving service

The device runs on the existing Ubuntu-based openpilot OS. A Rust service is a reasonable target for a rewrite, provided it can integrate with the existing vehicle interfaces and safety boundaries.

The service owns:

- vehicle communication, driver monitoring, and safety-critical control;
- GPS input, route matching, route freshness, and off-route detection;
- the authoritative desired-speed calculation and its limits;
- eSIM connectivity and route refresh/reroute requests;
- a small status interface for ready, paired, route state, errors, and driver override.

The device does not need a full navigation screen. It must still give the driver clear status and fault signals, and it must discard route-derived targets when route data is stale, invalid, or no longer matched.

### Companion app

The app owns pairing and configuration, destination search and entry, route preview, speed preferences, diagnostics, and update management. Pairing can begin with a QR code displayed by the device; the app uses the pairing flow to establish an authenticated connection and configure the device.

The app can also provide an in-car route display. Android Auto and Apple CarPlay are controlled projection platforms, so support depends on their accepted app categories and platform rules. A dedicated Android screen or head unit running the companion app is a more flexible option for a custom display.

### Routing

Use Mapbox for hosted route generation in the MVP. Keep routing behind a small interface so the speed policy is not coupled to a provider response format. The route payload sent to the device should contain only the geometry, maneuver data, and speed annotations needed for route matching and speed planning.

The device needs enough cached route data to continue safely through brief connectivity loss, but it does not need an offline road graph. It should request a reroute when route matching indicates the driver has left the route. If routing is unavailable, the system falls back to its existing non-route behavior and reports the route state.

The exact ownership of route requests can be revisited: the app may request and relay a route, or the device may request it directly using protected credentials. Because the device has eSIM connectivity and must reroute without relying on a nearby phone, direct device requests are the stronger MVP default. The app should configure the route service and present status without exposing secrets.

## Shared speed policy

Implement the speed calculation as a small, platform-neutral library with no map UI, network client, or large data dependency. The app and device should call the same versioned library and provide the same normalized inputs. A Rust crate can be built for the device and exposed to the app through a native binding or WebAssembly, depending on the app stack.

Inputs should include:

- route geometry and the vehicle's matched position along it;
- available posted speed limits with source, location, and confidence/freshness;
- current vehicle speed and relevant vehicle limits;
- the configured manual cruise ceiling and any active driver override;
- vehicle-specific lateral, deceleration, and jerk constraints.

The policy should calculate an explainable target profile along the route. It should account for posted limits, curvature, lookahead, and vehicle limits, with early deceleration sufficient to reach upcoming targets. Linear interpolation between sampled route points is adequate for the first version.

Keep these concepts separate in data and UI:

1. **Posted limit:** a legal-limit observation from a named source, or unavailable/uncertain.
2. **System target:** the route-aware desired speed after curve and vehicle constraints.
3. **Driver-selected ceiling/override:** the user's manual limit or immediate override.

The effective target must respect the manual ceiling. Do not silently relabel one provider's posted-limit data as another source. For example, Mapbox `maxspeed` annotations must remain attributed to Mapbox; OSM route-wide values should be marked unavailable unless actually supplied by an OSM route-wide source. Existing live OSM current/upcoming observations can remain a distinct input.

The route preview and on-device planner must use the same policy code. The app should show the policy/library version and enough assumptions to reproduce the preview. The device remains authoritative while driving; the app can request the device's current profile and explain the active target when connected.

## Data flow

```mermaid
flowchart LR
  App[Companion app: destination and preview] --> Route[Mapbox route service]
  Route --> Device[Device: route match and speed policy]
  App -->|pairing, settings, destination| Device
  Device -->|status, active target, profile summary| App
  Device --> Car[Vehicle controls]
  Device --> Policy[Shared speed-policy library]
  App --> Policy
```

The app can run a route preview before the drive using the shared policy library. During the drive, it can display the device's matched route and active target, and optionally recompute a preview from the same route inputs. Any mismatch between app preview and device output should be visible through policy version and input provenance.

## Route preview

The app should provide a route map and a speed-versus-distance chart. The chart should distinguish:

- posted-limit observations, with source and gaps shown explicitly;
- the existing speed-limit logic projected along the route, with assumptions visible;
- the final route-aware system target, including the manual speed ceiling.

The preview should work from a saved route fixture when no network or credentials are available. It should show a clear service-unavailable state rather than putting credentials into the page or silently fabricating missing map data.

## Safety and fallback behavior

- Existing vehicle safety checks, driver monitoring, and disengagement behavior remain foundational.
- A driver override takes effect promptly and is clearly shown.
- Invalid, stale, or mismatched route data removes the route-derived speed target; it must never leave a stale cap active.
- Missing or uncertain posted-limit data is shown as a gap and handled by existing non-route behavior plus the curve policy.
- Loss of cellular connectivity does not stop core vehicle safety behavior. Use only a bounded, validated route cache and fall back when it is no longer trustworthy.
- Pairing and route credentials are authenticated, protected, and excluded from logs and UI payloads.

## Suggested delivery order

1. Define the compact route, provenance, and speed-policy input/output schemas.
2. Extract the speed policy into a small shared library and validate it with stored route fixtures.
3. Build the app route preview against that library.
4. Add device route matching, freshness/reroute handling, and profile reporting.
5. Connect the profile to the existing longitudinal target path while preserving safety limits and manual override.
6. Add QR pairing, configuration, diagnostics, eSIM behavior, and update plumbing.
7. Test on recorded routes and in simulation before controlled on-road evaluation.

## Not included in this MVP

- Turn-intent or lane-change signals to the neural model.
- A full on-device map database or offline Valhalla routing.
- A custom replacement for the existing vehicle support and safety foundation.
- A claim of hands-free or autonomous driving.
