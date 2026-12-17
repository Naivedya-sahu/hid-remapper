#!/usr/bin/env bash
# Existing workflow runner only. No HID Remapper application code is compiled.
set -euo pipefail
cd "$(dirname "$0")"
SOURCE=b43109e4d37e647449ff7a46d622c015c2de9760
REPO=https://github.com/Naivedya-sahu/roba-ble-hid-bridge.git
BUILD=/tmp/roba-xiao-source
ARTIFACTS="$PWD/artifacts"
git init "$BUILD"
git -C "$BUILD" remote add origin "$REPO"
git -C "$BUILD" fetch --depth 1 origin "$SOURCE"
git -C "$BUILD" checkout --detach FETCH_HEAD
[ "$(git -C "$BUILD" rev-parse HEAD)" = "$SOURCE" ]
python3 "$BUILD/tests/parent/verify.py"
python3 "$BUILD/tests/usb/verify.py"
BRIDGE_OUT="$ARTIFACTS" bash "$BUILD/scripts/build-xiao.sh"
