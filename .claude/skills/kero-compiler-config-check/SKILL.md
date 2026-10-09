---
name: kero-compiler-config-check
description: Use before accepting any "confirmed unfixable -O4 codegen gap" in the Kero decomp project, or before fully trusting a "TRUE 100%" claim - checks whether the file/function is actually compiling under the wrong mw_version/lib block/cflags, which can silently masquerade as either a fake gap or a fake match.
---

# Compiler-config mismatch check (Kero decomp)

Before accepting ANY "confirmed unfixable -O4 gap", or trusting a TRUE 100%
claim, check that the file compiles under the RIGHT build config. Files sit
in a lib block for LINK-ORDER reasons that need not match their real
compile config, and that mismatch can fake a gap or fake a match, in either
direction.

## The convention

| Code | `mw_version` |
|---|---|
| `game/*` (incl. every `game/sweep` block), `zlib/*`, `Runtime.PPCEABI.H/*`, and the linker | `GC/1.3.2` (MWCC 2.4.2 build 81) - via `config.linker_version`, the default for any lib block that sets no `mw_version`. Game code adds `-inline auto,deferred` (`cflags_game`), so its functions are defined in reverse address order |
| `dolphin/*`, `MSL/*`, `OdemuExi2/*` | `GC/1.2.5n` |
| `TRK_MINNOW_DOLPHIN/*` | `GC/1.3`, with ac-decomp's TRK flags (`-sdata 0 -sdata2 0 -inline auto,deferred -str readonly -char signed`) |

When a file must sit in a lib block whose default is wrong for it, give it
a per-Object override, e.g.
`Object(Matching, "OdemuExi2/DebuggerDriver.c", mw_version="GC/1.2.5n", ...)`.

`build/compilers/GC/2.6` and `GC/2.7` are this project's own folder labels,
not real Metrowerks versions - both binaries self-report as `Version 2.4.7`
(build 107 vs 108) and emit identical code. Don't state a folder label to
the user as a historical compiler version; run the binary with no args if
the version matters.

## How to check one file

```
ninja -t commands build/GKREB2/src/<path>/<file>.o | tail -1 | grep -o "GC/[0-9.a-zA-Z]*"
```

This is the compiler actually invoked, regardless of where the entry
visually sits. `configure.py` has MANY separate `"lib": "game/sweep"`
blocks scattered by address region, so never infer the enclosing lib block
from grep line-number proximity.

## Project-wide audit

```python
import configure
wrong = []
for lib in configure.config.libs:
    lib_ver = lib.get('mw_version')
    for obj in lib.get('objects', []):
        ver = obj.options.get('mw_version') or lib_ver
        if ver != 'GC/1.2.5n' and obj.name.startswith('dolphin/'):
            wrong.append(obj.name)
```

Use `or`, not `dict.get(key, default)`: `obj.options['mw_version']` is
present with value `None` when unset, so `.get('mw_version', lib_ver)`
silently returns `None`. Adapt the condition for other directions (e.g.
`game/` objects resolving to `GC/1.2.5n`) - a plain `game/` file with no
placement red flags can still be on the wrong version.

## When to act

- **Symptom:** a gap far larger or more structural than reported (all
  branch targets shifted, dozens of diffs where a couple were expected,
  source byte-identical to a reference decomp). Mismatch-in-scale is the
  tell.
- **Fix:** a per-Object `mw_version=` override (or move the file to the
  right lib block). Then rebuild and `rawdiff` EVERY function in the file,
  not just the target - the compiler changes for the whole TU. Link success
  proves nothing here.
- **Test candidates individually.** The fix has a real false-positive
  rate; never bulk-apply "same prefix, same fix" without per-function
  verification. If a change regresses, form a real hypothesis for the
  correct version (reference projects, correctly-versioned siblings in the
  same subsystem) rather than reverting to whatever happened to work.
- **Don't mass-migrate as a side quest.** Fix placement when already
  touching the file, or when the symptom above appears.

A TRUE 100% that only reproduces under the file's WRONG `mw_version` is a
false match from a wrong build config, not evidence retail used a
different compiler for that function. If moving a TU to its correct
version regresses one function, find the real source-level fix (often an
idiom/macro its siblings in the same TU already use, e.g. a
hardware-bitfield macro instead of hand-rolled masking). Accept a
per-function version exception only after concluding retail really
compiled it differently - rare enough to double-check.

## Beyond `mw_version`: cflags

A codegen-SHAPE gap (branch chain vs jump table, a scheduling choice) on a
file whose source is byte-identical to a reference decomp
(pikmin2/tww/ac-decomp) can be a lib-level CFLAGS mismatch: `-str <mode>`,
`-common on/off` and `-inline <mode>` all matter. Diff the Kero lib block's
flag list against the reference project's own `configure.py` for the same
lib. A cflags fix can also un-plateau sibling functions in the same file.

## `extra_cflags` at lib level is a silent no-op

A lib block cannot set a shared `"extra_cflags"` default: in
`tools/project.py`, `Object.__init__` defaults `extra_cflags` to `[]` (not
`None`), so every object's empty list overwrites the lib's value on merge.
`mw_version`/`cflags`/`progress_category` default to `None` and merge
correctly. **Fold the flag into the lib's `"cflags"` instead**
(`cflags_base + ["-some-flag"]`, as the zlib block does with
`-str reuse,readonly`).

The `"lib"` string is options-grouping/reporting metadata only - real link
order comes from dtk's `config.json` by object name - so splitting or
reordering lib blocks is safe for link order.
