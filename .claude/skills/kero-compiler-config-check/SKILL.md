---
name: kero-compiler-config-check
description: Use before accepting any "confirmed unfixable -O4 codegen gap" in the Kero decomp project, or before fully trusting a "TRUE 100%" claim - checks whether the file/function is actually compiling under the wrong mw_version/lib block/cflags, which can silently masquerade as either a fake gap or a fake match.
---

# Compiler-config mismatch check (Kero decomp)

**Standing rule: before accepting ANY "confirmed unfixable -O4 gap" or
trusting a "true 100%" claim, check whether the file/function is compiling
under the RIGHT build config.** Files get placed in a lib block for
LINK-ORDER reasons that don't match their real historical compile config,
silently making genuine gaps look unfixable or genuine matches look
broken - in either direction: `dolphin/*` files misplaced in `game/sweep`'s
temporary linker-workaround version, plain `game/*` files misplaced in a
`dolphin/*` block's version, or files whose SOURCE matches a reference
project byte-for-byte but whose CFLAGS differ.

## How to check

```
ninja -t commands build/GKREB2/src/<path>/<file>.o | tail -1 | grep -o "GC.[0-9.a-zA-Z]*"
```

shows the literal compiler actually invoked. Cross-reference with real
Python introspection if anything looks off:

```python
import configure
for lib in config.libs:
    for obj in lib['objects']:
        ...  # print each object's resolved lib/mw_version - ground truth
             # independent of visual file position in configure.py
```

**Don't trust grep line-number proximity to infer which `config.libs` dict
a line belongs to** - `configure.py` has MANY separate `game/sweep` blocks
scattered throughout the file (one per address region), not one contiguous
block. A line that LOOKS like it's inside the block you were just reading
might actually be inside a much-later, differently-configured block that
happens to also contain scattered non-sweep entries. Always resolve the
ACTUAL enclosing dict via the Python introspection above before editing,
never by visual position.

## Real project convention

Game code compiles under `GC/2.7`; SDK code (everything under `dolphin/`,
`TRK_MINNOW_DOLPHIN/`, `MSL/`) compiles under `GC/1.2.5n` - matching real
retail, which shipped before `GC/2.7`-labeled builds existed. `GC/2.7`
started as a temporary linker-only workaround (see
`kero_linker_hang_bug` memory) but leaks into the COMPILE version too for
any object whose lib block doesn't set its own `mw_version` explicitly
(every `game/sweep` block defaults to it) - real latent tech debt on SDK
files sitting in `game/sweep`, not deliberate design. "Works" for most
functions since GC/2.6-vs-2.7 codegen differences are small (mostly FMA
instruction selection).

**Don't mass-migrate this as a side quest.** Only fix a file's lib
placement when you're already touching that file for other work, OR a
specific function's real gap looks unexpectedly large/structural vs what
was reported (branch targets all shifted, dozens of real diffs where only
a couple were expected, source confirmed byte-identical to a reference) -
that mismatch-in-scale is the actual symptom that catches this bug class.
Always rebuild + re-diff EVERY function in the file after moving it, not
just the one you were fixing - moving lib blocks changes the compiler for
the whole file at once.

**A "TRUE 100%" match that only reproduces under the file's WRONG
`mw_version` is not evidence retail used a different compiler for that one
function - it's a false match, a local maximum from an incorrect build
config, not a fact to preserve.** The goal is matching retail's real
build, not maximizing per-function match count under whatever config
happens to produce it. When moving a whole TU to its correct `mw_version`
regresses one specific function that was genuinely TRUE 100% under the
old (wrong) version, don't revert the fix to keep that one function
green - find the real source-level fix instead (check whether the
function should be using an idiom/macro its own sibling functions already
use elsewhere in the same TU, e.g. a hardware-bitfield macro that compiles
to a direct intrinsic rather than hand-rolled masking MWCC's -O4 has to
infer through) so it matches genuinely, under the correct compiler. Only
accept a per-function version exception after concluding the function
really is compiled differently in retail (rare, and should be surprising
enough to double-check before accepting).

**`build/compilers/GC/2.6` and `GC/2.7` are this project's OWN packaging
labels, not real Metrowerks version numbers** - both binaries self-report
as `Metrowerks C/C++ Compiler ... Version 2.4.7`, differing only in build
number. Never state a folder label as a real historically-accurate
compiler version when talking to the user - verify by running the binary
with no args if a version claim needs to be factual.

## The bug generalizes beyond `mw_version`

A codegen-SHAPE gap (branch-chain vs jump table, a register-scheduling
choice) on a file whose C source is an EXACT byte-for-byte match to a
reference decomp (pikmin2/tww/ac-decomp) can be a library-level CFLAGS
mismatch instead - `-str <mode>`, `-common on/off`, `-inline <mode>` are
confirmed to matter project-wide. One confirmed hit (`getTiming`, stuck at
96.7% with byte-identical source, fixed by matching pikmin2's real
`cflags_runtime` for that lib block) also retroactively improved 2 OTHER
functions in the same file that had been separately documented as
"-O4 register-scheduling, not chased further" - a cflags fix can un-plateau
siblings you weren't even targeting. A systematic sweep across the rest of
the pikmin2-matched SDK surface for this class of mismatch has not been
done - grep every Kero library block using plain `cflags_base` whose `lib`
name also exists in pikmin2's own `configure.py`, diff their flag lists.

## `extra_cflags` at the lib level is silently a no-op

A lib block CANNOT set a shared `"extra_cflags"` default the way it can
`"cflags"`/`"mw_version"` - it silently gets clobbered back to empty for
every object that doesn't ALSO set it per-file. Root cause (in
`tools/project.py`'s `Object.resolve()`): `extra_cflags` defaults to `[]`
in `Object.__init__`, not `None`, so an unset per-file value is `[]` -
"not None" - and always overwrites the lib's value on merge.
`mw_version`/`cflags`/`progress_category` default to `None` and merge
correctly instead. **Fix: fold the flag into the lib's own `"cflags"` key**
(`cflags_base + ["-use_lmw_stmw off"]`), the pattern zlib's lib block
already uses for `-str reuse,readonly` - never add `"extra_cflags"` as a
lib-level dict key.

The `"lib"` string itself is pure options-grouping/reporting metadata -
real link order comes from dtk's own `config.json` (by object name, not
list position), so splitting/reordering lib blocks is safe as far as link
order goes.
