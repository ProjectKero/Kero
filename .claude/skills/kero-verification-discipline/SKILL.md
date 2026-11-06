---
name: kero-verification-discipline
description: Use before trusting ANY "Matching"/"TRUE 100%"/"byte-identical" claim in the Kero (Ribbit King) decomp project - yours, another agent's, or a doc comment's - and before every commit that lands or touches a function. ALSO use before writing a dispatch prompt that tells another agent how to verify/land a function - copy the exact commands from here (never `ninja build/GKREB2/main.dol` as a success gate). Covers the correct rawdiff invocation, valid vs invalid comparison pairs, the pre-commit checklist, the periodic false-claim audits, and the `@note Match:` doc-comment format.
---

# Verification discipline (Kero decomp)

## NonMatching files: DOL proves nothing about your source

`Object(NonMatching, ...)` files link their **retail `obj/` bytes** into the
DOL (dtk passthrough). Your compiled `src/` object is **never linked** — it
exists only for `rawdiff` comparison. Consequences:

- `ninja build/GKREB2/ok` passing tells you **nothing** about a NonMatching
  file's source correctness. The DOL is byte-identical regardless of what
  your `src/` code does (even if it doesn't compile).
- **`rawdiff` is the only metric** that measures your source quality for
  NonMatching files. A NonMatching file with 0 rawdiffs is functionally
  identical to retail; one with 500 rawdiffs is not — but the DOL looks
  the same either way.
- Never use "DOL is OK" as a safety check when editing NonMatching source.
  Use `rawdiff` before and after every change.
- `ninja build/GKREB2/ok` doesn't even **rebuild** NonMatching objects, so
  after a change that touches many files (includes, headers, a mechanical
  rewrite), `build/GKREB2/src/` still holds the old objects. Comparing them
  proves nothing: it is how an include cleanup that broke two units got
  reported as "every object byte-identical". Delete the objects, rebuild
  every one explicitly with `ninja -k 0` (zero `FAILED` lines), and compare
  each function against objects built fresh from the old commit in a
  separate worktree.


## The commands (paste these verbatim into any dispatch prompt)

```
ninja all_source                       # real compile-check gate (or: ninja build/GKREB2/src/<path>.o for one file)
ninja build/GKREB2/report.json         # regenerate match percentages
python tools/elfutil.py rawdiff build/GKREB2/obj/<path>.o build/GKREB2/src/<path>.o <symbol>   # obj/ (retail) first, src/ (yours) second
ninja build/GKREB2/ok                  # full link + DOL checksum - the final invariant
```

Never gate success on `ninja build/GKREB2/main.dol` alone. For
`Object(NonMatching, ...)` files the link uses `build/GKREB2/obj/<path>.o`
(dtk's retail-bytes passthrough), not your compiled `src/` object - so a
NonMatching file that doesn't even compile still produces a good DOL. Only
`Object(Matching, ...)` files link from `src/`, which is why a false
`Matching` flag is a real functional regression (it ships your code in
place of retail bytes), not just a bookkeeping error.

`rawdiff` needs the same symbol name on both sides - rename in
`config/GKREB2/symbols.txt` too, not just your `.c`, since dtk uses
symbols.txt names for the retail-side `obj/`.

From Python, `raw_bytes_match` returns `(bool, diffs)` - always unpack it.
A bare tuple is truthy, so `if raw_bytes_match(...)` reports everything as
matching.

## Pre-commit checklist (every commit that lands or touches a function)

Run the whole list, not just the item that started the pass. Touching a
comment for any one reason is the cue to check it against every item.

**Verify**
- [ ] Re-run `rawdiff` this session on every function whose status you're
  relying on or claiming - including claims in existing doc comments and
  in another agent's batch. A detailed, confident, correctly formatted
  comment is a claim to check, not evidence; read disasm first, the
  comment second.
- [ ] Narrower-than-callee call site accepted as a "dead argument"? A
  byte-identical call site does not prove the argument is dead (an
  untouched register forwards through several call levels for free).
  Check both: (1) does the callee's body read the value? (2) do the
  current function's own callers, grepped project-wide, pass an explicit
  value? Either yes → it's a real parameter. Zero known callers → say
  "unresolved", not "dead".
- [ ] `configure.py`'s `Object(...)` flag matches what you verified
  (`Matching` only when every function in the file is a real 100%). After
  a flip to Matching, grep the line to confirm it really says `Matching` -
  `report.json` aggregates look right either way.
- [ ] Flipped a unit to `Matching`? Run `ninja build/GKREB2/ok` before
  committing. Per-function rawdiff/objcmp cannot see function ORDER: with
  `-inline auto,deferred` a unit emits functions in reverse definition order
  and places out-of-line copies of `inline` functions by its own rule, so a
  unit whose every function is IDENTICAL can still shift the DOL (z_zone.c's
  reversed definitions, CourseMeshCollision's ClassifyBoxVsPlanes copy). Compare
  `readelf -sW` FUNC order of `obj/` and `src/` too. If `ok` fails,
  `tools/dol_first_diff.py` names the first shifted object, and `git bisect
  run` on `ninja build/GKREB2/ok` names the commit.
- [ ] Changed a `splits.txt` boundary? Per-symbol rawdiff can't see a
  non-8-aligned split shifting the following object by 4 bytes. Run
  `ninja build/GKREB2/ok` (or `python configure.py --map && ninja
  build/GKREB2/main.dol && python tools/dol_first_diff.py`) last.
- [ ] Data file flagged Matching? Run `python tools/matching_section_audit.py`
  - rawdiff passes even when a missing `const` moves an object from
  `.rodata` to `.data`, or odd-sized `char[]` padding differs.
- [ ] Global in `.sdata`/`.sdata2`/`.data` per symbols.txt? `rawdiff` the
  global's own symbol too - an uninitialized `u16 g_foo;` lands in `.bss`
  while functions that only read it still match.
- [ ] Shared header/struct/macro change? Snapshot every unit's
  `fuzzy_match_percent`, fully rebuild (`rm -rf build/GKREB2/obj
  build/GKREB2/asm build/GKREB2/config.json`), and diff every unit - not
  just the files in your commit.
- [ ] Claiming a real upstream library port (zlib, MSL, SDK)? Diff the
  function body text against the real upstream source; a hand-modeled
  offset-cast port can compile to identical bytes.

**Document**
- [ ] Every function you wrote or edited has an `@note Match: N% (tag)`
  line - always, at any percentage. "Edited" includes a function whose
  only change was a signature fix or a cast added at one of its call
  sites. Never type the number yourself: run `ninja build/GKREB2/report.json
  && python tools/update_match_note.py <Name>...`, which rewrites the line
  or, if the doc comment has none yet, inserts it after `@note Size:`.
  Don't delete or hand-edit the line either - a function that reaches
  100% keeps `@note Match: 100.00% (fuzzy)`. If the tool mishandles a note, fix the tool and rerun
  it; hand-edit only when the tool can't be fixed on the spot.
- [ ] `ninja build/GKREB2/report.json && python tools/sync_match_percentages.py`
  (dry run), then `--apply`, then read the `git diff` - required at the
  end of every batch. It fixes drift on existing `(fuzzy)` lines anywhere
  in the project, including ones your change moved indirectly. Spot-check
  any big jump with `rawdiff` (the tool trusts `report.json`, which is
  stale if you forgot to rebuild).
- [ ] Comments in game code (`src/game`, `include/game`) read as the
  original engineers' documentation. Besides the `@note Address/Size/Match`
  lines, a comment says what the code is for, what values mean, and
  cross-file facts (who calls it, where a table lives). It never mentions
  the decompilation: retail or "the original", the compiler and what it
  emits, registers, instructions, pools and sections, match status or
  residuals ("equivalent", "register numbering only"), what was tried,
  the permuter, shape search or the oracle. Cut sentences
  that restate the code in English. The doc comment of a function at any
  percentage is Address/Size/Match plus a plain factual description (see
  below). (MusyX and the SDK keep their upstream comments.)
- [ ] Notes about a function's gap go in `handoffs/` (its handoff note),
  never in the source. The one exception: code no original engineer would
  have written (a dead `if`, an identity inline, a volatile re-read, a
  self-assignment, a comma no-op) carries a one-line
  `/* Artificial: <what it is>, kept for register allocation. */` so a
  later pass can find and remove it. Ordinary code kept for the match
  (a named temp, a single-use alias, a declaration order, a split
  statement) gets no comment at all.
- [ ] Still named `fn_XXXXXXXX` but described confidently? Rename it now
  (`tools/elfutil.py rename`). `Maybe` prefix only at genuine ~50%
  confidence about what the function is for; at ~85%+ use a plain name.
- [ ] Every `return` needs a cast to the declared return type? The
  return type is wrong - retype the signature and its header, and cast at
  the call sites that narrow it. Signature retypes don't change codegen.

**configure.py comments**
- [ ] `Matching` entries: no trailing comment at all (same for the
  function's `splits.txt` entry).
- [ ] No match percentage ever appears in `configure.py`, Matching or
  NonMatching. A NonMatching entry may keep a short residual explanation;
  the number lives only in the `.c` file's `@note Match:` line.

**Scripted edits**
- [ ] Wrote or edited files from a script? Scan them for control
  characters, which escape sequences in non-raw Python strings leave
  behind (a regex `\b` becomes a backspace):
  `python tools/find_control_chars.py` (changed files; `--all` for the
  whole tree) must exit 0. Don't use `grep -P` for this: it errors out in
  this shell's locale.

**Commit message**
- [ ] Subject: a plain verb-first summary for code work ("Land
  DrawSkyDome; the sky dome is one typed SkyDome.c", "Type the shape
  table with ShapeRecord"). An area tag only for non-code commits:
  `Tools:`, `Docs:`, `Build:`, `Rename:`, `Cleanup:`, `Fix:`. No
  `A:`/`B:`/`C:` track letters unless a round-robin of parallel tracks is
  explicitly running.

## Valid comparison pairs

- `obj/` (retail) vs `src/` (your current compile) - the correctness check.
- `src/` now vs a `src/` baseline compiled BEFORE a refactor - the
  regression check for a rename/merge/restructure. No baseline? Build one
  from `git worktree add <path> <parent-commit>` (load
  `kero-worktree-safety` first).

`obj/` vs `obj/` always matches and proves nothing - including a
"before" baseline accidentally captured from `obj/`. Never diff bytes at a
fixed address across two independently linked DOLs; diff at the object
/symbol level.

A "relocation differs" hit may be a naming alias, not a real diff. Resolve
both targets to numeric addresses before trusting it. `raw_bytes_match`
already handles the known alias patterns (dtk auto-suffixes, symbols.txt
names, section-relative same-object refs); cross-check against
`report.json`'s `fuzzy_match_percent` if it still looks suspicious.

## Periodic audits - run the tools, don't hand-audit

```
ninja build/GKREB2/report.json
python tools/sync_match_percentages.py --apply              # @note Match: drift (also part of every commit)
python tools/audit_matching_claims.py                       # Matching flags vs matched_functions_percent / complete_data_percent
python tools/audit_matching_status.py --mode both           # false Matching claims (fuzzy < 100) + free wins (already 100%, still NonMatching)
```

`rawdiff` every hit before flipping a status either way.

## The `@note Match:` line

Lives in the doc comment next to `@note Address:`/`@note Size:`. Never
hand-write it: `tools/sync_match_percentages.py --apply` (whole project)
and `tools/update_match_note.py <Func>` (one function) write it from the
objects. The written forms:

- `@note Match: 100%` - byte-identical. Also written when the only
  remaining rawdiff hits are relocation names and `tools/asm_equiv.py`
  proves each pair names the same target (two labels at one address).
- `@note Match: N% (fuzzy) X (objcmp) Y (rawdiff)` - still differs.
- `@note Match: N% (fuzzy) X (objcmp) Y (rawdiff) equivalent` - still
  differs, but `tools/asm_equiv.py` proves it behaves like retail: the same
  instruction stream with registers renamed, every read seeing the value
  from the same instruction. Added only when true, and dropped by the next
  sync if the proof stops holding. It is not a match: the function stays
  NonMatching and the byte counts are still the gap.

Older hand-written forms follow.

- `@note Match: N% (fuzzy)` - `report.json`'s `fuzzy_match_percent`. The
  default, including at 100%.
- `@note Match: N% (instrs)` - `(M-N)/M` from `elfutil.py diff`'s "N
  mismatches of M instructions". Use ONLY when the whole diff is
  anonymous-vs-named relocation naming (SDA pool constants, jump tables,
  string-pool slots; branch-offset cascades caused by such a size delta
  count as naming) and fuzzy is therefore flat wrong. If the diff shows
  genuine reordering, different registers, or different instructions,
  fuzzy is the more representative number - keep `(fuzzy)` and explain
  the reordering in prose.
- Optional `, ceiling` - `N% (fuzzy, ceiling)` - only when `elfutil.py diff
  --full` shows EVERY remaining diff is a known-unfixable class. Currently
  the only such class is MWCC's synthesized int-to-double bias constant
  (`0x4330000000000000`/`...80000000` for a `(f32)(u32)` cast). A
  jump-table naming residual is NOT a ceiling - it's fixable by
  physically splitting the owning file's range and running
  `tools/adopt_unit_symbols.py --apply`. Never `ceiling` on a 100%, or on a
  gap that's only partly understood. `grep -r "ceiling)" src/` lists
  functions not worth reattempting without new evidence.

A handful of old lines are still untagged; they were fuzzy-sourced. Tag
any line you add or edit.

## Collapsing the comment at 100%

At 100% the comment becomes Address/Size/Match plus a plain factual
description. Cut: how the match was achieved, which tool confirmed it,
sibling/cluster cross-references, "no caller found yet"/"names
unconfirmed" hedges, past wrong guesses, and speculation about how widely
something is used.

```
// BEFORE (too much, once 100%):
/**
 * @note Address: 0x800CA1DC
 * @note Size: 0x70
 *
 * Classic AABB-vs-AABB overlap test: box1 is 6 contiguous floats
 * (min.x/y/z then max.x/y/z); otherMin/otherMax are the other
 * box's min/max corners. Returns 1 if the boxes overlap on all 3
 * axes, 0 otherwise. Sibling of the MaybeTestAabbAgainstFrustum
 * cluster. No caller found yet. TRUE 100% via raw_bytes_match - needed
 * all 6 axis checks as a single ||-chained failure condition rather
 * than a &&-chained success condition.
 */

// AFTER:
/**
 * @note Address: 0x800CA1DC
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * Classic AABB-vs-AABB overlap test: box1 is 6 contiguous floats
 * (min.x/y/z then max.x/y/z); otherMin/otherMax are the other
 * box's min/max corners. Returns 1 if the boxes overlap on all 3
 * axes, 0 otherwise.
 */
```

A NonMatching function's gap is live information, but it lives in
`handoffs/`, not in the doc comment: move it there rather than deleting it.
