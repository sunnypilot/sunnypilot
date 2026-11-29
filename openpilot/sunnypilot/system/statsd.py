#!/usr/bin/env python3
import base64
import json
import os
from decimal import Decimal

import zmq
import time
import uuid
from pathlib import Path
from collections import defaultdict
from datetime import datetime, UTC, date
from typing import NoReturn

from openpilot.common.params import Params
from openpilot.cereal.messaging import SubMaster
from openpilot.common.hardware.hw import Paths
from openpilot.common.swaglog import cloudlog
from openpilot.common.hardware import HARDWARE
from openpilot.common.utils import atomic_write
from openpilot.common.version import get_build_metadata
from openpilot.system.loggerd.config import STATS_DIR_FILE_LIMIT, STATS_SOCKET, STATS_FLUSH_TIME_S


class METRIC_TYPE:
  GAUGE = 'g'
  SAMPLE = 'sa'
  RAW = 'r'


class StatLog:
  def __init__(self):
    self.pid = None
    self.zctx = None
    self.sock = None
    self.stats_socket = STATS_SOCKET

  def connect(self) -> None:
    self.zctx = zmq.Context.instance() or zmq.Context()
    self.sock = self.zctx.socket(zmq.PUSH)
    self.sock.setsockopt(zmq.LINGER, 10)
    self.sock.connect(self.stats_socket)
    self.pid = os.getpid()

  def __del__(self):
    if self.sock is not None:
      self.sock.close()
    if self.zctx is not None:
      self.zctx.term()

  def _send(self, metric: str) -> None:
    if os.getpid() != self.pid:
      self.connect()
    assert self.sock is not None

    try:
      self.sock.send_string(metric, zmq.NOBLOCK)
    except zmq.error.Again:
      # drop :/
      pass

  def gauge(self, name: str, value: float) -> None:
    self._send(f"{name}:{value}|{METRIC_TYPE.GAUGE}")

  # Samples will be recorded in a buffer and at aggregation time,
  # statistical properties will be logged (mean, count, percentiles, ...)
  def sample(self, name: str, value: float):
    self._send(f"{name}:{value}|{METRIC_TYPE.SAMPLE}")


class StatLogSP(StatLog):
  def __init__(self, intercept=True):
    """
    Initializes the class instance with an optional parameter to determine
    if statistical logging should be configured or not.

    :param intercept: A boolean flag that indicates whether to initialize
        the `comma_statlog`. If True, the `comma_statlog` attribute is
        instantiated as a `StatLog` object. Defaults to True.
    """
    super().__init__()
    self.comma_statlog = StatLog() if intercept else None
    self.stats_socket = f"{STATS_SOCKET}_sp"

  def connect(self) -> None:
    super().connect()
    if self.comma_statlog:
      self.comma_statlog.connect()

  def __del__(self):
    # both connect on the one zmq.Context.instance(), and term() blocks while any socket on it is open:
    # close comma_statlog's socket before the shared context is terminated
    if self.comma_statlog and self.comma_statlog.sock is not None:
      self.comma_statlog.sock.close()
      self.comma_statlog.sock = None
      if self.comma_statlog.zctx is self.zctx:
        self.comma_statlog.zctx = None
    super().__del__()
    if self.comma_statlog:
      self.comma_statlog.__del__()

  def _send(self, metric: str) -> None:
    super()._send(metric)
    if self.comma_statlog:
      self.comma_statlog._send(metric)

  @staticmethod
  def default_converter(obj):
    if isinstance(obj, (datetime, date)):
      return obj.isoformat()
    if isinstance(obj, set):
      return list(obj)
    if isinstance(obj, Decimal):
      return float(obj)
    return str(obj)  # fallback for unknown types

  def raw(self, name: str, value: dict) -> None:
    encoded_dict = base64.b64encode(json.dumps(value, default=self.default_converter).encode("utf-8")).decode("utf-8")
    self._send(f"{name}:{encoded_dict}|{METRIC_TYPE.RAW}")


def main() -> NoReturn:
  dongle_id = Params().get("DongleId")
  def get_influxdb_line(measurement: str, value: float | dict[str, float],  timestamp: datetime, tags: dict) -> str:
    res = f"{measurement}"
    for k, v in tags.items():
      res += f",{k}={str(v)}"
    res += " "

    if not isinstance(value, dict):
      value = {'value': value}

    for k, v in value.items():
      res += f"{k}={v},"

    res += f"dongle_id=\"{dongle_id}\" {int(timestamp.timestamp() * 1e9)}\n"
    return res

  # open statistics socket
  ctx = zmq.Context.instance()
  sock = ctx.socket(zmq.PULL)
  sock.bind(STATS_SOCKET)

  STATS_DIR = Paths.stats_root()

  # initialize stats directory
  Path(STATS_DIR).mkdir(parents=True, exist_ok=True)

  build_metadata = get_build_metadata()

  # initialize tags
  tags = {
    'started': False,
    'version': build_metadata.openpilot.version,
    'branch': build_metadata.channel,
    'dirty': build_metadata.openpilot.is_dirty,
    'origin': build_metadata.openpilot.git_normalized_origin,
    'deviceType': HARDWARE.get_device_type(),
  }

  # subscribe to deviceState for started state
  sm = SubMaster(['deviceState'])

  idx = 0
  boot_uid = str(uuid.uuid4())[:8]
  last_flush_time = time.monotonic()
  gauges = {}
  samples: dict[str, list[float]] = defaultdict(list)
  try:
    while True:
      started_prev = sm['deviceState'].started
      sm.update()

      # Update metrics
      while True:
        try:
          metric = sock.recv_string(zmq.NOBLOCK)
          try:
            metric_type = metric.split('|')[1]
            metric_name = metric.split(':')[0]
            metric_value = float(metric.split('|')[0].split(':')[1])

            if metric_type == METRIC_TYPE.GAUGE:
              gauges[metric_name] = metric_value
            elif metric_type == METRIC_TYPE.SAMPLE:
              samples[metric_name].append(metric_value)
            else:
              cloudlog.event("unknown metric type", metric_type=metric_type)
          except Exception:
            cloudlog.event("malformed metric", metric=metric)
        except zmq.error.Again:
          break

      # flush when started state changes or after FLUSH_TIME_S
      if (time.monotonic() > last_flush_time + STATS_FLUSH_TIME_S) or (sm['deviceState'].started != started_prev):
        result = ""
        current_time = datetime.now(UTC)
        tags['started'] = sm['deviceState'].started

        for key, value in gauges.items():
          result += get_influxdb_line(f"gauge.{key}", value, current_time, tags)

        for key, values in samples.items():
          values.sort()
          sample_count = len(values)
          sample_sum = sum(values)

          stats = {
            'count': sample_count,
            'min': values[0],
            'max': values[-1],
            'mean': sample_sum / sample_count,
          }
          for percentile in [0.05, 0.5, 0.95]:
            value = values[int(round(percentile * (sample_count - 1)))]
            stats[f"p{int(percentile * 100)}"] = value

          result += get_influxdb_line(f"sample.{key}", stats, current_time, tags)

        # clear intermediate data
        gauges.clear()
        samples.clear()
        last_flush_time = time.monotonic()

        # check that we aren't filling up the drive
        if len(os.listdir(STATS_DIR)) < STATS_DIR_FILE_LIMIT:
          if len(result) > 0:
            stats_path = os.path.join(STATS_DIR, f"{boot_uid}_{idx}")
            with atomic_write(stats_path) as f:
              f.write(result)
            idx += 1
        else:
          cloudlog.error("stats dir full")
  finally:
    sock.close()
    ctx.term()


if __name__ == "__main__":
  main()
else:
  statlog = StatLogSP(intercept=True)
