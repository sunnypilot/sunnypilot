"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from enum import IntEnum

from openpilot.common.params import UnknownKeyName
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.cruise_sub_layouts.speed_limit_settings import SpeedLimitSettingsLayout
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.multilang import tr, tr_noop
from openpilot.system.ui.sunnypilot.widgets.list_view import toggle_item_sp, option_item_sp, simple_button_item_sp
from openpilot.system.ui.widgets import Widget
from openpilot.system.ui.widgets.scroller_tici import Scroller


class PanelType(IntEnum):
  CRUISE = 0
  SLA = 1


ICBM_DESC = tr_noop("When enabled, sunnypilot will attempt to manage the built-in cruise control buttons " +
                    "by emulating button presses for limited longitudinal control.")
ICMB_UNAVAILABLE = tr_noop("Intelligent Cruise Button Management is currently unavailable on this platform.")
ICMB_UNAVAILABLE_LONG_AVAILABLE = tr_noop("Disable the sunnypilot Longitudinal Control (alpha) toggle to allow Intelligent Cruise Button Management.")
ICMB_UNAVAILABLE_LONG_UNAVAILABLE = tr_noop("sunnypilot Longitudinal Control is the default longitudinal control for this platform.")

ACC_ENABLED_DESCRIPTION = tr_noop("Enable custom Short & Long press increments for cruise speed increase/decrease.")
ACC_NOLONG_DESCRIPTION = tr_noop("This feature can only be used with sunnypilot longitudinal control enabled.")
ACC_PCMCRUISE_DISABLED_DESCRIPTION = tr_noop("This feature is not supported on this platform due to vehicle limitations.")
ONROAD_ONLY_DESCRIPTION = tr_noop("Start the vehicle to check vehicle compatibility.")


class CruiseLayout(Widget):
  def __init__(self):
    super().__init__()
    self._current_panel = PanelType.CRUISE
    self._speed_limit_layout = SpeedLimitSettingsLayout(lambda: self._set_current_panel(PanelType.CRUISE))

    items = self._initialize_items()
    self._scroller = Scroller(items, line_separator=True, spacing=0)

  def _initialize_items(self):

    self.icbm_toggle = toggle_item_sp(
      title=tr("Intelligent Cruise Button Management (ICBM) (Alpha)"),
      description="",
      param="IntelligentCruiseButtonManagement")

    self.scc_v_toggle = toggle_item_sp(
      title=tr("Smart Cruise Control - Vision"),
      description=tr("Use vision path predictions to estimate the appropriate speed to drive through turns ahead."),
      param="SmartCruiseControlVision")

    self.scc_m_toggle = toggle_item_sp(
      title=tr("Smart Cruise Control - Map"),
      description=tr("Use map data to estimate the appropriate speed to drive through turns ahead."),
      param="SmartCruiseControlMap")

    self.route_toggle_available = self._param_available("SmartCruiseControlRoute")
    self.route_factor_available = self._param_available("RouteCurveSpeedFactor")
    self.route_lookahead_available = self._param_available("RouteCurveLookaheadFactor")
    self.route_preview_delay_available = self._param_available("RouteCurvePreviewDelay")
    self.scc_route_toggle = None
    self.route_curve_factor = None
    self.route_curve_lookahead = None
    self.route_curve_preview_delay = None
    if self.route_toggle_available:
      self.scc_route_toggle = toggle_item_sp(
        title=tr("Smart Cruise Control - Route"),
        description=tr("Use the route preview target: the lower of the route curve target and available route speed-limit projection."),
        param="SmartCruiseControlRoute")
    if self.route_factor_available:
      self.route_curve_factor = option_item_sp(
        title=tr("Route Curve Speed Modifier"),
        param="RouteCurveSpeedFactor",
        min_value=10,
        max_value=200,
        value_change_step=5,
        label_callback=lambda value: f"{value / 100:.2f}×",
        description=tr("Scales the curve speed target. Lateral acceleration changes with the square of this value; 1.00× is baseline."),
      )
    if self.route_lookahead_available:
      self.route_curve_lookahead = option_item_sp(
        title=tr("Curve Braking Lookahead"),
        param="RouteCurveLookaheadFactor",
        min_value=50,
        max_value=200,
        value_change_step=10,
        label_callback=lambda value: f"{value / 100:.2f}×",
        description=tr("Scales how early route curves affect the speed target. 1.00× is baseline; higher values start slowing earlier."),
      )
    if self.route_preview_delay_available:
      self.route_curve_preview_delay = option_item_sp(
        title=tr("Curve Target Lead Time"),
        param="RouteCurvePreviewDelay",
        min_value=0,
        max_value=80,
        value_change_step=1,
        label_callback=lambda value: f"{value / 10:.1f} s",
        description=tr("Advance the curve target by current speed multiplied by this delay. "
                       + "After the curve minimum, the curve cap releases to the mapd limit."),
      )

    self.custom_acc_toggle = toggle_item_sp(
      title=tr("Custom ACC Speed Increments"),
      description="",
      param="CustomAccIncrementsEnabled",
      callback=self._on_custom_acc_toggle)

    self.custom_acc_short_increment = option_item_sp(
      title=tr("Short Press Increment"),
      param="CustomAccShortPressIncrement",
      min_value=1, max_value=10, value_change_step=1,
      inline=True)

    self.custom_acc_long_increment = option_item_sp(
      title=tr("Long Press Increment"),
      param="CustomAccLongPressIncrement",
      value_map={1: 1, 2: 5, 3: 10},
      min_value=1, max_value=3, value_change_step=1,
      inline=True)

    self.sla_settings_button = simple_button_item_sp(
      button_text=lambda: tr("Speed Limit"),
      button_width=800,
      callback=lambda: self._set_current_panel(PanelType.SLA)
    )

    items = [
      self.icbm_toggle,
      self.scc_v_toggle,
      self.scc_m_toggle,
      *([self.scc_route_toggle] if self.scc_route_toggle is not None else []),
      *([self.route_curve_factor] if self.route_curve_factor is not None else []),
      *([self.route_curve_lookahead] if self.route_curve_lookahead is not None else []),
      *([self.route_curve_preview_delay] if self.route_curve_preview_delay is not None else []),
      self.custom_acc_toggle,
      self.custom_acc_short_increment,
      self.custom_acc_long_increment,
      self.sla_settings_button,
    ]
    return items

  def _render(self, rect):
    if self._current_panel == PanelType.SLA:
      self._speed_limit_layout.render(rect)
    else:
      self._scroller.render(rect)

  def show_event(self):
    self._set_current_panel(PanelType.CRUISE)
    self._scroller.show_event()
    self.icbm_toggle.show_description(True)
    self.custom_acc_toggle.show_description(True)

  @staticmethod
  def _param_available(key: str) -> bool:
    try:
      ui_state.params.check_key(key)
      return True
    except UnknownKeyName:
      return False

  def _set_current_panel(self, panel: PanelType):
    self._current_panel = panel
    if panel == PanelType.SLA:
      self._speed_limit_layout.show_event()

  def _update_state(self):
    super()._update_state()

    if ui_state.CP is not None and ui_state.CP_SP is not None:
      has_icbm = ui_state.has_icbm
      has_long = ui_state.has_longitudinal_control

      if ui_state.CP_SP.intelligentCruiseButtonManagementAvailable and not has_long:
        self.icbm_toggle.action_item.set_enabled(ui_state.is_offroad())
        self.icbm_toggle.set_description(tr(ICBM_DESC))
      else:
        ui_state.params.remove("IntelligentCruiseButtonManagement")
        self.icbm_toggle.action_item.set_enabled(False)

        long_desc = ICMB_UNAVAILABLE
        if has_long:
          if ui_state.CP.alphaLongitudinalAvailable:
            long_desc += " " + ICMB_UNAVAILABLE_LONG_AVAILABLE
          else:
            long_desc += " " + ICMB_UNAVAILABLE_LONG_UNAVAILABLE

        new_desc = "<b>" + tr(long_desc) + "</b>\n\n" + tr(ICBM_DESC)
        if self.icbm_toggle.description != new_desc:
          self.icbm_toggle.set_description(new_desc)
          self.icbm_toggle.show_description(True)

      if has_long or has_icbm:
        self.custom_acc_toggle.action_item.set_enabled(((has_long and not ui_state.CP.pcmCruise) or has_icbm) and ui_state.is_offroad())
        self.scc_v_toggle.action_item.set_enabled(True)
        self.scc_m_toggle.action_item.set_enabled(True)
        if self.scc_route_toggle is not None:
          self.scc_route_toggle.action_item.set_enabled(True)
        if self.route_curve_factor is not None:
          self.route_curve_factor.action_item.set_enabled(True)
        if self.route_curve_lookahead is not None:
          self.route_curve_lookahead.action_item.set_enabled(True)
        if self.route_curve_preview_delay is not None:
          self.route_curve_preview_delay.action_item.set_enabled(True)
      else:
        ui_state.params.remove("CustomAccIncrementsEnabled")
        ui_state.params.remove("SmartCruiseControlVision")
        ui_state.params.remove("SmartCruiseControlMap")
        if self.route_toggle_available:
          ui_state.params.remove("SmartCruiseControlRoute")
        self.custom_acc_toggle.action_item.set_enabled(False)
        self.scc_v_toggle.action_item.set_enabled(False)
        self.scc_m_toggle.action_item.set_enabled(False)
        if self.scc_route_toggle is not None:
          self.scc_route_toggle.action_item.set_enabled(False)
        if self.route_curve_factor is not None:
          self.route_curve_factor.action_item.set_enabled(False)
        if self.route_curve_lookahead is not None:
          self.route_curve_lookahead.action_item.set_enabled(False)
        if self.route_curve_preview_delay is not None:
          self.route_curve_preview_delay.action_item.set_enabled(False)

    else:
      has_icbm = has_long = False
      self.icbm_toggle.action_item.set_enabled(False)
      if self.scc_route_toggle is not None:
        self.scc_route_toggle.action_item.set_enabled(True)
      if self.route_curve_factor is not None:
        self.route_curve_factor.action_item.set_enabled(True)
      if self.route_curve_lookahead is not None:
        self.route_curve_lookahead.action_item.set_enabled(True)
      if self.route_curve_preview_delay is not None:
        self.route_curve_preview_delay.action_item.set_enabled(True)
      self.icbm_toggle.set_description(tr(ONROAD_ONLY_DESCRIPTION))

    show_custom_acc_desc = False

    if ui_state.is_offroad():
      new_custom_acc_desc = tr(ONROAD_ONLY_DESCRIPTION)
      show_custom_acc_desc = True
    else:
      if has_long or has_icbm:
        if has_long and ui_state.CP is not None and ui_state.CP.pcmCruise:
          new_custom_acc_desc = tr(ACC_PCMCRUISE_DISABLED_DESCRIPTION)
          show_custom_acc_desc = True
        else:
          new_custom_acc_desc = tr(ACC_ENABLED_DESCRIPTION)
      else:
        new_custom_acc_desc = tr(ACC_NOLONG_DESCRIPTION)
        show_custom_acc_desc = True
        self.custom_acc_toggle.action_item.set_state(False)

    if self.custom_acc_toggle.description != new_custom_acc_desc:
      self.custom_acc_toggle.set_description(new_custom_acc_desc)
      if show_custom_acc_desc:
        self.custom_acc_toggle.show_description(True)

    self._on_custom_acc_toggle(self.custom_acc_toggle.action_item.get_state())
    if self.route_curve_factor is not None:
      self.route_curve_factor.set_visible(self.scc_route_toggle is not None and self.scc_route_toggle.action_item.get_state())
    if self.route_curve_lookahead is not None:
      self.route_curve_lookahead.set_visible(self.scc_route_toggle is not None and self.scc_route_toggle.action_item.get_state())
    if self.route_curve_preview_delay is not None:
      self.route_curve_preview_delay.set_visible(self.scc_route_toggle is not None and self.scc_route_toggle.action_item.get_state())

  def _on_custom_acc_toggle(self, state):
    self.custom_acc_short_increment.set_visible(state)
    self.custom_acc_long_increment.set_visible(state)
    self.custom_acc_short_increment.action_item.set_enabled(self.custom_acc_toggle.action_item.enabled)
    self.custom_acc_long_increment.action_item.set_enabled(self.custom_acc_toggle.action_item.enabled)
