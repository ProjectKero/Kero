---
name: kero-m2c-pipeline
description: Use to run m2c (matt-kempster/m2c) against Kero's dtk-based PowerPC/MWCC build to get a first-pass decompiled-C reading of any undecompiled function, to run the automated tools/m2c_sweep.py scan/integrate pipeline, or when hunting for the next cluster of unclaimed real OS/SDK functions to port.
---

# m2c pipeline (Kero decomp)

`tools/m2c` is a local clone of github.com/matt-kempster/m2c. Run it
before hand-reading disasm on any undecompiled function. Its output is a
**reading aid, not finished source**: cross-check against the reference
decomps (`C:\Dev\pikmin2`, `C:\Dev\tww`, `C:\Dev\ac-decomp`) and verify
every landed function with `rawdiff` (`kero-verification-discipline`).

## Single function

The context file `build/ctx_pp2.c` usually already exists (the sweep
regenerates it on demand). With it present:

```
python tools/m2c/m2c.py -t ppc-mwcc-c --context build/ctx_pp2.c -f <symbol> \
  build/GKREB2/asm/auto_XX_<addr>_text.s
```

Point m2c at dtk's whole-object `.s` dump; `-f` picks one function out of
it, so there is no need to slice per-function files.

To build the context by hand (m2c's `--context` needs a fully preprocessed
file with no inline `asm {}` bodies):

```
python tools/decompctx.py -I include -I build/GKREB2/include <seed.c> -o build/ctx.c
build/compilers/GC/1.2.5n/mwcceppc.exe -EP -nodefaults -proc gekko \
  -i include -i build/GKREB2/include -DBUILD_VERSION=0 -DVERSION_GKREB2 \
  -DNDEBUG=1 build/ctx.c -o build/ctx_pp.c
python tools/strip_asm_blocks.py build/ctx_pp.c -o build/ctx_pp2.c
```

Any seed `.c` with broad includes works (e.g.
`src/game/ChampionLevelState.c`). `strip_asm_blocks.py` exists because m2c's
parser fails on MWCC `asm {}` bodies (`Syntax error ... before: { ... asm {`).

Reading the output:
- Types show as `unkNN` offset guesses where the context lacks a struct -
  map them onto the reference decomp's real struct.
- For big functions with paired-single math, m2c still gets the ordinary
  control flow and scalar tracking right and marks the spots needing
  hand-written `asm {}` with `M2C_ERROR(/* unknown instruction ... */)`.
  Port the skeleton 1:1, then patch only those spots.
- m2c names parameters by register but emits them from the first C
  parameter: if the only register used is r4, the real function has an
  unused leading parameter. Check the disasm's actual registers.

## Automated sweep: `tools/m2c_sweep.py`

```
python tools/m2c_sweep.py scan [--workers N] [--limit N] [--force] [--only SYM]
python tools/m2c_sweep.py status
python tools/m2c_sweep.py show <symbol>
python tools/m2c_sweep.py integrate [--min-count N] [--min-size N] [--limit N] [--commit]
```

- `scan` runs every still-unclaimed function in dtk's auto blobs through
  `m2c --valid-syntax`, compiles, and diffs. It is read-only (never touches
  `src/`, `splits.txt` or `configure.py`), parallel, and resumable: results
  append to `build/m2c_sweep/results.jsonl`, and 100% matches are saved to
  `build/m2c_sweep/matches/<symbol>.c`.
- `integrate` clusters confirmed matches into byte-contiguous runs and
  wires them into `src/game/sweep/sweep_<ADDR>.c`. It is a dry-run report
  unless `--commit`, which verifies with a bounded `ninja` build and rolls
  back on failure.
- **`results.jsonl` is never pruned** when a symbol is later landed or
  renamed. Don't mine it directly; cross-reference against a fresh
  `find_candidates()`.
- **Wipe and rebuild before every candidate-mining pass**:
  `rm -rf build/GKREB2/obj build/GKREB2/asm build/GKREB2/config.json && ninja build/GKREB2/main.dol`.
  A plain rebuild adds new auto blobs but never prunes old ones, so
  already-claimed symbols otherwise reappear as candidates.
- `compile_fail` entries carry MWCC's real diagnostic (a message such as
  "User break, cancelled" is MWCC's `-maxerrors 1` abort after a genuine
  error). They are real m2c mistranslations, not retryable flakes.
- The sweep auto-includes other asm files that define a jump table's data,
  so cross-object jump tables need no manual splicing.

## Self-relative jump-table patch

dtk sometimes emits `symbol+offset` jump-table entries, and unpatched m2c
fails with `AssertionError: jtbl list must not be empty` or "jump table not
provided". The fix is a local patch in `tools/m2c/m2c/flow_graph.py`
(`tools/m2c` is gitignored, so a re-clone loses it). Check before relying
on it:

```
grep -n insert_self_relative_jtbl_labels tools/m2c/m2c/flow_graph.py
```

If it's missing, run `python tools/apply_m2c_patches.py` (re-applies
`tools/patches/m2c/`).

## Finding the next cluster to mine

Real Dolphin OS/SDK functions cluster by address. Survey `symbols.txt` for
a run of functions with real names but no owning `.c` file, between two
landed files' ranges, and run m2c cold on the `fn_` placeholders in that
gap rather than guessing their purpose from a named neighbour.

## Porting gotchas

- **Rename the `fn_XXXXXXXX` entry in `symbols.txt` in the same edit** that
  lands the real name, or every other object still referencing the
  placeholder fails to link with `undefined: 'fn_XXXXXXXX'`. Use
  `elfutil.py rename` (`kero-elfutil`).
- **One reference TU may need several Kero files** when an unidentified
  function sits inside its range. A reference `static` then has to become
  non-static across the split files (byte-identical - `bl` doesn't encode
  linkage). Recombine once the gap is filled (`kero-file-fusion`) and
  re-test `static` then.
- **Concatenating several independently m2c'd functions into one file** can
  produce `extern` redeclaration conflicts (each guessed different types
  for the same global). Move each function's preamble declarations to
  block scope in its own body instead of reconciling the types blindly.
- **Cleaning up m2c output is not codegen-neutral.** Hoisting repeated
  `M2C_FIELD` expressions into a cached pointer can change register use and
  size. Replace a macro with its literal per-site expansion, then rebuild
  and diff.
- **MWCC's `entry LABEL` pseudo-op isn't supported by GC/1.2.5n.** For a
  reference source's `entry NAME_begin`/`_end` markers, compute the two
  addresses from disasm and pin them with `AT_ADDRESS(addr)`
  (`TYPE var : (addr)`).
- **When a new prototype goes into a dedicated header**, remove any older,
  less precise duplicate in a broad header (e.g. `os.h`) first.
