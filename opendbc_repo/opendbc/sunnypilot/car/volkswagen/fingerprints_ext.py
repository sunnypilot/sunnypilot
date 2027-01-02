"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from opendbc.car.structs import CarParams
from opendbc.car.volkswagen.values import CAR

Ecu = CarParams.Ecu

FW_VERSIONS_EXT = {
  CAR.VOLKSWAGEN_TRANSPORTER_T61: {
    (Ecu.engine, 0x7e0, None): [
      b'\xf1\x8705L906023KG\xf1\x892671',
    ],
    (Ecu.transmission, 0x7e1, None): [
      b'\xf1\x870DV300046D \xf1\x893701',
    ],
    (Ecu.fwdRadar, 0x757, None): [
      b'\xf1\x872Q0907572AA\xf1\x89X390',
    ],
  },
}
