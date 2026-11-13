# Kero web port

A browser build of Kero: the game code compiled to wasm with Emscripten, drawing
through [Aurora](https://github.com/encounter/aurora)'s GX implementation on WebGPU.

This directory is separate from the matching build. `configure.py`/`ninja`
never look here, and nothing here changes what the matching build compiles.

## Building

Needs git and Python 3.9 or later, on Windows, macOS or Linux.

    python port/tools/web_setup.py           # once: Emscripten, CMake, Ninja, libraries
    python port/tools/web_build.py --serve   # build, then serve http://localhost:8000/kero.html

`web_setup.py` puts everything in `port/third_party`. `web_build.py` brings the
libraries up to `patches/` first, so after a pull it is the only step. Local
changes inside `port/third_party` are discarded when a patch changes; to change
Aurora, edit it there and regenerate `patches/aurora-web.patch` with
`git -C port/third_party/aurora diff`.

`port/tools/run_web.js <dir> <page.html> <out.png> [seconds]` loads a page in
headless Chromium (WebGPU on SwiftShader) and screenshots it. To start it from
a real save (`SAVE_JSON=<file>`), export the page's save folder from the
DevTools console of a browser that has one:

    (() => { const out = {}; (function walk(d) { for (const n of FS.readdir(d)) { if (n === '.' || n === '..') continue; const p = d + '/' + n; if (FS.isDir(FS.stat(p).mode)) walk(p); else { let s = ''; for (const b of FS.readFile(p)) s += String.fromCharCode(b); out[p] = btoa(s); } } })('/save'); const a = document.createElement('a'); a.href = URL.createObjectURL(new Blob([JSON.stringify(out)])); a.download = 'kero-save.json'; a.click(); })();

## Native build (experimental)

The same sources also build as a 64-bit desktop program with Dawn and SDL3.
One script does everything: it checks for the tools it needs (and says how to
install any that are missing), fetches the libraries, builds, and puts the
program in `port/dist`:

    port/build-native.sh [disc image]      (macOS, Linux)
    port\build-native.bat [disc image]     (Windows)

It needs git, Python 3.9+ and Clang: on Windows LLVM plus Microsoft's C++
build tools, on macOS Apple's command line tools, on Linux clang, lld and the
X11/Wayland and sound development packages. Given the player's disc image
(GKREB2, as .iso, .rvz or anything else nod reads), it checks it and
remembers it; otherwise the game asks for it on its first run. `kero <image>`
uses another one.

`port/data/initial_pipeline_cache.db` lists the GPU pipelines the game draws
with, so they are built while it starts instead of stalling the first frame
that needs each one. The build script copies it next to the program. To add
to it, play (or run `KERO_ATTRACT=1 KERO_ATTRACTCYCLE=1`, which shows every
course) and merge the game's own cache in with
`port/tools/merge_pipeline_cache.py`.

Options are environment variables named after the page's: `KERO_ATTRACT=1`
for `?attract=1`, `KERO_AUTOPRESS=A`, `KERO_CPU=1` to allow a software
renderer, `KERO_DISC` for the disc. The game keeps some pointers in 32-bit
slots (script values, MusyX's DSP structures); a 64-bit build stores them as
offsets from the start of game memory (`PortOffsetFromPtr`), which is mapped
within 2GB of the program (`AURORA_MEM1_NEAR_IMAGE`) so the program's globals
are in reach too. Nothing needs low addresses, so the same scheme works on an
arm64 Mac. Only the Linux build has been tested.

## Ground rules

- The matching build comes first. Every change to `src/` or `include/` must
  still give `build/GKREB2/main.dol: OK`; nobody working on the decomp ever
  needs to build or run the port.
- Port code lives in `port/`. The game's own files change only through the
  hooks below and the byte-order macros (`KERO_BYTESWAP`, `KERO_COLOR_BYTES`),
  never for convenience.
- A hook has to earn its place: it fixes something the PC or the browser
  breaks (byte order, culling for a wider screen, decal depth precision)
  or leaves out what only the console needed (the "Licensed by Nintendo"
  screen), not something the original does on purpose.
- When a decomp change (a rename, a new struct, a moved function) breaks the
  port, fixing the port is the port's job, not the decomp change's.
- Retail disc data never goes in the repository.

## Hooks

The game calls into the port through `include/game/PortHooks.h`. On the
port each hook is a function in `port/src`; on the GameCube it is a macro
for nothing (`((void) 0)`, `FALSE`, or the original expression), so call
sites need no `#ifdef`:

    PortSetDecalDepthOffset(TRUE);
    ...draw...
    PortSetDecalDepthOffset(FALSE);

To add one, declare it in both halves of `PortHooks.h`, implement it in
`port/src`, and check the matching build stays OK: MWCC's register
allocation can shift even when a hook expands to nothing.

`#ifdef KERO_PORT` is for what a hook can't express, such as callback
signatures (a wasm indirect call must match the callee's type) and bit-field
or byte layout. Keep each one to the lines that actually differ.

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
