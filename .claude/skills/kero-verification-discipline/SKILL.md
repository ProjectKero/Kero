---
name: kero-verification-discipline
description: Use before trusting ANY "Matching"/"TRUE 100%"/"byte-identical" claim in the Kero (Ribbit King) decomp project - yours, another agent's, or a doc comment's. Covers the correct rawdiff invocation, the retail-vs-retail tautology trap, the raw_bytes_match tuple-return gotcha, and the periodic false-claim audit queries.
---

# Verification discipline (Kero decomp)

This project verifies byte-exact GameCube/PowerPC decompilation. A false
"Matching" claim isn't just a wrong number - see "Why this is high-stakes"
below. Follow this every time you claim a function matches, and re-run it
on every batch/agent landing before merging.

## Why this is high-stakes

For `Object(NonMatching, ...)`, `main.dol`'s real link uses
`build/GKREB2/obj/<path>.o` (dtk's retail-bytes passthrough) - **not**
`build/GKREB2/src/<path>.o` (your hand-written C). Only
`Object(Matching, ...)` files link from `src/`. So falsely marking a file
`Matching` makes the shipped binary link your (possibly broken) code in
place of working retail bytes - a real functional regression, not just a
progress-tracking error. A broken NonMatching file can pass a full
`ninja build/GKREB2/main.dol` silently, since that build doesn't even
compile `src/` for NonMatching files - always run
`ninja build/GKREB2/src/<path>.o` directly to catch real compile errors.

## The correct verification command

```
python tools/elfutil.py rawdiff build/GKREB2/obj/<path>.o build/GKREB2/src/<path>.o <symbol>
```

`obj/` FIRST (retail/target), `src/` SECOND (ours/base). Both objects need
the SAME symbol name - rename in `symbols.txt` too, not just your `.c`,
since dtk uses `symbols.txt` names when generating the retail-side `obj/`
disassembly.

## Calling `raw_bytes_match` from Python — it returns a TUPLE

```python
from elfutil import raw_bytes_match
ok, diffs = raw_bytes_match(obj_path, src_path, symbol)   # correct
if ok: ...
```

**A tuple is always truthy in Python.** `ok = raw_bytes_match(...)` (no
unpacking) followed by `"IDENTICAL" if ok else "DIFFERS"` silently prints
"IDENTICAL" for EVERY symbol regardless of the real result - this is a real
mistake made in this project's own session history, caught only because
the "IDENTICAL" verdict contradicted a function's long-documented NonMatching
status. Always unpack `(ok, diffs)` and check `ok`.

## `raw_bytes_match` false positives you will see and should not chase

Two GENUINELY BENIGN classes of "relocation differs" show up on functions
that `report.json` independently confirms are 100%:
- An anonymous MWCC pool label (`@19`) vs retail's own auto-named symbol
  (`jumptable_ADDR`/`lbl_ADDR`) at the SAME address/value - a naming
  resolution gap, not a real byte difference.
- A `static` global defined in the same file with no `symbols.txt` entry
  and no dtk auto-suffix - can't be resolved to an absolute address by
  either name-matching method `raw_bytes_match` uses.

Before treating a "relocation differs" hit as real: pull the actual
instruction-level diff and resolve BOTH sides' relocation target to a real
numeric address. If they match, it's this known false-positive class. If
you can't resolve one side to a real address, cross-check against
`report.json`'s `fuzzy_match_percent` for that function instead of trusting
`raw_bytes_match` alone in isolation.

## KNOWN RECURRING TRAP: the retail-vs-retail tautology

**"Temporarily un-claim the splits.txt range, let dtk regenerate its own
object, diff against it" is NOT valid verification** unless you explicitly
confirm - by checking the actual directory each path came from, never by
name-matching alone - that one side is genuinely `src/` (your compile) and
the other genuinely `obj/` (retail). `build/GKREB2/obj/<name>.o` is
UNCONDITIONALLY dtk's retail passthrough, regardless of what `.c` is
configured for that range or whether the range is even currently claimed.

**A second, related trap, confirmed the hard way in this project's own
session history**: when re-verifying a MERGED/fused file, comparing the
NEW merged `obj/<file>.o` against an OLD baseline that was ALSO captured
from `obj/` (not `src/`) for the pre-merge files is comparing retail bytes
against retail bytes - it will ALWAYS report "identical" no matter what
your merged C source actually says, because neither side ever touched your
compiled code. **Any post-fusion/post-refactor "verified byte-identical"
claim must diff `src/` (freshly recompiled) against a `src/`-based
pre-change baseline, or against `obj/` (retail) directly per-function -
never `obj/` against `obj/`.** If you don't have a pre-change `src/`
baseline captured, get one from a `git worktree add <path> <parent-commit>`
checkout, compiled with the same flags, before trusting any "nothing
regressed" claim for a structural change.

A related invalid method: diffing raw bytes at a FIXED ADDRESS between two
independently-linked whole DOLs (yours vs retail) is never valid either -
overall code/data layout differs between full binaries. Always diff at the
unlinked-object/symbol level.

## Standing rule for merging any batch/agent-claimed landing

**Never merge a batch of claimed-Matching/TRUE-100% landings without
independently re-running the correct `rawdiff` on EVERY claimed function
yourself**, even when the report includes specific-sounding justification.
Confirmed twice in this project: one sub-agent claimed 16 functions TRUE
100% and 10 of 16 were false; a second agent's own verification method was
itself the tautology trap above, and 2 of 3 claimed landings were false.

After confirming `rawdiff` says IDENTICAL, ALSO grep the file's
`configure.py` `Object()` line to confirm it actually says `Matching` -
`report.json`'s aggregate numbers look right independent of this label, so
"the aggregate looks fine" is not sufficient evidence the flip happened.

## Periodic false-claim audit (run this proactively, not just when suspicious)

Cross-reference `report.json`'s per-unit `measures.matched_functions_percent`
(NOT `fuzzy_match_percent`, which has known false negatives from SDA-
relocation placeholder-immediate diffs) against every `Object(Matching, ...)`
entry in `configure.py`. Any Matching-flagged file below 100%
`matched_functions_percent` is a high-confidence false-claim signal.

```python
import json
with open('build/GKREB2/report.json') as f:
    r = json.load(f)
for u in r['units']:
    mfp = u['measures'].get('matched_functions_percent')
    if mfp is not None and mfp < 100.0:
        print(u['name'], mfp)   # cross-reference against configure.py Object(Matching,...) entries
```

Join `configure.py` `Object()` paths against each unit's
`metadata.source_path` field - don't hand-reconstruct a `"main/" + path`
key, it's easy to get the extension/prefix handling subtly wrong.

**Inverse audit (find free wins, not just false claims)**: query units where
`metadata.complete` is `False` but every function already shows
`fuzzy_match_percent == 100.0` - independently `rawdiff` each one before
touching anything (fuzzy 100% is a different metric than raw bytes, same
caveat as always).

## Two other real gotchas worth checking on any WIP claim

- **A global's own initial bytes need independent verification, not just
  functions that reference it.** A bare `u16 g_foo;` (no initializer) that
  should really be an initialized `.sdata`/`.sdata2` value silently compiles
  into `.bss` (implicit zero) instead - functions that only READ the global
  can still show `raw_bytes_match: IDENTICAL` since that only checks the
  FUNCTION's own instruction bytes, never the referenced global's data.
  Whenever a global's `symbols.txt` section is `.sdata`/`.sdata2`/`.data`
  (genuinely initialized), run `raw_bytes_match` on the GLOBAL's own symbol
  name too.
- **A shared-header change needs a full project-wide fuzzy-percent diff,
  not spot-checking the files the commit explicitly lists.** Snapshot every
  unit's `fuzzy_match_percent` before merging a shared struct/macro/header
  change, rebuild fully (`rm -rf build/GKREB2/obj build/GKREB2/asm
  build/GKREB2/config.json` first), diff every unit after - a header fix
  can silently regress an unrelated file that also uses the same macro but
  wasn't in the original investigation's scope.

## When comparing a "confirmed real library" port (zlib, or any known
upstream source)

Byte-match + correct identity is NOT sufficient proof the C body itself is
the real source - a hand-modeled raw-offset-cast pseudo-code port can
compile to identical bytes as genuine upstream source. Diff the actual
function body text against the real upstream source side-by-side before
calling it done; no one hand-edits a confirmed-real library, copy the real
source verbatim (adapted only for the unavoidable minimum).
