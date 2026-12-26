#!/usr/bin/env bash

DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" >/dev/null && pwd )"

source "$DIR/launch_env.sh"

function agnos_init {
  # TODO: move this to agnos
  sudo rm -f /data/etc/NetworkManager/system-connections/*.nmmeta
  rm -f /data/scons_cache/config.lock

  # set success flag for current boot slot
  sudo abctl --set_success

  # Check if AGNOS update is required
  if [ "$(< /VERSION)" != "$AGNOS_VERSION" ]; then
    AGNOS_PY="$DIR/openpilot/common/hardware/comma/agnos.py"
    UPDATER="$DIR/openpilot/common/hardware/comma/updater"
    MANIFEST="$DIR/openpilot/system/hardware/comma/agnos.json"
    if grep -q "comma tici" /sys/firmware/devicetree/base/model 2>/dev/null; then
      MANIFEST="$DIR/openpilot/system/hardware/comma/agnos_tici.json"
    fi
    if [ -f "$MANIFEST" ]; then
      PYTHON_BIN="python3"
      for candidate in /usr/local/venv/bin/python /usr/bin/python3; do
        if [ -x "$candidate" ] && "$candidate" -c 'import lzma, urllib.request' >/dev/null 2>&1; then
          PYTHON_BIN="$candidate"
          break
        fi
      done
      if sudo "$PYTHON_BIN" "$AGNOS_PY" --verify "$MANIFEST"; then
        sudo reboot
      fi
      if [ -x "$UPDATER" ] && ldd_out="$(ldd "$UPDATER" 2>&1)" && ! printf '%s\n' "$ldd_out" | grep -qE "not found|not a dynamic executable"; then
        while true; do
          "$UPDATER" "$AGNOS_PY" "$MANIFEST"
        done
      else
        # Older AGNOS (e.g. stock AGNOS 12.8 on comma 3 with glibc 2.31, or an unmaterialized
        # LFS pointer before tools/lfs.sh runs on AGNOS 20.8) cannot execute the glibc 2.38
        # raylib updater binary; fall back to standalone agnos.py --swap which strictly
        # enforces the tici boot+system-only partition allowlist.
        echo "Bootstrapping AGNOS via $PYTHON_BIN $AGNOS_PY --swap $MANIFEST"
        while true; do
          if sudo "$PYTHON_BIN" "$AGNOS_PY" --swap "$MANIFEST"; then
            sudo reboot
          fi
          sleep 5
        done
      fi
    else
      echo "Skipping AGNOS update: manifest $MANIFEST not found"
    fi
  fi
}

function launch {
  # Remove orphaned git lock if it exists on boot
  [ -f "$DIR/.git/index.lock" ] && rm -f "$DIR/.git/index.lock"

  # Check to see if there's a valid overlay-based update available. Conditions
  # are as follows:
  #
  # 1. The DIR init file has to exist, with a newer modtime than anything in
  #    the DIR Git repo. This checks for local development work or the user
  #    switching branches/forks, which should not be overwritten.
  # 2. The FINALIZED consistent file has to exist, indicating there's an update
  #    that completed successfully and synced to disk.

  if [ -f "${DIR}/.overlay_init" ]; then
    find "${DIR}/.git" -newer "${DIR}/.overlay_init" | grep -q '.' 2> /dev/null
    if [ $? -eq 0 ]; then
      echo "${DIR} has been modified, skipping overlay update installation"
    else
      if [ -f "${STAGING_ROOT}/finalized/.overlay_consistent" ]; then
        if [ ! -d /data/safe_staging/old_openpilot ]; then
          echo "Valid overlay update found, installing"
          LAUNCHER_LOCATION="${BASH_SOURCE[0]}"

          mv "$DIR" /data/safe_staging/old_openpilot
          mv "${STAGING_ROOT}/finalized" "$DIR"
          cd "$DIR"
          # releases before the openpilot/ move can't swap AGNOS on newer AGNOS, use ours
          [ ! -L system/hardware/tici/agnos.json ] && /data/safe_staging/old_openpilot/openpilot/common/hardware/comma/agnos.py --verify system/hardware/tici/agnos.json && sudo reboot

          echo "Restarting launch script ${LAUNCHER_LOCATION}"
          unset AGNOS_VERSION
          exec "${LAUNCHER_LOCATION}"
        else
          echo "openpilot backup found, not updating"
          # TODO: restore backup? This means the updater didn't start after swapping
        fi
      fi
    fi
  fi

  # handle pythonpath
  ln -sfn "$(pwd)" /data/pythonpath
  export PYTHONPATH="$PWD"

  # submodule package symlinks for PYTHONPATH imports on device.
  # on PC these come from editable installs via pyproject.toml / uv.
  ln -sfn msgq_repo/msgq msgq
  ln -sfn opendbc_repo/opendbc opendbc
  ln -sfn rednose_repo/rednose rednose
  ln -sfn teleoprtc_repo/teleoprtc teleoprtc
  ln -sfn tinygrad_repo/tinygrad tinygrad

  # hardware specific init
  if [ -f /AGNOS ]; then
    agnos_init
  fi

  # write tmux scrollback to a file
  tmux capture-pane -pq -S-1000 > /tmp/launch_log

  # Ensure Git LFS models are materialized if cloned by an older AGNOS installer
  if [ -x "$DIR/tools/lfs.sh" ] && [ -f "$DIR/openpilot/selfdrive/modeld/models/driving_supercombo.onnx" ] && \
     [ "$(wc -c < "$DIR/openpilot/selfdrive/modeld/models/driving_supercombo.onnx")" -lt 1024 ]; then
    echo "Waiting for network and pulling Git LFS assets via tools/lfs.sh..."
    until "$DIR/tools/lfs.sh" pull; do
      sleep 2
    done
  fi

  # start manager
  cd openpilot/system/manager
  if [ ! -f "$DIR/prebuilt" ]; then
    ./build.py
  fi
  ./manager.py

  # if broken, keep on screen error
  while true; do sleep 1; done
}

launch
