#!/usr/bin/env python3
"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""


def generate():
  parts = []
  parts.append("""
VERSION ""


NS_ :
    NS_DESC_
    CM_
    BA_DEF_
    BA_
    VAL_
    CAT_DEF_
    CAT_
    FILTER
    BA_DEF_DEF_
    EV_DATA_
    ENVVAR_DATA_
    SGTYPE_
    SGTYPE_VAL_
    BA_DEF_SGTYPE_
    BA_SGTYPE_
    SIG_TYPE_REF_
    VAL_TABLE_
    SIG_GROUP_
    SIG_VALTYPE_
    SIGTYPE_VALTYPE_
    BO_TX_BU_
    BA_DEF_REL_
    BA_REL_
    BA_DEF_DEF_REL_
    BU_SG_REL_
    BU_EV_REL_
    BU_BO_REL_
    SG_MUL_VAL_

BS_:

BU_: XXX
    """)

  # two tracks per message, 32 total
  for a in range(0x210, 0x210 + 16):
    parts.append(f"""
BO_ {a} RADAR_TRACK_{a:x}: 32 RADAR
 SG_ CHECKSUM : 0|16@1+ (1,0) [0|65535] "" XXX
 SG_ COUNTER : 16|8@1+ (1,0) [0|255] "" XXX
 SG_ 1_STATE_ALT : 25|2@0+ (1,0) [0|3] "" XXX
 SG_ 1_MOTION_STATE : 29|3@0+ (1,0) [0|4] "" XXX
 SG_ 1_TRACK_QUALITY : 38|7@0+ (1,0) [0|127] "" XXX
 SG_ 1_AGE : 47|8@0+ (1,0) [0|255] "" XXX
 SG_ 1_COAST_AGE : 51|4@0+ (1,0) [0|15] "" XXX
 SG_ 1_STATE : 54|3@0+ (1,0) [0|7] "" XXX
 SG_ 1_RCS : 63|8@0- (1,0) [-128|127] "" XXX
 SG_ 1_LONG_DIST : 64|12@1+ (0.05,0) [0|204.75] "m" XXX
 SG_ 1_LAT_DIST : 76|12@1- (0.05,0) [-102.4|102.35] "m" XXX
 SG_ 1_REL_SPEED : 88|14@1- (0.01,0) [-81.92|81.91] "m/s" XXX
 SG_ 1_NEW_SIGNAL_4 : 102|2@1+ (1,0) [0|2] "" XXX
 SG_ 1_REL_LAT_SPEED : 104|13@1- (0.01,0) [-40.96|40.95] "m/s" XXX
 SG_ 1_REL_ACCEL : 118|10@1- (0.05,0) [-25.6|25.55] "m/s^2" XXX
 SG_ 1_NEW_SIGNAL_18 : 129|2@0+ (1,0) [0|1] "" XXX
 SG_ 1_OBJECT_ID : 135|6@0+ (1,0) [0|63] "" XXX
 SG_ 2_NEW_SIGNAL_18 : 137|2@0+ (1,0) [0|1] "" XXX
 SG_ 2_OBJECT_ID : 143|6@0+ (1,0) [0|63] "" XXX
 SG_ 2_STATE_ALT : 153|2@0+ (1,0) [0|3] "" XXX
 SG_ 2_MOTION_STATE : 157|3@0+ (1,0) [0|4] "" XXX
 SG_ 2_TRACK_QUALITY : 166|7@0+ (1,0) [0|127] "" XXX
 SG_ 2_AGE : 175|8@0+ (1,0) [0|255] "" XXX
 SG_ 2_COAST_AGE : 179|4@0+ (1,0) [0|15] "" XXX
 SG_ 2_STATE : 182|3@0+ (1,0) [0|7] "" XXX
 SG_ 2_RCS : 191|8@0- (1,0) [-128|127] "" XXX
 SG_ 2_LONG_DIST : 192|12@1+ (0.05,0) [0|204.75] "m" XXX
 SG_ 2_LAT_DIST : 204|12@1- (0.05,0) [-102.4|102.35] "m" XXX
 SG_ 2_REL_SPEED : 216|14@1- (0.01,0) [-81.92|81.91] "m/s" XXX
 SG_ 2_NEW_SIGNAL_4 : 230|2@1+ (1,0) [0|2] "" XXX
 SG_ 2_REL_LAT_SPEED : 232|13@1- (0.01,0) [-40.96|40.95] "m/s" XXX
 SG_ 2_REL_ACCEL : 246|10@1- (0.05,0) [-25.6|25.55] "m/s^2" XXX

VAL_ {a} 1_STATE_ALT 0 "EMPTY" 1 "TENTATIVE" 2 "MEASURED" 3 "COASTED" ;
VAL_ {a} 2_STATE_ALT 0 "EMPTY" 1 "TENTATIVE" 2 "MEASURED" 3 "COASTED" ;
VAL_ {a} 1_MOTION_STATE 0 "UNKNOWN" 1 "STATIONARY" 2 "MOVING" 3 "STOPPED" 4 "ONCOMING" ;
VAL_ {a} 2_MOTION_STATE 0 "UNKNOWN" 1 "STATIONARY" 2 "MOVING" 3 "STOPPED" 4 "ONCOMING" ;
VAL_ {a} 1_STATE 0 "EMPTY" 1 "TENTATIVE_1" 2 "TENTATIVE_2" 3 "MEASURED" 4 "COASTED" 7 "UNRESOLVED_TENTATIVE" ;
VAL_ {a} 2_STATE 0 "EMPTY" 1 "TENTATIVE_1" 2 "TENTATIVE_2" 3 "MEASURED" 4 "COASTED" 7 "UNRESOLVED_TENTATIVE" ;
    """)

  return {"hyundai_radar_210_21f.dbc": "".join(parts)}
