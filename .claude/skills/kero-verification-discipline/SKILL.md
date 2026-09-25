---
name: kero-verification-discipline
description: Use before trusting ANY "Matching"/"TRUE 100%"/"byte-identical" claim in the Kero (Ribbit King) decomp project - yours, another agent's, or a doc comment's. ALSO use before writing a dispatch prompt that tells another agent how to verify/land a function - copy the exact commands from here (never `ninja build/GKREB2/main.dol` as a success gate). Covers the correct rawdiff invocation, valid vs invalid comparison pairs, the periodic false-claim audit queries, and the standard doc-comment format/notation for stating a function's match status.
---

# Verification discipline (Kero decomp)

## Dispatching another agent to land/verify a function? Paste these commands verbatim

Never tell a dispatched agent (or yourself) to gate success on
`ninja build/GKREB2/main.dol` succeeding - see "Why a Matching claim
matters" below for why that's a no-op check for NonMatching work. Use:

```
ninja all_source                       # real compile-check gate (or: ninja build/GKREB2/src/<path>.o for one file)
ninja build/GKREB2/report.json         # regenerate match percentages
python tools/elfutil.py rawdiff build/GKREB2/obj/<path>.o build/GKREB2/src/<path>.o <symbol>   # obj/ (retail) first, src/ (yours) second
```

## Read disasm before doc comments, not after

When investigating an existing claim - "Match: 100%", "confirmed via
disasm", "dead argument, leftover register" - the comment is not the
starting evidence, it's a claim to check. Go to `rawdiff`/raw disasm
yourself first; only then read the comment to see if it agrees. A
comment already written in the correct collapsed format (see below) is
not the same as its content being correct - it can be stale, or based
on an investigation that stopped one step short. Confirmed repeatedly
in this project: a confident, detailed, correctly-formatted comment is
*more* likely to get accepted without a fresh check than a short
uncertain one, precisely because it reads as already-settled - that
bias runs backwards from actual reliability. If you catch yourself
treating "the comment already explains this" as a reason to skip
`rawdiff`, stop and run it anyway.

## A byte-identical narrower call site does not prove the missing argument is dead

A local extern/call site declared with fewer arguments than the real
callee, confirmed `IDENTICAL` via `rawdiff`, only proves THAT call
site's bytes match - it does not prove the omitted argument is
semantically dead. A genuinely real value can survive silently through
TWO OR MORE call levels with zero codegen trace at any of them (no
`mr`/`fmr` anywhere, since an untouched register costs nothing to
"forward"). Concrete case: `MaybeSetActorField0x17AndExtraDataShortField0x56`
was declared 1-arg because its own call into
`MaybeInitActorCollisionShapeAndLevelExitCallback()` set up zero
explicit args and the bytes matched - but that callee's `b`/`c` params
were genuinely consumed (real collision-scale/polynomial logic), and
this function's own real caller had been passing 3 explicit arguments
in `ActorEventHandlerCluster_8002E934.c` the whole time. Fixing the
signature didn't change a single compiled byte (as expected - the
value was always in the right register); it made the source honest
about the real data flow instead of implying two unrelated
dead-argument cases.

Before accepting a narrower-than-real-callee call site as a genuine
dead argument, check both:
1. **Does the callee's own body actually read the carried-through
   value?** If yes, it's real, not dead - trace where it should really
   come from.
2. **Does the CURRENT function's own real callers pass an explicit
   value for it?** Grep project-wide, not just the first caller found -
   if any do, the current function's declared signature is hiding a
   real parameter it should forward explicitly.

Only treat it as genuinely dead when the callee's body provably never
reads it (see `kero_wider_caller_type_than_callee_storage` memory's
"wider caller / narrower callee" case) or the function has zero known
callers project-wide (in which case say so honestly - "unresolved,
revisit once a caller is found" - rather than declaring it a settled
forwarding idiom).

## Checklist: before every commit that lands or touches a function

Run the WHOLE list below before every commit, not just the one item
that motivated this pass. Caught live: mid-cleanup on a redundant-comment
pass, cut narration correctly but left a percentage duplicated as free
prose ("fuzzy 97.2%") instead of the greppable `@note Match:` line,
which still had the old rounded value - a different bullet on this same
list, missed because attention was tunneled on the bullet that started
the pass. Touching a comment for ANY one reason is your cue to check
it against every bullet here, not just the one you came in for.

- [ ] Before relying on ANY pre-existing doc comment's claim (Match: N%,
  "confirmed via disasm", "dead argument", "leftover register") - re-run
  `rawdiff` yourself, this session, on that specific function. A comment
  in the correct format is not evidence its content is still correct;
  don't skip the check because the comment already sounds settled. See
  "Read disasm before doc comments, not after" above.
- [ ] Before accepting any narrower-than-real-callee call site as a
  genuine dead argument, run the 2-part test from "A byte-identical
  narrower call site does not prove the missing argument is dead"
  above: does the callee's body actually read the carried-through
  value, and does the current function's own real callers (grepped
  project-wide) pass an explicit value for it? A byte-identical
  `rawdiff` on the call site alone is not sufficient.
- [ ] Every function you wrote or edited this pass has an `@note Match: N%`
  line in its doc comment - **always**, not just when it happens to be
  100%. A NonMatching function's real percentage is exactly as
  greppable-required as a Matching one's `100`. See "Writing the
  match-status doc comment" below for the exact line/format. This step
  is easy to skip because it's a small addition made AFTER the
  interesting work (finding the real logic, closing the diff) is already
  done - do it as part of finishing the function, not as a separate
  cleanup pass you might not get back to. `tools/sync_match_percentages.py`
  (next bullet) only CORRECTS an existing `(fuzzy)`-tagged number that's
  drifted - it can't add a line that was never written, so a freshly
  landed function still needs the line added by hand as part of finishing
  it.
- [ ] Before committing, run `python tools/sync_match_percentages.py`
  (see "Per-function `@note Match:` drift audit" below) and apply any
  fixes it finds - REQUIRED at the end of every batch, not optional,
  regardless of whether you think you touched a percentage this pass.
  This catches drift on EXISTING lines (including ones far away from
  whatever you touched this pass) that the bullet above won't - it's a
  whole-project sweep, not a per-function reminder.
- [ ] Any function that just reached TRUE 100% has its comment collapsed
  down to Address/Size/Match plus a plain factual description - cut the
  verification-process narration (tool names, "confirmed via disasm",
  which declaration order fixed the tie, sibling/cluster cross-references,
  "no caller found yet" hedges, dead-end narration). See "Writing the
  match-status doc comment" below for the full before/after example.
  This is a SEPARATE step from adding the `@note Match:` line above - a
  function can get the line added without getting collapsed, and that's
  an incomplete pass.
- [ ] Any function whose comment you read while touching it for ANY
  reason - not just ones you're writing fresh - gets checked for
  redundancy with the disasm/C source, same as the collapse-at-100%
  bullet above: don't add new redundant sentences, AND cut existing
  ones you notice while you're in there. "I didn't add this cruft" is
  not compliance if you read past it and left it. If a sentence just
  restates an assignment/call in English - `"sets +0x17 to 0x13"` next
  to a line that already reads `*(s8*)(actor+0x17) = 0x13;` - delete
  the sentence; reading the line tells you that already. A comment
  earns its place only by stating something NEITHER the C source NOR
  the disasm can show on their own: real semantic intent/purpose (what
  this is FOR, not what it does), cross-file/project-wide facts a local
  read can't produce, or a name for something the code only expresses
  positionally (an offset, a magic constant). Applies at any match
  percentage, not just 100% - a NonMatching function's residual
  explanation should describe the current GAP, not chronicle every past
  fix that already got the rest of it working.
- [ ] If a function is still named `fn_XXXXXXXX` but its doc comment (or
  the `configure.py` comment you're about to write) confidently describes
  concrete behavior - not hedged with "unclear"/"unconfirmed"/"no caller
  found yet" - rename it now (`tools/elfutil.py rename`) instead of
  leaving the placeholder name and parking the explanation in prose. A
  long confident description attached to an `fn_` name is the signal to
  rename, not a substitute for it - see
  `rename_once_confirmed_dont_just_comment` memory. **`Maybe`-prefix
  only at genuine ~50% confidence** (real uncertainty about what the
  function is FOR, not just "can't prove the original dev's exact name")
  - at ~85%+ confidence, drop the prefix and use a plain descriptive
  name. Per `maybe_naming_convention`: don't reach for `Maybe` as a
  reflexive hedge once you're actually confident.
- [ ] `configure.py`'s `Object(...)` flag for the file matches what you
  actually verified (`Matching` only once every function in that file is
  a real 100%).
- [ ] Once a file's `Object(...)` line flips to `Matching`, its trailing
  `#`-comment must be REMOVED ENTIRELY - no bare name either, nothing
  (user directive, 2026-09-18). Everything a `Matching` line's comment
  might say (real name, real behavior, that it's byte-exact) is trivially
  cross-referenceable from the `.c` file itself, which already carries
  the real doc comment - any trailing comment at all on a `Matching`
  entry is pure duplication, not new information. Same for that
  function's `splits.txt` entry.
- [ ] **A match percentage NEVER appears in a `configure.py` comment,
  Matching or NonMatching - that number belongs in the `.c` file's own
  `@note Match: N%` line, nowhere else** (user directive, 2026-09-18,
  overriding this skill's own earlier "NonMatching keeps its residual
  explanation in configure.py" guidance - the residual EXPLANATION can
  still live in configure.py if genuinely useful there, but never the
  percentage itself). When writing or syncing a `configure.py` comment,
  strip any `N% fuzzy`/`N% match`/`NN/MM mismatches`-style figure on
  sight, whether it's stale or was just freshly re-verified - re-verifying
  a number is not a reason to write it down twice.
- [ ] **If every `return` statement in a function needs an explicit cast
  to match its own declared return type, that's a signal the FUNCTION's
  return type needs re-evaluation, not that the casts are fine as-is**
  (user directive, 2026-09-18: "if every return needs a cast, your
  return type needs reevaluation"). Concrete tell: `return (s32) obj;`
  where `obj` is already declared as a real pointer type (`Actor *obj =
  ...;`) inside a function still declared to return `s32` - the cast is
  doing real work (discarding the known-real type), not just silencing
  a warning. Retype the function's own signature to the real type
  directly, update its header, and fix every real call site to cast
  explicitly at the point it narrows the result back down (e.g. into a
  generic `s32 result` scratch field) - don't leave the narrowing cast
  sitting inside the function pretending the return type is honest.
  Confirmed twice in one pass (`fn_8008787C`,
  `AllocChildActorWithShapeRecordBuffer`, Kero project) - both were
  return-type-only fixes, safe to apply even to a function whose
  internals are still being chased for a real NonMatching residual,
  since retyping a signature never changes codegen on its own.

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

## A "relocation differs" hit isn't always real

Before treating one as real, resolve both sides' relocation target to a
real numeric address yourself and compare those, not the raw names -
`raw_bytes_match` already does this automatically for known aliasing
patterns (dtk auto-suffixed names, symbols.txt names, section-relative
same-object references), but cross-check against `report.json`'s
`fuzzy_match_percent` for that function too if a hit still looks
suspicious.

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

**This query alone has a confirmed blind spot** (`kero_matching_audit_blind_spot`
memory): once a file is flagged `Object(Matching, ...)`, `matched_functions_percent`
can read back 100% even when the file's real bytes are NOT byte-exact -
found via `game/fn_800AA430.c`, Matching-flagged at only 98.7-98.9%
`fuzzy_match_percent` per function, which the query above did not catch.
Also periodically scan `Object(Matching, ...)` files directly for any
function with `fuzzy_match_percent < 100.0` (the same near-100% list
you'd scan for quick NonMatching wins) - that's what actually caught this
one.

**`fuzzy_match_percent` vs. a strict instruction-position count**: see
"Writing the match-status doc comment" below for the canonical rule
(fuzzy by default, positional-count substitution only for the narrow
pure-relocation-naming case) and the `ResetThrowResultLayoutPhase1/2.c`/
`fn_800B6FE0` incident that motivated it - don't re-derive or restate the
rule here, that section is the one source of truth for it.

**Inverse audit (find free wins)**: query units where `metadata.complete`
is `False` but every function already shows `fuzzy_match_percent == 100.0`
- independently `rawdiff` each candidate before flipping its status
(fuzzy 100% is a different metric than raw bytes, same caveat as always).

### Per-function `@note Match:` drift audit - `tools/sync_match_percentages.py`

Everything above audits `Object(Matching, ...)` file-level status. A
SEPARATE, much more common failure is a per-function `@note Match: N%
(fuzzy)` doc-comment line drifting out of sync with `report.json`'s live
value - not because the claim was ever false, but because later work in
the same file (or a shared header/canonical-signature change elsewhere)
moved the number without anyone updating that one comment line. One
project-wide sweep (2026-09-25) found over a dozen of these, split
roughly evenly between "looks worse than it now is" (a real fix landed,
comment never updated - a genuine free win hiding in plain sight) and
"looks better than it now is" (a real regression, or just a stale number
from before a related file's own signature change moved this one).

**Required, not optional**: run `tools/sync_match_percentages.py` at the
end of EVERY batch of changes, before committing - not just when
specifically hunting for stale claims. It's fast (pure regex +
`report.json`, no compilation) and conservative (only compares
`(fuzzy)`-tagged claims, never touches an `(instrs)`-tagged or free-text
line, skips any function name it can't resolve to exactly one
report.json entry, and edits only the numeric literal - nothing else in
the line or surrounding prose), so there's no excuse to skip it:

```
ninja build/GKREB2/report.json
python tools/sync_match_percentages.py              # dry run, prints every drift found
python tools/sync_match_percentages.py --apply      # writes the fixes
git diff                                            # review - each hunk should be a 1-line numeric change
ninja build/GKREB2/ok                               # confirm the invariant before committing
```

**Still read the `git diff`, don't just trust-and-commit**: a claim that
jumped a LOT (e.g. 60%->100%) is worth an independent `rawdiff` spot-check
(the tool trusts `report.json`, which is itself derived from a build that
might be stale if you forgot to rebuild first) before treating it as a
real, landed fix worth calling out on its own.

## Two more checks worth running on any WIP claim

- **Physically splitting a file's owned address range (see
  `kero_switch_jumptable_ceiling_is_fixable` memory) needs a real linked-DOL
  diff, not just per-symbol rawdiff.** If a new split boundary isn't
  8-byte aligned, `mwld` silently shifts the FOLLOWING object 4 bytes in
  the final link - invisible to `rawdiff` (which only compares objects in
  isolation) and only caught by `python configure.py --map && ninja
  build/GKREB2/main.dol && python tools/dol_first_diff.py` (or `ninja
  build/GKREB2/ok`). Always run one of these as the LAST step after any
  splits.txt boundary change, even when every individual symbol rawdiffs
  clean.

- **A data file's Matching claim also needs its section layout checked.**
  `python tools/matching_section_audit.py` compares section names/sizes
  between each Matching unit's `obj/` and `src/` objects. Per-symbol
  rawdiff passes even when the whole object compiles into `.data` instead
  of `.rodata` (missing `const`) or pads odd-sized `char[]` arrays that
  retail packs - `sweep_data_80143640.c` stayed falsely Matching that way
  for two weeks and shifted every later data section in main.dol.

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

## Writing the match-status doc comment

Every landed function's doc comment carries a greppable
`@note Match: N%` line, in the same block as the existing `@note Address:`/
`@note Size:` lines - not free-text phrasing ("TRUE 100%", "byte-identical",
"raw_bytes_match IDENTICAL" are all the same fact spelled 4 different,
non-greppable ways). Never fabricate a percentage - omit the line if it's
genuinely never been diffed.

**`@note Match: N%` always states exactly ONE number, and the line ALWAYS
names which metric produced it - never leave the metric implicit, even
for the common case.** Two metrics exist project-wide and they are NOT
interchangeable, so the tag is mandatory every single time, with no
"default that doesn't need saying". `(fuzzy)` is the cheap default path -
it's already sitting in `report.json`, no extra tool call needed - so
reach for `(instrs)` only once you already have a concrete, specific
reason to distrust `fuzzy_match_percent` for this one function (see
below), never as a routine second check run on every function "just in
case":

- `@note Match: N% (fuzzy)` - `N` is `report.json`'s own
  `fuzzy_match_percent`. This is the normal case for almost every
  function, including a confirmed TRUE 100% (fuzzy_match_percent is
  100.0 there too) - still write `(fuzzy)`, don't drop the tag just
  because it's the common case.
- `@note Match: N% (instrs)` - `N` is an instruction-diff-derived
  percentage from `elfutil.py diff`'s "N mismatches of M instructions"
  output, computed as `(M-N)/M`. Use this tag ONLY when you've confirmed
  `fuzzy_match_percent` is flat wrong for this specific function - i.e.
  `raw_bytes_match`/`rawdiff` shows real diffs that are PURELY
  anonymous-vs-named relocation naming (SDA float/double pool constants,
  jump tables, string-pool slots - see "A 'relocation differs' hit isn't
  always real" above) with no other divergence; cascading branch-target
  shifts caused only by an earlier such naming difference's size delta
  don't count as "other divergence". This REPLACES the `(fuzzy)` value
  for that function - never write both a `(fuzzy)` and an `(instrs)`
  percentage on the same `@note Match:` line, and never invent a third
  tag or leave a number untagged.

**Do NOT apply that substitution when the underlying diff shows genuine
multi-instruction REORDERING** (retail batches several loads together
that this compile interleaves with stores instead, or a different
statement/scheduling order generally) rather than pure naming - in that
case `fuzzy_match_percent`'s sequence-alignment scoring is legitimately
MORE representative of true code similarity than a strict instruction-
position count, and overriding it with the harsher positional number is
itself a mistake, not a fix. A real incident: `ResetThrowResultLayoutPhase1/2.c`/
`fn_800B6FE0` (`TestNodeCollisionCluster.c`) looked "regressed" purely
from this confusion; a truly standalone isolated recompile proved
`fuzzy_match_percent`'s original number (74.72%/78.5%/23.86%) was right
all along and the positional count was just measuring reordering, not a
real regression or a wrong claim. When you genuinely need to describe
BOTH facts (the real fuzzy score AND that a strict count reads much
lower due to reordering), put the fuzzy percentage on the `@note Match:`
line and explain the reordering in the prose below it - never as a
second number on the `@note Match:` line itself.

**When in doubt which case applies**: read the actual `elfutil.py diff`
output. Every line reading "relocation differs" with otherwise-identical
operands (same mnemonic, same registers, only the symbol name/`@N` differs)
is the naming class. Any line showing genuinely different instructions,
different registers on non-naming grounds, or a different operation order
is the reordering class - trust `fuzzy_match_percent` there.

**Optional third token: `, ceiling`** (introduced 2026-09-19, CORRECTED
2026-09-24 - see `kero_switch_jumptable_ceiling_is_fixable` memory) -
append to either tag (`N% (fuzzy, ceiling)` or `N% (instrs, ceiling)`)
when you've confirmed EVERY remaining diff belongs to a known
unfixable-from-C-source class, not just "haven't tried hard enough
yet." **An anonymous-vs-named JUMP TABLE relocation is NOT this class
anymore - it has a real, confirmed fix** (physically split whichever
file already owns the table's address range so your own function can
claim that sub-range, then `tools/adopt_unit_symbols.py --apply`; see
that memory for the full recipe) - attempt it before ever reaching for
`ceiling` on a jump-table-only residual. The one remaining known
unfixable class is a compiler-SYNTHESIZED magic-double int-to-double bias constant
(`0x4330000000000000`/`...80000000`, auto-generated by MWCC for a
`(f32)(u32)` cast) with no C-level literal to extern. Confirming
`ceiling` takes the same real verification work as confirming the
percentage itself - enumerate each remaining diff via `elfutil.py diff
--full` and check it against these classes, don't guess. A residual
that's PARTLY one of these classes and PARTLY something unconfirmed
(a still-open register-tiebreak, an unexplained addressing idiom) does
NOT get `ceiling` - the tag means the WHOLE remaining gap is
understood and permanently closed, not just part of it.

**Never write `ceiling` on a genuine 100%.** At 100% there is no
residual left to call permanently stuck - the tag would be vacuous,
and it would also fight the collapse rule below (once TRUE 100%, the
whole comment strips down to bare facts, no verification narration -
`ceiling` is exactly the kind of process narration that rule cuts).
`ceiling` only ever pairs with a real `<100%` number.

**Why this exists**: without a greppable marker, "is this residual
worth re-investigating" has to be re-derived from scratch by reading
prose every time - confirmed as real wasted effort 2026-09-19, when
the same anonymous-jumptable and magic-double classes were
independently rediscovered on 5 different functions
(`GXInitLightSpot`, `AllocActor`, `getTiming`, `GXGetTexObjLODAll`,
`DVDCheckDisk`) in one session. `grep "ceiling)" -r src/` now finds
every function where further investigation is a waste of time without
new evidence (a tooling/compiler-version change, most likely) - same
"don't re-attempt without new evidence" spirit as a CLOSED memory
entry, but attached directly to the function it describes instead of
living only in a separate memory file.

**The `(fuzzy)`/`(instrs)` tag is a NEW convention (introduced 2026-09-18)
- the vast majority of already-existing `@note Match: N%` lines project-
wide predate it and are untagged.** An untagged existing line was always
implicitly fuzzy-sourced (that was the only metric ever used before this
convention existed), so don't treat an untagged line you encounter as
wrong or in need of an urgent fix on its own - retrofitting the whole
project's existing lines is a separate, large, not-yet-started future
backlog item. What this convention requires is: any `@note Match` line
you ADD or EDIT from now on gets the explicit tag, full stop - new/edited
lines and old untouched ones are allowed to look different until that
future retrofit happens.

Once a function reaches 100%, its ENTIRE comment collapses to just
Address/Size/Match plus a plain factual description of what the code
does - full stop. Doc comments state facts about the code, never narrate
the verification process. Cut, once 100% is confirmed:
- how the match was achieved ("needed all 6 axis checks expressed as a
  single ||-chained failure condition...")
- which tool confirmed it ("via raw_bytes_match", "via decomp-permuter")
- sibling/cluster cross-references ("Sibling of the MaybeTestAabbAgainstFrustum/
  fn_800B5B54 AABB-cluster functions")
- "no caller found yet" / "real struct/field names unconfirmed" hedges
- narration of a past wrong guess or investigation dead-end
- speculation about how many places use a type/struct/function ("expect more consumers as more of the codebase lands", "the only user so far") - adds nothing regardless of whether it's true; a struct's doc comment states what the type IS, not how popular it might become

```
// BEFORE (too much, once TRUE 100%):
/**
 * @note Address: 0x800CA1DC
 * @note Size: 0x70
 *
 * Classic AABB-vs-AABB overlap test: box1 is 6 contiguous floats
 * (min.x/y/z then max.x/y/z); otherMin/otherMax are the other
 * box's min/max corners. Returns 1 if box1's min is within
 * otherMax and box1's max is within otherMin on all 3 axes (i.e.
 * the boxes overlap), 0 otherwise. Sibling of the MaybeTestAabbAgainstFrustum/
 * fn_800B5B54 AABB-cluster functions. Real struct/field names
 * unconfirmed; no caller found yet (0x800CA150's own bl target,
 * not yet identified itself). TRUE 100% via raw_bytes_match - needed
 * all 6 axis checks expressed as a single ||-chained failure
 * condition (matching retail's single shared "return 0" jump target)
 * rather than a &&-chained success condition (which instead compiled
 * <=/>= into extra cror+mfcr flag-combining instructions).
 */

// AFTER (correct):
/**
 * @note Address: 0x800CA1DC
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * Classic AABB-vs-AABB overlap test: box1 is 6 contiguous floats
 * (min.x/y/z then max.x/y/z); otherMin/otherMax are the other
 * box's min/max corners. Returns 1 if box1's min is within
 * otherMax and box1's max is within otherMin on all 3 axes (i.e.
 * the boxes overlap), 0 otherwise.
 */
```

A NonMatching function with a real residual keeps its full explanation -
those caveats are live, useful information there, not process narration.
It just also gets the `@note Match: N%` line up top. When unsure whether a
comment counts as "confirmed enough to collapse," leave it alone: a false
negative (leaving cruft) is cheap, a false positive (deleting a
still-relevant caveat) is not.
