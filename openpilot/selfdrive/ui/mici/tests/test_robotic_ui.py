"""Tests for the MICI robotic character: cues, props, priorities, springs and blink."""
from contextlib import ExitStack
import math
import random
from unittest import mock

from openpilot.cereal import log
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.mici.onroad.alert_renderer import Alert
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.expressions import (
  DrivingSnapshot,
  GrooveStyle,
  IdleAction,
  MotionScheduler,
  PALETTE,
  RoboticMood,
  RoboticMoodEngine,
  STANDSTILL_POUT_DELAY,
  STANDSTILL_SLEEPY_DELAY,
  display_speed_and_set_speed,
)
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.music_analyzer import MusicState
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.props import headphone_anchor, nightcap_geometry
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic.scene import (
  EyeGlyph,
  MouthGlyph,
  Pose,
  Spring,
  SpringBus,
  volume_preserving,
)
from openpilot.selfdrive.ui.ui_state import UIStatus

AlertStatus = log.SelfdriveState.AlertStatus


def _music(**kwargs) -> MusicState:
  base = {"is_music": True, "confidence": 0.85, "beat_pulse": 0.7, "groove_phase": 1.2, "bpm": 120.0, "energy": 0.7}
  base.update(kwargs)
  return MusicState(**base)


class TestCharacterCues(OpenpilotTestCase):
  def _engine(self) -> RoboticMoodEngine:
    return RoboticMoodEngine(rng=random.Random(42))

  def test_engage_happy_then_speed_then_cruising(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=True, engaged=False, status=UIStatus.DISENGAGED, v_ego=20.0)
    pose = engine.update(snap, now=10.0)
    assert engine.mood == RoboticMood.IDLE_CURIOUS
    assert pose.color == PALETTE["disengaged"]

    snap_eng = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, v_ego=25.0, set_speed_kph=100.0)
    pose = engine.update(snap_eng, now=11.0)
    assert engine.mood == RoboticMood.HAPPY_ENGAGE
    assert pose.glyph == EyeGlyph.CRESCENT
    assert pose.color == PALETTE["engaged"]

    engine.update(snap_eng, now=12.2)
    assert engine.mood == RoboticMood.SPEED_DISPLAY
    assert engine.showing_speed is True

    pose = engine.update(snap_eng, now=15.0)
    assert engine.mood == RoboticMood.CRUISING_HAPPY
    assert engine.showing_speed is False
    assert pose.color == PALETTE["engaged"]

  def test_critical_alert_beats_every_cue(self):
    engine = self._engine()
    engine.trigger_love(now=10.0)
    engine.trigger_speed_peek(now=10.0)
    alert = Alert("TAKE CONTROL IMMEDIATELY", "Steering Required", status=AlertStatus.critical)
    snap = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, reverse=True, alert=alert)

    pose = engine.update(snap, now=10.1)
    assert engine.mood == RoboticMood.CRITICAL
    assert pose.glyph == EyeGlyph.LASER_ALERT
    assert pose.color == PALETTE["critical"]
    assert pose.lid_top > 0.2
    assert abs(pose.slant) > 10.0
    assert pose.headphones == 0.0
    assert engine.showing_speed is False

  def test_distracted_turns_to_look_at_the_driver(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, dm_alert_level=1)
    pose = engine.update(snap, now=20.0)
    assert engine.mood == RoboticMood.DISTRACTED
    assert pose.color == PALETTE["prompt"]
    assert pose.mouth == MouthGlyph.FROWN
    assert abs(pose.gaze_x) < 12.0
    assert pose.eye_h > 112.0

  def test_hard_decel_triggers_star_eyes(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, a_ego=-3.8)
    pose = engine.update(snap, now=30.0)
    assert engine.mood == RoboticMood.STARTLED_STARS
    assert pose.glyph == EyeGlyph.STAR
    assert pose.mouth == MouthGlyph.SURPRISED

  def test_reverse_flips_the_face_upside_down(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, v_ego=3.0, reverse=True)
    pose = engine.update(snap, now=10.0)
    assert engine.mood == RoboticMood.REVERSE
    assert pose.flip == 1.0
    assert pose.color == PALETTE["reverse"]
    assert pose.glyph == EyeGlyph.CRESCENT
    assert pose.mouth == MouthGlyph.BIG_GRIN
    assert pose.hearts > 0.0

    forward = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, v_ego=3.0)
    pose = engine.update(forward, now=11.0)
    assert engine.mood != RoboticMood.REVERSE
    assert pose.flip == 0.0

  def test_music_drops_headphones_on(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=True, engaged=False, status=UIStatus.DISENGAGED, v_ego=25.0, music=_music())
    engine.update(snap, now=10.0)
    pose = engine.update(snap, now=11.0)
    assert engine.mood == RoboticMood.MUSIC_GROOVE
    assert pose.headphones == 1.0
    assert pose.notes == 1.0
    assert 100.0 <= pose.eye_w <= 120.0

    alerted = DrivingSnapshot(
      started=True, engaged=False, status=UIStatus.DISENGAGED, v_ego=25.0, music=_music(),
      alert=Alert("Pay Attention", "Eyes on road", status=AlertStatus.userPrompt),
    )
    pose = engine.update(alerted, now=11.5)
    assert engine.mood == RoboticMood.USER_PROMPT
    assert pose.headphones == 0.0
    assert pose.notes == 0.0

  def test_standstill_ladder_pout_then_nightcap_then_zzz(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, standstill=True)
    engine.update(snap, now=100.0)
    engine.update(snap, now=105.0)
    assert engine.mood == RoboticMood.CRUISING_HAPPY

    pose = engine.update(snap, now=100.0 + STANDSTILL_POUT_DELAY + 1.0)
    assert engine.mood == RoboticMood.POUT_STANDSTILL
    assert pose.mouth == MouthGlyph.FROWN
    assert pose.nightcap == 0.0

    pose = engine.update(snap, now=100.0 + STANDSTILL_SLEEPY_DELAY + 1.0)
    assert engine.mood == RoboticMood.SLEEPY
    assert pose.nightcap == 1.0
    assert pose.zzz == 0.0
    assert pose.glyph == EyeGlyph.CRESCENT

    pose = engine.update(snap, now=100.0 + STANDSTILL_SLEEPY_DELAY + 21.0)
    assert pose.zzz == 1.0

  def test_lane_change_and_blind_spot_lean(self):
    engine = self._engine()
    snap_lc = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, pre_lane_change_left=True)
    pose = engine.update(snap_lc, now=40.0)
    assert engine.mood == RoboticMood.LANE_CHANGE
    assert pose.glyph == EyeGlyph.ARROW_LEFT
    assert pose.gaze_x < 0
    assert pose.lean < 0

    snap_bsm = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, right_blinker=True, right_blindspot=True)
    pose = engine.update(snap_bsm, now=41.0)
    assert engine.mood == RoboticMood.BLIND_SPOT
    assert pose.gaze_x > 0
    assert pose.blind_spot_side == 1
    assert pose.edge_glow == 1.0
    assert pose.arrow == 1.0

  def test_blind_spot_respects_the_setting(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, v_ego=20.0,
                           right_blinker=True, right_blindspot=True, blind_spot_enabled=False)
    pose = engine.update(snap, now=42.0)
    assert engine.mood == RoboticMood.TURN_SIGNAL
    assert pose.blind_spot_side == 0
    assert pose.edge_glow == 0.0

  def test_music_props_survive_other_cues(self):
    engine = self._engine()
    blinker = DrivingSnapshot(started=True, engaged=False, status=UIStatus.DISENGAGED, v_ego=18.0,
                              left_blinker=True, music=_music())
    engine.update(blinker, now=20.0)
    pose = engine.update(blinker, now=21.0)
    assert engine.mood == RoboticMood.TURN_SIGNAL
    assert pose.headphones > 0.8
    assert pose.notes > 0.8
    assert pose.beat > 0.5

    engage = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, v_ego=25.0, music=_music())
    engine.update(engage, now=22.0)
    pose = engine.update(engage, now=23.0)
    assert engine.mood in (RoboticMood.HAPPY_ENGAGE, RoboticMood.SPEED_DISPLAY)
    assert pose.headphones > 0.8

  def test_alerts_strip_the_music_props(self):
    engine = self._engine()
    music = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, v_ego=25.0, music=_music())
    engine.update(music, now=30.0)
    pose = engine.update(music, now=31.0)
    assert pose.headphones > 0.8

    alert = Alert("TAKE CONTROL IMMEDIATELY", "Steering Required", status=AlertStatus.critical)
    snap = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, v_ego=25.0,
                           music=_music(), alert=alert)
    engine.update(snap, now=31.2)
    pose = engine.update(snap, now=31.6)
    assert engine.mood == RoboticMood.CRITICAL
    assert pose.headphones < 0.3
    assert pose.notes < 0.3

  def test_music_props_hidden_when_offroad(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=False, engaged=False, status=UIStatus.DISENGAGED, music=_music())
    engine.update(snap, now=50.0)
    pose = engine.update(snap, now=51.0)
    assert engine.mood == RoboticMood.SLEEPY
    assert pose.headphones < 0.3
    assert pose.notes < 0.3

  def test_blind_spot_outranks_turn_signal(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=True, engaged=False, status=UIStatus.DISENGAGED, v_ego=25.0,
                           left_blinker=True, left_blindspot=True)
    pose = engine.update(snap, now=40.0)
    assert engine.mood == RoboticMood.BLIND_SPOT
    assert pose.edge_glow > 0.0

  def test_turn_signal_leans_toward_the_blinker(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=True, engaged=False, status=UIStatus.DISENGAGED, v_ego=15.0, left_blinker=True)
    pose = engine.update(snap, now=50.0)
    assert engine.mood == RoboticMood.TURN_SIGNAL
    assert pose.gaze_x < 0
    assert pose.tilt < 0
    assert pose.arrow == 1.0

  def test_non_critical_alert_pulls_the_gaze_to_the_top_left(self):
    engine = self._engine()
    alert = Alert("Pay Attention", "Eyes on road", status=AlertStatus.normal)
    snap = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, v_ego=20.0, alert=alert)
    engine.update(snap, now=70.0)
    pose = engine.update(snap, now=70.2)
    assert engine.mood not in (RoboticMood.CRITICAL, RoboticMood.DISTRACTED)
    assert pose.gaze_x < -15.0
    assert pose.gaze_y < -12.0

  def test_flip_animates_instead_of_snapping(self):
    bus = SpringBus()
    target = Pose(flip=1.0)
    quarter = bus.step(target, 0.10)
    assert 0.02 < quarter.flip < 0.98
    for _ in range(120):
      pose = bus.step(target, 1.0 / 60.0)
    assert abs(pose.flip - 1.0) < 0.05

  def test_pitch_rate_bounces_the_face(self):
    engine = self._engine()
    up = DrivingSnapshot(started=True, engaged=False, status=UIStatus.DISENGAGED, pitch_rate=0.6)
    down = DrivingSnapshot(started=True, engaged=False, status=UIStatus.DISENGAGED, pitch_rate=-0.6)
    pose_up = engine.update(up, now=60.0)
    pose_down = engine.update(down, now=60.0)
    assert pose_up.gaze_y - pose_down.gaze_y > 5.0

  def test_headphones_and_nightcap_stay_on_screen(self):
    cup_off, cup_y, crown_y = headphone_anchor(120.0, 108.0, 112.0, 166.0)
    # cups sit at the eyes' outer edge, the band crown clears the eye tops, both fit the panel
    assert cup_off < 166.0 / 2.0 + 108.0 / 2.0
    assert crown_y < 120.0 - 112.0 / 2.0 - 10.0
    assert 0.0 < cup_y < 240.0
    _, tip_y = nightcap_geometry(56.0, 1.0)
    assert 0.0 < tip_y < 56.0

  def test_groove_feeds_the_beat_to_props(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=True, engaged=False, status=UIStatus.DISENGAGED, v_ego=25.0,
                           music=_music(beat_pulse=0.9))
    engine.update(snap, now=10.0)
    pose = engine.update(snap, now=10.2)
    assert engine.mood == RoboticMood.MUSIC_GROOVE
    assert 0.85 <= pose.beat <= 0.95

  def test_set_speed_change_still_shows_the_visual(self):
    engine = self._engine()
    snap1 = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, v_ego=25.0, set_speed_kph=100.0)
    engine.update(snap1, now=10.0)
    engine.update(snap1, now=15.0)
    assert engine.showing_speed is False

    snap2 = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, v_ego=25.0, set_speed_kph=110.0)
    engine.update(snap2, now=16.0)
    assert engine.mood == RoboticMood.SPEED_DISPLAY
    assert engine.showing_speed is True
    assert engine.speed_reason == "set_speed"

  def test_mads_uses_warm_peach_palette(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=True, engaged=True, status=UIStatus.LAT_ONLY, v_ego=18.0)
    engine.update(snap, now=10.0)
    pose = engine.update(snap, now=15.0)
    assert pose.color == PALETTE["lat_only"]

  def test_display_speed_conversion(self):
    snap_mph = DrivingSnapshot(v_ego=26.8224, set_speed_kph=100.0, is_metric=False)
    cur, set_s = display_speed_and_set_speed(snap_mph)
    assert cur == 60
    assert set_s == 62

    snap_kph = DrivingSnapshot(v_ego=27.7778, set_speed_kph=100.0, is_metric=True)
    cur, set_s = display_speed_and_set_speed(snap_kph)
    assert cur == 100
    assert set_s == 100

  def test_continuous_motion_never_freezes(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=True, engaged=False, status=UIStatus.DISENGAGED)
    p1 = engine.update(snap, now=40.0)
    p2 = engine.update(snap, now=40.5)
    assert (p1.gaze_y != p2.gaze_y) or (p1.gaze_x != p2.gaze_x) or (p1.tilt != p2.tilt)


class TestCentrifugalSquish(OpenpilotTestCase):
  def _engine(self) -> RoboticMoodEngine:
    return RoboticMoodEngine(rng=random.Random(7))

  def test_low_speed_turn_stays_calm(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, v_ego=5.0, yaw_rate=0.25)
    engine.update(snap, now=10.0)
    pose = engine.update(snap, now=15.0)
    assert pose.squish == 0.0
    assert engine.mood == RoboticMood.CRUISING_HAPPY

  def test_high_speed_right_turn_pushes_left(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=True, engaged=False, status=UIStatus.DISENGAGED, v_ego=24.0, yaw_rate=0.19)
    pose = engine.update(snap, now=16.0)
    assert engine.mood == RoboticMood.SHARP_TURN
    assert pose.squish < -0.65
    assert pose.mouth == MouthGlyph.SURPRISED

  def test_high_speed_left_turn_pushes_right(self):
    engine = self._engine()
    snap = DrivingSnapshot(started=True, engaged=False, status=UIStatus.DISENGAGED, v_ego=24.0, yaw_rate=-0.19)
    pose = engine.update(snap, now=17.0)
    assert engine.mood == RoboticMood.SHARP_TURN
    assert pose.squish > 0.65


class TestBlink(OpenpilotTestCase):
  def test_blink_is_eased_and_never_fully_closes(self):
    engine = RoboticMoodEngine(rng=random.Random(3))
    snap = DrivingSnapshot(started=True, engaged=False, status=UIStatus.DISENGAGED, v_ego=20.0)
    engine.update(snap, now=10.0)
    engine.trigger_blink(now=10.0)

    peak = engine.update(snap, now=10.08)
    closed = peak.lid_top + peak.lid_bottom
    assert 0.10 < closed <= 0.92 + 1e-6

    quarter = engine.update(snap, now=10.02)
    assert 0.0 < quarter.lid_top + quarter.lid_bottom < closed

    open_again = engine.update(snap, now=10.6)
    assert open_again.lid_top + open_again.lid_bottom < 0.05


class TestRendererWiring(OpenpilotTestCase):
  def test_prop_channels_reach_the_draw_calls(self):
    from openpilot.selfdrive.ui.sunnypilot.mici.onroad.robotic import face_renderer as fr

    renderer = fr.ProceduralFaceRenderer()
    pose = Pose(mouth=MouthGlyph.SMILE, headphones=1.0, nightcap=1.0, notes=1.0, hearts=1.0,
                zzz=1.0, edge_glow=1.0, blind_spot_side=1, arrow=1.0, blinker_side=-1,
                speed_lines=1.0, beat=0.6)
    rect = mock.MagicMock(x=0.0, y=0.0, width=536.0, height=240.0)
    fake_rl = mock.MagicMock()
    fake_rl.get_time.return_value = 10.0
    fake_rl.Color.side_effect = lambda *args: tuple(args)

    names = ["draw_headphones", "draw_nightcap", "draw_floating_notes", "draw_floating_hearts",
             "draw_floating_zzz", "draw_edge_glow", "draw_speed_lines"]
    with ExitStack() as stack:
      stack.enter_context(mock.patch.object(fr, "rl", fake_rl))
      eye = stack.enter_context(mock.patch.object(fr.ProceduralFaceRenderer, "_draw_eye"))
      mouth = stack.enter_context(mock.patch.object(fr.ProceduralFaceRenderer, "_draw_mouth"))
      spies = {name: stack.enter_context(mock.patch.object(fr, name)) for name in names}
      renderer.render(rect, pose)

    assert eye.call_count == 2
    assert mouth.call_count == 1
    assert all(call.args[8] == EyeGlyph.ARROW_LEFT for call in eye.call_args_list)
    headphone_calls = spies["draw_headphones"].call_args_list
    assert len(headphone_calls) == 2
    assert all(call.args[5] > 0.99 for call in headphone_calls)
    assert spies["draw_nightcap"].call_args.args[3] > 0.99
    assert spies["draw_floating_notes"].call_args.args[1] > 0.99
    assert abs(spies["draw_floating_notes"].call_args.args[4] - 0.6) < 1e-6
    assert spies["draw_floating_hearts"].call_args.args[2] > 0.99
    assert spies["draw_floating_zzz"].call_args.args[2] > 0.99
    assert spies["draw_edge_glow"].call_args.args[1] == 1
    assert spies["draw_speed_lines"].call_args.args[2] > 0.99


class TestMotionPrimitives(OpenpilotTestCase):
  def test_spring_converges_with_controlled_overshoot(self):
    spring = Spring(0.0, omega=26.0, zeta=0.62)
    peak = 0.0
    for _ in range(90):
      peak = max(peak, spring.step(1.0, 1.0 / 60.0))
    assert abs(spring.value - 1.0) < 0.03
    assert 1.0 < peak < 1.30

  def test_fixed_substep_makes_motion_frame_rate_independent(self):
    a = Spring(0.0, omega=26.0, zeta=0.62)
    b = Spring(0.0, omega=26.0, zeta=0.62)
    for _ in range(10):
      a.step(1.0, 1.0 / 60.0)
    for _ in range(20):
      b.step(1.0, 1.0 / 120.0)
    assert abs(a.value - b.value) < 1e-9

  def test_squash_preserves_volume(self):
    for sx in (0.8, 0.95, 1.0, 1.2):
      assert abs(sx * volume_preserving(sx) - 1.0) < 1e-9

  def test_bus_smooths_and_copies_discrete_channels(self):
    bus = SpringBus()
    target = Pose(eye_w=140.0, glyph=EyeGlyph.STAR, mouth=MouthGlyph.SURPRISED, color=(10, 20, 30))
    out = bus.step(target, 1.0 / 60.0)
    assert out.eye_w > 104.0
    assert out.eye_w < 140.0
    assert out.glyph == EyeGlyph.STAR
    assert out.mouth == MouthGlyph.SURPRISED
    for _ in range(120):
      out = bus.step(target, 1.0 / 60.0)
    assert abs(out.eye_w - 140.0) < 1.0


class TestSchedulerAndIdle(OpenpilotTestCase):
  def test_scheduler_respects_cooldown_and_no_repeat(self):
    scheduler = MotionScheduler(["a", "b", "c"], random.Random(11), cooldown=10.0)
    picks = [scheduler.pick(t) for t in (0.0, 0.5, 1.0, 1.5, 2.0)]
    for i in range(1, len(picks)):
      assert picks[i] != picks[i - 1]

  def test_idle_produces_varied_actions(self):
    engine = RoboticMoodEngine(rng=random.Random(5))
    snap = DrivingSnapshot(started=True, engaged=True, status=UIStatus.ENGAGED, v_ego=20.0)
    seen: set[IdleAction] = set()
    t = 100.0
    for _ in range(600):
      t += 0.1
      engine.update(snap, now=t)
      if engine.idle_action is not IdleAction.NONE:
        seen.add(engine.idle_action)
    assert len(seen) >= 3

  def test_music_groove_phase_drives_pose_symmetrically(self):
    engine = RoboticMoodEngine(rng=random.Random(9))
    engine._groove_style = GrooveStyle.SIDE_SWAY
    engine._groove_switch_at = 1e18
    poses: list[Pose] = []
    for i in range(40):
      phase = i * math.tau / 20.0
      snap = DrivingSnapshot(started=True, engaged=False, status=UIStatus.DISENGAGED, v_ego=25.0,
                             music=_music(groove_phase=phase, beat_pulse=0.0))
      poses.append(engine.update(snap, now=10.0 + i * 0.05))
    assert min(p.gaze_x for p in poses) < -3.0
    assert max(p.gaze_x for p in poses) > 3.0
