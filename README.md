<p align="center">
  <img src="docs/assets/readme/header.gif" alt="sunnypilot on comma 4" width="100%" />
</p>

<p align="center">
  <a href="https://trendshift.io/repositories/12646" target="_blank">
    <img src="https://trendshift.io/api/badge/repositories/12646" alt="sunnypilot/sunnypilot | Trendshift" height="48" />
  </a>
</p>

<p align="center">
  Open-source driver assistance for <strong>366+ cars</strong> on <strong>comma 4</strong>, <strong>comma 3X</strong>, and <strong>comma 3</strong>.
</p>

<p align="center">
  <a href="https://community.sunnypilot.ai/">Forum</a> ·
  <a href="https://community.sunnypilot.ai/t/introducing-the-revamped-sunnypilot-documentation-hub/3758">Docs</a> ·
  <a href="docs/CARS.md">Supported Cars</a> ·
  <a href="https://sunnylink.ai">sunnylink</a> ·
  <a href="https://github.com/sunnypilot/sunnypilot/releases/tag/v2026.003.000">Latest Release</a>
</p>

<p align="center">
  <a href="https://github.com/sunnypilot/sunnypilot/stargazers"><img src="https://img.shields.io/github/stars/sunnypilot/sunnypilot?style=flat" alt="GitHub stars" /></a>
  <a href="https://github.com/sunnypilot/sunnypilot/network/members"><img src="https://img.shields.io/github/forks/sunnypilot/sunnypilot?style=flat" alt="GitHub forks" /></a>
  <a href="https://github.com/sunnypilot/sunnypilot/graphs/contributors"><img src="https://img.shields.io/github/contributors/sunnypilot/sunnypilot?style=flat" alt="GitHub contributors" /></a>
  <a href="https://github.com/sunnypilot/sunnypilot/commits/master"><img src="https://img.shields.io/github/last-commit/sunnypilot/sunnypilot?style=flat" alt="Last commit" /></a>
  <a href="LICENSE.md"><img src="https://img.shields.io/badge/license-MIT-blue.svg" alt="MIT license" /></a>
</p>

<br>

sunnypilot is a fork of [comma.ai's openpilot](https://github.com/commaai/openpilot) that follows comma.ai's safety rules as accurately as possible. Always pay attention while driving and be ready to take control.

## On the Road

Rebuilt Raylib UI with path projection, driving personalities, speed limit display, and on-road alerts.

<div align="center">
  <img src="docs/assets/readme/comma4-onroad-framed.png" alt="comma 4 onroad view" width="76%" />
  <br>
  <sub>comma 4</sub>
</div>

<br>

<div align="center">
  <img src="docs/assets/readme/comma3x-onroad-framed.png" alt="comma 3X and comma 3 onroad view" width="72%" />
  <br>
  <sub>comma 3X / comma 3</sub>
</div>

## What's Inside

- **Steering & Lane Changes**
  - **[MADS (Modular Assistive Driving System)](https://community.sunnypilot.ai/t/mads-settings/3686)** — Separates steering from cruise control, with Unified Engagement Mode, brake-pedal behavior, and blinker pause options.
  - **[Auto Lane Change](https://community.sunnypilot.ai/t/lane-change-settings/3687)** — Nudgeless blinker lane changes, blind-spot delay, and road-edge detection blocking.
  - **[NNLC](https://community.sunnypilot.ai/t/neural-network-lateral-control/246) & Torque Tuning** — Neural Network Lateral Control, Enforce Torque Lateral Control, and customizable torque parameters.
- **Speed & Maps**
  - **Autospeed (openpilot 1.0)** — Slows for curves, stops at red lights, and treats your set speed as a maximum on supported longitudinal cars.
  - **Smart Cruise Control ([Vision](https://community.sunnypilot.ai/t/smart-cruise-control-vision/248) & [Map](https://community.sunnypilot.ai/t/smart-cruise-control-map/247))** — Adjusts speed for upcoming curves using both the driving model and map data.
  - **OpenStreetMap (OSM) Integration** — Offline downloadable maps for [Speed Limit Assist/Warning](https://community.sunnypilot.ai/t/speed-limit-assist/249) ([source policies](https://community.sunnypilot.ai/t/speed-limit-source/3689) & offset) and onroad road names.
  - **[ICBM](https://community.sunnypilot.ai/t/intelligent-cruise-button-management/244) & Custom ACC Increments** — Intelligent Cruise Button Management (Alpha) and configurable short/long press speed steps.
- **Models**
  - **[Model Manager](https://community.sunnypilot.ai/t/models-settings/3685) & Chronos** — Switch Small and Big driving models directly from your device or phone without reflashing. Includes **Chronos**, the first driving model trained in-house by sunnypilot, with more on the way.
- **Brand-Specific Features**
  - **[Hyundai / Kia / Genesis](https://community.sunnypilot.ai/t/hyundai-kia-genesis-settings/3696)** — Custom Longitudinal Tuning (*Dynamic* and *Predictive* profiles).
  - **[Toyota / Lexus](https://community.sunnypilot.ai/t/toyota-lexus-settings/3695)** — Enhanced Blind Spot Monitoring (Alpha), Stop and Go Hack (Alpha), TSS2 Smooth Longitudinal (Alpha), and Enforce Factory Longitudinal Control.
  - **[Subaru](https://community.sunnypilot.ai/t/subaru-settings/3697)** — Stop and Go (Beta), including manual parking brake support.
  - **[Tesla](https://community.sunnypilot.ai/t/tesla-settings/3694)** — Cooperative Steering (Beta) and multi-finger MADS screen activation.
- **Visuals & Device Controls**
  - **[Onroad HUD & Alerts](https://community.sunnypilot.ai/t/visuals-settings/3690)** — Green Traffic Light Alert (Beta), Lead Departure Alert (Beta), blind-spot and turn-signal indicators, standstill timer, real-time acceleration bar, lead chevron metrics, and Developer UI.
  - **[Device Controls](https://community.sunnypilot.ai/t/device-settings/3681)** — Always Offroad mode, [Quiet Mode](https://community.sunnypilot.ai/t/quiet-mode-feature/3744), custom onroad brightness/screen-saver timeouts, and a searchable vehicle platform selector.

## sunnylink

Optional cloud service for encrypted settings backup, remote management, and comma device settings. See [sunnylink Connected Services](https://community.sunnypilot.ai/t/sunnylink-connected-services/3707).

![sunnylink MADS steering settings](docs/assets/readme/sunnylink-steering.png)

## sunnylink Mobile App

Control your comma device from Android or iOS over **Bluetooth** or the **sunnylink cloud** — settings, models, SSH, files, and trips.

<div align="center">
  <img src="docs/assets/readme/sunnylink-mobile-wide.jpg" alt="sunnylink mobile app" width="100%" />
</div>

## Supported Devices

**comma 4** (Small UI), **comma 3X**, and **comma 3** (Big UI).

<div align="center">
  <img src="docs/assets/readme/comma4-home-framed.png" alt="comma 4 home screen" width="48%" />
  &nbsp;&nbsp;
  <img src="docs/assets/readme/comma3x-home-framed.png" alt="comma 3X and comma 3 home screen" width="44%" />
</div>

## Getting Started

1. [What you need to start using sunnypilot in a car](https://community.sunnypilot.ai/t/to-start-using-sunnypilot-in-a-car/251)
2. [Read before installing](https://community.sunnypilot.ai/t/read-before-installing/254)
3. [Recommended branches](https://community.sunnypilot.ai/t/recommended-branches/235)

> [!TIP]
> First-time comma buyer? Ordering via [refer.comma.ai/SUNNYPILOT](https://refer.comma.ai/SUNNYPILOT) supports GPUs for training sunnypilot models. Upgrading? Use comma's trade-in program instead.

Documentation lives on the [community forum](https://community.sunnypilot.ai/t/introducing-the-revamped-sunnypilot-documentation-hub/3758) (synced from `sunnypilot/user-docs`). Pull requests are welcome against `master`.

## Star History

<a href="https://www.star-history.com/?repos=sunnypilot%2Fsunnypilot&type=date&legend=top-left">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://api.star-history.com/svg?repos=sunnypilot/sunnypilot&type=date&legend=top-left&theme=dark" />
    <source media="(prefers-color-scheme: light)" srcset="https://api.star-history.com/svg?repos=sunnypilot/sunnypilot&type=date&legend=top-left" />
    <img alt="Star History Chart" src="https://api.star-history.com/svg?repos=sunnypilot/sunnypilot&type=date&legend=top-left" width="100%" />
  </picture>
</a>

## Support

Help fund ongoing development and model training.

<p>
  <a href="https://github.com/sponsors/sunnyhaibin">
    <img src="https://img.shields.io/badge/Sponsor-GitHub%20Sponsors-ea4aaa?style=for-the-badge&logo=githubsponsors&logoColor=white" alt="Sponsor on GitHub" height="36" />
  </a>
  &nbsp;
  <a href="https://paypal.me/sunnyhaibin0850">
    <img src="https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white" alt="Donate with PayPal" height="36" />
  </a>
</p>

## User Data

By default, sunnypilot uploads driving data to comma servers, accessible on [comma connect](https://connect.comma.ai/). Data collection can be disabled in settings.

sunnypilot logs the road-facing camera, CAN, GPS, IMU, magnetometer, thermal sensors, crashes, and OS logs. The driver-facing camera and microphone are logged only if you opt in. Optional [sunnylink](https://community.sunnypilot.ai/t/sunnylink-connected-services/3707) services require separate consent.

By using this software, you understand that use of this software or its related services will generate certain types of user data, which may be logged and stored at the sole discretion of comma. By accepting this agreement, you grant an irrevocable, perpetual, worldwide right to comma for the use of this data.

## Licensing

MIT License — see [`LICENSE.md`](LICENSE.md). Includes code derived from [openpilot by comma.ai](https://github.com/commaai/openpilot), whose required notice is reproduced below:

> openpilot is released under the MIT license. Some parts of the software are released under other licenses as specified.
>
> Any user of this software shall indemnify and hold harmless Comma.ai, Inc. and its directors, officers, employees, agents, stockholders, affiliates, subcontractors and customers from and against all allegations, claims, actions, suits, demands, damages, liabilities, obligations, losses, settlements, judgments, costs and expenses (including without limitation attorneys’ fees and costs) which arise out of, relate to or result from any use of this software by user.
>
> **THIS IS ALPHA QUALITY SOFTWARE FOR RESEARCH PURPOSES ONLY. THIS IS NOT A PRODUCT.
> YOU ARE RESPONSIBLE FOR COMPLYING WITH LOCAL LAWS AND REGULATIONS.
> NO WARRANTY EXPRESSED OR IMPLIED.**
