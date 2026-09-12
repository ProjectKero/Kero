---
name: kero-verification-discipline
description: Use before trusting ANY "Matching"/"TRUE 100%"/"byte-identical" claim in the Kero (Ribbit King) decomp project - yours, another agent's, or a doc comment's. Covers the correct rawdiff invocation, valid vs invalid comparison pairs, and the periodic false-claim audit queries.
---

# Verification discipline (Kero decomp)

## Why a Matching claim matters

For `Object(NonMatching, ...)`, `main.dol`'s real link uses
`build/GKREB2/obj/<path>.o` (dtk's retail-bytes passthrough) - **not**
`build/GKREB2/src/<path>.o` (your hand-written C). Only
`Object(Matching, ...)` files link from `src/`. A false "Matching" flag
therefore ships your code (possibly broken) in place of working retail
bytes - a functional regression, not just a progress-tracking error. A
broken NonMatching file can pass a full `ninja build/GKREB2/main.dol`
silently, since that build doesn't compile `src/` for NonMatching files -
run `ninja build/GKREB2/src/<path>.o` directly to catch real compile
errors.

## The correct verification command

```
python tools/elfutil.py rawdiff build/GKREB2/obj/<path>.o build/GKREB2/src/<path>.o <symbol>
```

`obj/` (retail/target) first, `src/` (ours/base) second. Both objects need
the same symbol name - rename in `symbols.txt` too, not just your `.c`,
since dtk uses `symbols.txt` names when generating the retail-side `obj/`
disassembly.

## Calling `raw_bytes_match` from Python

It returns `(bool, diffs)` - always unpack it:

```python
from elfutil import raw_bytes_match
ok, diffs = raw_bytes_match(obj_path, src_path, symbol)
if ok: ...
```

A bare tuple is truthy regardless of its contents, so skipping the unpack
silently reports every symbol as matching.

## Valid comparison pairs

Only two comparisons carry real information:
- `obj/` (retail) vs. `src/` (your current compile) — the real
  correctness check.
- `src/` (your current compile) vs. a `src/`-compiled baseline captured
  BEFORE a refactor — the real regression check for a merge/rename/
  restructure that shouldn't change output.

`obj/` vs. `obj/` is retail bytes against retail bytes and will always
"match" regardless of what your source says - it verifies nothing about
your code. This applies just as much to a pre/post-fusion comparison: if
your "before" baseline was itself captured from `obj/` instead of a fresh
`src/` compile, the comparison is tautological even though it looks like a
real diff. Likewise, never diff raw bytes at a fixed address across two
independently-linked whole DOLs - overall layout differs between full
binaries even for functions confirmed correct; always diff at the
unlinked-object/symbol level.

When you don't have a pre-refactor `src/` baseline already captured,
create one from a `git worktree add <path> <parent-commit>` checkout built
with the same flags, before claiming a structural change didn't regress
anything.

## Known benign false positives from `raw_bytes_match`

Two classes of "relocation differs" report on functions `report.json`
independently confirms are 100%:
- An anonymous MWCC pool label (`@19`) vs. retail's own auto-named symbol
  (`jumptable_ADDR`/`lbl_ADDR`) at the same address/value.
- A `static` global defined in the same file with no `symbols.txt` entry
  and no dtk auto-suffix, which neither side's name-resolution can map to
  an address.

Before treating a "relocation differs" hit as real, resolve both sides'
relocation target to a real numeric address. If they match, it's one of
the classes above; cross-check against `report.json`'s
`fuzzy_match_percent` for that function rather than trusting the isolated
diff.

## Merging a batch or agent-claimed landing

Re-run the correct `rawdiff` on every claimed function yourself before
merging, regardless of how detailed the batch's own justification looks.
After confirming bytes match, also grep the file's `configure.py`
`Object()` line to confirm it says `Matching` - `report.json`'s aggregate
numbers look correct independent of this flag, so a good aggregate is not
sufficient evidence the flip actually happened.

## Periodic false-claim audit

Cross-reference `report.json`'s per-unit `measures.matched_functions_percent`
(not `fuzzy_match_percent`, which has known false negatives from
SDA-relocation placeholder-immediate diffs) against every
`Object(Matching, ...)` entry in `configure.py`. Any Matching-flagged file
below 100% `matched_functions_percent` is a high-confidence false claim.

```python
import json
with open('build/GKREB2/report.json') as f:
    r = json.load(f)
for u in r['units']:
    mfp = u['measures'].get('matched_functions_percent')
    if mfp is not None and mfp < 100.0:
        print(u['name'], mfp)   # cross-reference against configure.py Object(Matching,...) entries
```

Join on each unit's `metadata.source_path` field rather than
hand-reconstructing a `"main/" + path`-style key.

**Inverse audit (find free wins)**: query units where `metadata.complete`
is `False` but every function already shows `fuzzy_match_percent == 100.0`
- independently `rawdiff` each candidate before flipping its status
(fuzzy 100% is a different metric than raw bytes, same caveat as always).

## Two more checks worth running on any WIP claim

- **A global's own bytes need independent verification, not just functions
  that reference it.** A bare `u16 g_foo;` with no initializer silently
  compiles into `.bss` (implicit zero) even when it should be an
  initialized `.sdata`/`.sdata2` value - functions that only READ it can
  still show `raw_bytes_match: IDENTICAL`, since that only checks the
  function's own instruction bytes. Whenever a global's `symbols.txt`
  section is `.sdata`/`.sdata2`/`.data`, run `raw_bytes_match` on the
  global's own symbol name too.
- **A shared-header/struct/macro change needs a full project-wide
  fuzzy-percent diff, not just the files the commit lists.** Snapshot every
  unit's `fuzzy_match_percent` before merging, rebuild fully (`rm -rf
  build/GKREB2/obj build/GKREB2/asm build/GKREB2/config.json` first), diff
  every unit's fuzzy% after - a shared change can regress a file that also
  uses the same macro but wasn't in scope.

## Confirming a "real library port" (zlib, or any known upstream source)

Byte-match plus correct identity is not sufficient proof the C body is the
real upstream source - a hand-modeled offset-cast port can compile to
identical bytes as the genuine source. Diff the function body text against
the real upstream source directly before calling it done.
