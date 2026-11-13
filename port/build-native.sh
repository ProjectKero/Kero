#!/bin/sh
# Builds Kero as a desktop program on macOS or Linux; see tools/native_build.py.
#   ./build-native.sh [your Ribbit King disc image]
cd "$(dirname "$0")" || exit 1
for python in python3 python; do
    if command -v "$python" >/dev/null 2>&1 &&
        "$python" -c 'import sys; sys.exit(sys.version_info < (3, 9))' 2>/dev/null; then
        exec "$python" tools/native_build.py "$@"
    fi
done
echo "Python 3.9 or newer is needed to build Kero."
case "$(uname)" in
Darwin) echo "Install it from https://www.python.org/downloads/ (or: xcode-select --install)" ;;
*) echo "Install it with your package manager, e.g.: sudo apt-get install python3 python3-venv" ;;
esac
exit 1
