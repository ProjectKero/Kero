#!/usr/bin/env bash
# Fetch the web port's dependencies into port/third_party and apply our patches.
# Everything is a git clone or a release asset (no archive downloads).
set -euo pipefail
cd "$(dirname "$0")"
T=third_party
mkdir -p "$T"

clone() { # repo ref dir
  if [ ! -d "$T/$3/.git" ]; then
    git clone -q --depth 1 --branch "$2" "https://github.com/$1" "$T/$3"
  fi
}
clone_commit() { # repo commit dir
  if [ ! -d "$T/$3/.git" ]; then
    git init -q "$T/$3"
    git -C "$T/$3" fetch -q --depth 1 "https://github.com/$1" "$2"
    git -C "$T/$3" checkout -q FETCH_HEAD
  fi
}

clone_commit encounter/aurora f77492f74b0a81895511220bafa6bdc7e8bb9734 aurora
clone libsdl-org/SDL release-3.4.2 sdl3
clone abseil/abseil-cpp 20240722.0 abseil
clone Cyan4973/xxHash v0.8.3 xxhash
clone fmtlib/fmt 12.1.0 fmt
clone ocornut/imgui v1.91.9b-docking imgui
clone wolfpld/tracy v0.14.1 tracy
clone pnggroup/libpng v1.6.58 libpng
clone madler/zlib v1.3.1 zlib
clone nlohmann/json v3.12.0 json

if [ ! -d "$T/emdawnwebgpu" ]; then
  V=v20260423.175430
  curl -sSfL -o "$T/emdawnwebgpu.zip" "https://github.com/google/dawn/releases/download/$V/emdawnwebgpu_pkg-$V.zip"
  unzip -q "$T/emdawnwebgpu.zip" -d "$T/emdawnwebgpu" && rm "$T/emdawnwebgpu.zip"
fi

apply() { # dir patch
  if git -C "$T/$1" apply --check "../../patches/$2" 2>/dev/null; then
    git -C "$T/$1" apply "../../patches/$2"
  fi
}
apply aurora aurora-web.patch
apply imgui imgui-web.patch
echo "port/third_party ready"
