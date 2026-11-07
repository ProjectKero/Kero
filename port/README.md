# Kero web port

A browser build of Kero: the game code compiled to wasm with Emscripten, drawing
through [Aurora](https://github.com/encounter/aurora)'s GX implementation on WebGPU.

This directory is separate from the matching build. `configure.py`/`ninja`
never look here, and nothing here changes what the matching build compiles.

## Building

    ./port/setup.sh                      # clone dependencies, apply patches/
    source <emsdk>/emsdk_env.sh
    emcmake cmake -G Ninja -S port -B port/build/web -DCMAKE_BUILD_TYPE=RelWithDebInfo
    ninja -C port/build/web

`port/tools/run_web.js <dir> <page.html> <out.png> [seconds]` loads a page in
headless Chromium (WebGPU on SwiftShader) and screenshots it.

## Patches

- `patches/aurora-web.patch`: Aurora on Emscripten (emdawnwebgpu instead of
  Dawn, per-draw immediates in a uniform buffer, render worker and FIFO run
  inline on the main thread, canvas surface, yield to the browser each frame).
- `patches/imgui-web.patch`: lets imgui's Dawn backend build against emdawnwebgpu.

## The disc

Game data never goes in the repository or the page. On the first visit the page
asks for the player's Ribbit King disc image (a plain .iso/.gcm of GKREB2, or a
Dolphin .rvz using Zstandard, which `web/rvz.js` expands), checks every file on it against `web/disc_manifest.js` (sizes and CRC32s, from
`tools/make_disc_manifest.py`), refuses anything else, and keeps it in the
browser's origin private file system. Later visits start straight away; the game
reads its files out of the saved image (`src/port_dvd.c`).

For headless runs, `DISC_ISO=<image>` hands run_web.js's page the image and
`PROFILE=<dir>` keeps the browser profile, saved disc included, between runs.
