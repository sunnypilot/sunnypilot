#!/usr/bin/env python3
"""Run the local route-aware speed preview: python -m openpilot.tools.route_preview"""
import argparse

from openpilot.selfdrive.navigation.route_preview import main


if __name__ == "__main__":
  parser = argparse.ArgumentParser(description="Local route/speed preview (fixture works without credentials)")
  parser.add_argument("--port", type=int, default=8765)
  args = parser.parse_args()
  main(args.port)
