"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.cereal import custom, log

OpenpilotState = log.SelfdriveState.OpenpilotState
MADSState = custom.ModularAssistiveDrivingSystem.ModularAssistiveDrivingSystemState


def engagement_status(ss, ss_sp, onroad_evt) -> str:
  state = ss.state
  mads = ss_sp.mads
  mads_state = mads.state

  if state == OpenpilotState.preEnabled:
    return "override"

  if state == OpenpilotState.overriding:
    if not mads.available:
      return "override"

    if any(e.overrideLongitudinal for e in onroad_evt):
      return "override"

  if mads_state in (MADSState.paused, MADSState.overriding):
    return "override"

  # MADS specific statuses
  if not mads.available:
    return "engaged" if ss.enabled else "disengaged"

  if not mads.enabled and not ss.enabled:
    return "disengaged"

  if mads.enabled and ss.enabled:
    return "engaged"

  if mads.enabled:
    return "lat_only"

  if ss.enabled:
    return "long_only"

  return "disengaged"
