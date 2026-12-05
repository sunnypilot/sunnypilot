import capnp
import functools
from typing import Any

from openpilot.cereal import custom
from opendbc.car import structs

_FIELDS = '__dataclass_fields__'  # copy of dataclasses._FIELDS


def is_dataclass(obj):
  """Similar to dataclasses.is_dataclass without instance type check checking"""
  return hasattr(obj, _FIELDS)


def _asdictref_inner(obj) -> dict[str, Any] | Any:
  if is_dataclass(obj):
    ret = {}
    for field in getattr(obj, _FIELDS):  # similar to dataclasses.fields()
      ret[field] = _asdictref_inner(getattr(obj, field))
    return ret
  elif isinstance(obj, (tuple, list)):
    return type(obj)(_asdictref_inner(v) for v in obj)
  else:
    return obj


def asdictref(obj) -> dict[str, Any]:
  """
  Similar to dataclasses.asdict without recursive type checking and copy.deepcopy
  Note that the resulting dict will contain references to the original struct as a result
  """
  if not is_dataclass(obj):
    raise TypeError("asdictref() should be called on dataclass instances")

  return _asdictref_inner(obj)


def convert_to_capnp(struct: structs.CarParamsSP | structs.CarStateSP) -> capnp.lib.capnp._DynamicStructBuilder:
  struct_dict = asdictref(struct)

  if isinstance(struct, structs.CarParamsSP):
    struct_capnp = custom.CarParamsSP.new_message(**struct_dict)
  elif isinstance(struct, structs.CarStateSP):
    struct_capnp = custom.CarStateSP.new_message(**struct_dict)
  else:
    raise ValueError(f"Unsupported struct type: {type(struct)}")

  return struct_capnp


def _live_fields(cls) -> tuple[str, ...]:
  return tuple(f for f in getattr(cls, _FIELDS) if not f.endswith('DEPRECATED'))


_MADS_FIELDS = _live_fields(structs.ModularAssistiveDrivingSystem)
_LEAD_FIELDS = _live_fields(structs.LeadData)
_ICBM_FIELDS = _live_fields(structs.IntelligentCruiseButtonManagement)


def _from_reader(cls, fields: tuple[str, ...], reader, enum_fields: tuple[str, ...] = ()):
  values = {f: getattr(reader, f) for f in fields}
  for f in enum_fields:
    values[f] = str(values[f])
  return cls(**values)


# leads change at radarState rate (20 Hz) but card converts at 100 Hz; cached objects are shared, never mutate them
@functools.lru_cache(maxsize=4)
def _lead_from_bytes(data: bytes) -> structs.LeadData:
  with custom.LeadData.from_bytes(data) as lead:
    return _from_reader(structs.LeadData, _LEAD_FIELDS, lead)


def convert_carControlSP(struct: capnp.lib.capnp._DynamicStructReader) -> structs.CarControlSP:
  # 100 Hz in card: read fields directly, to_dict() alone costs more than the whole conversion
  return structs.CarControlSP(
    mads=_from_reader(structs.ModularAssistiveDrivingSystem, _MADS_FIELDS, struct.mads, ('state',)),
    params=[p.to_dict() for p in struct.params],
    leadOne=_lead_from_bytes(struct.leadOne.as_builder().to_bytes()),
    leadTwo=_lead_from_bytes(struct.leadTwo.as_builder().to_bytes()),
    intelligentCruiseButtonManagement=_from_reader(structs.IntelligentCruiseButtonManagement, _ICBM_FIELDS,
                                                   struct.intelligentCruiseButtonManagement, ('state', 'sendButton')),
  )
