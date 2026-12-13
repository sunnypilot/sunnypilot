from openpilot.cereal import custom
from opendbc.car.structs import car
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.helpers import set_speed_limit_assist_availability


def test_auto_mode_is_downgraded_for_unsupported_cars():
  class ParamsStub:
    mode = int(Mode.auto)

    def get_bool(self, key):
      return False

    def get(self, key, return_default=False):
      return self.mode

    def put(self, key, value, block=False):
      self.mode = value

  params = ParamsStub()
  cp = car.CarParams(brand="rivian", openpilotLongitudinalControl=True)
  cp_sp = custom.CarParamsSP()

  assert not set_speed_limit_assist_availability(cp, cp_sp, params)
  assert params.mode == int(Mode.warning)
