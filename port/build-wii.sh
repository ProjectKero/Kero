#!/bin/sh
# Builds Kero for the Wii on macOS or Linux; see tools/wii_build.py.
#   ./build-wii.sh [SD card or folder to install it on]
cd "$(dirname "$0")" || exit 1
for python in python3 python; do
    if command -v "$python" >/dev/null 2>&1 &&
        "$python" -c 'import sys; sys.exit(sys.version_info < (3, 9))' 2>/dev/null; then
        exec "$python" tools/wii_build.py "$@"
    fi
done
echo "Python 3.9 or newer is needed to build Kero."
exit 1
