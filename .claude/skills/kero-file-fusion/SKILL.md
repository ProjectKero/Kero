---
name: kero-file-fusion
description: Use when merging numbered split files (foo.c/foo_2.c/foo_3.c or address-contiguous fragments) back into one canonical file in the Kero decomp project - covers how to find real candidates, the mechanics, and the checks that catch cross-TU bugs a merge exposes. Prioritize OS/SDK clusters with a known real TU boundary over anonymous game/ address-contiguity.
---

# File fusion (Kero decomp)

Many files were split apart while landed incrementally, before their mutual
address-contiguity (or shared real-TU identity) was noticed. Merging them
back to match the real retail single-file structure isn't just tidiness -
see "Why bother" below.

## Where to spend fusion effort

**Prioritize OS/SDK clusters with a concretely-known real TU boundary over
blind anonymous `game/fn_*.c` address-contiguity.** Fusing unnamed `game/`
functions purely because they're address-contiguous is reversible and
low-risk, but isn't where confidence is highest - if merging unnamed
functions anyway, name them first so the confidence level is visible, not
just implied by proximity.

**Finding real SDK/OS candidates**: scan for numbered-suffix clusters under
`src/dolphin/` specifically:
```
ls src/dolphin/*/ 2>/dev/null | grep -E "_[0-9]+\.c$" | sed 's/_[0-9]*\.c$//' | sort -u
```
This surfaces base names with multiple numbered fragments (e.g. GXBump,
GXFrameBuf, GXPixel, GXTev, GXTexture, OSRtc, Pad, vi) - real SDK/OS
territory where a fragment's own doc comments will typically already cite
pikmin2/tww/ac-decomp verbatim matches. That citation - not just the
numbering - is the real confidence signal.

`tools/fusion_scan.py` is the general-purpose tool: parses `splits.txt` for
address-contiguous `.text` runs, cross-referenced against `configure.py`
Matching/NonMatching status. `--same-status` is the safe default (uniform
status); omit it to also see mixed-status runs (still mergeable, just
verify every function individually post-merge). Run this FIRST before
manually hunting.

**A whole contiguous run is not automatically one real file.** A big
address-contiguous block can be several genuinely SEPARATE real library
source files that just happen to link adjacently (e.g. a whole
TRK_MINNOW_DOLPHIN/MSL block - each `MSL/qsort.c`, `MSL/string.c`, etc. is
its own real file, not a fragment of one). The numbered-suffix-of-one-
basename pattern is what actually distinguishes "fragments of one real
split file" from "several real files that happen to be neighbors" - don't
merge unrelated-but-adjacent library files.

## Why bother - real bugs a merge exposes

File-fusion isn't cosmetic. Two separate files that were secretly part of
one retail TU can carry a genuinely MISMATCHED signature across their
`extern` declarations that separate compilation never cross-checks (each
side's own TU only cares about its own prototype) - the merge forces both
into one TU and MWCC's redeclaration-conflict error catches it immediately.
The same applies to two files each independently defining the identical
absolute-address global (a duplicate hardware-register/global definition
across files that were really one TU) - check for this explicitly on every
merge (grep both files for any non-`extern` global/bitfield definition, not
just function signatures).

An artificial split from an unresolved gap isn't just an inconvenience -
it can silently CAP match quality on functions far from the gap itself,
purely from register-pressure/scheduling context changing. Always try to
close the blocking gap and recombine rather than accepting a permanent
split, once the gap is solvable.

**Fusing can also REGRESS a previously-correct function via over-inlining
- always check function LENGTH, not just diff count, after merging.** A
function with exactly one call site in its old, smaller TU can be a
tempting target for MWCC's `-O4` auto-inliner once merged into a bigger
TU with more surrounding functions calling it; the callee gets folded
whole into the caller even though retail's real (also-one-TU) build
doesn't do this - often because retail's real source carries `ASSERTMSG`-
style calls that keep the callee just above the inliner's size threshold,
while Kero's NDEBUG-stripped build doesn't have that natural size floor.
Symptom: a function's compiled byte LENGTH balloons by roughly another
function's whole size, and `raw_bytes_match` reports a huge, cascading
diff count. Fix with `#pragma dont_inline on`/`reset` wrapped around the
CALLERS, not the callee - wrapping the callee also suppresses its own
required internal inlining of whatever IT calls (confirmed directly: it
disables the auto-inliner for the whole wrapped region, both directions,
not just "this function is non-inlinable at outside call sites"). If the
callee is itself only reachable from ONE caller that also needs something
else inlined internally, this can become a genuine unresolved conflict
(wrapping either side breaks the other requirement) - documented as a
real open residual is fine when this happens, don't force a bad tradeoff.

## Mechanics

1. Merge the C source in real ADDRESS order - order matters, MWCC emits in
   source order and it must match `splits.txt`'s claimed range.
2. Consolidate every constituent file's own partial/offset-based struct
   view into ONE real canonical struct definition, if the files had been
   independently reverse-engineering slices of the same shared global.
   **If every file's independently-derived field offsets agree exactly with
   the canonical struct, that agreement is itself strong evidence they're
   really one TU** - worth checking explicitly on any SDK fusion with
   multiple partial-struct files.
3. Drop now-redundant per-file `extern`/typedef/register-index-macro
   duplication - check whether a local `#define` block duplicates a shared
   header (e.g. `hw_regs.h`) that the base file already includes but a
   split file didn't.
4. Check for a duplicated `static` helper defined identically in 2+ of the
   constituent files - **before assuming you must preserve both as distinct
   symbols, check via `nm` whether either produced a real out-of-line copy
   in the pre-merge `.o`s.** If both were fully inlined at their (single)
   call sites with zero binary trace, collapsing to one shared source
   definition is safe. If either had a real out-of-line copy, merging to
   ONE call site can change whether CodeWarrior still inlines it (see
   `kero-register-tiebreak`'s linkage-as-lever note) - verify via a real
   rebuild either way, don't assume either direction is free.
5. Collapse the `splits.txt` entries into one range, collapse the
   `configure.py` `Object()` entries into one with a merged comment
   (combined status is `NonMatching` if ANY constituent function is - a
   `Matching`+`NonMatching` merge does NOT lose per-function tracking,
   `raw_bytes_match` still checks by symbol name regardless of the file's
   own flag).
6. Delete the absorbed file(s), `rm build/GKREB2/config.json` to force a
   re-split, `python configure.py && ninja`.
7. **Verify EVERY function individually, properly** - see
   `kero-verification-discipline` for the full method. In short: capture
   real pre-fusion `src/`-compiled bytes per function (NOT `obj/` - obj/ is
   retail passthrough and comparing obj/-vs-obj/ across a fusion is a
   tautology that proves nothing about your merge) via `raw_symbol_bytes`
   BEFORE editing source (the stale `.o` files remain valid as long as no
   rebuild has happened yet), then diff every one against the post-fusion
   `src/`-compiled bytes. Also check `report.json`'s per-function
   `fuzzy_match_percent`/`matched_functions` for the merged unit are
   unchanged from the pre-fusion per-file values.

## Header/naming cleanup after a merge

When the fused functions share a genuine real-world relationship (a
create/resume/isRunning/destroy lifecycle cluster), rename the FILE to
reflect that relationship rather than keeping whichever constituent
filename happened to sort first - and make sure a real header exists
declaring every function in it. If no header exists at all for the merged
content, that's a bug, not a neutral state. Before finishing, grep the
WHOLE project for any OTHER file still referencing the pre-fusion names or
old per-function headers - a stale scattered extern isn't just style, it
can hide an active dangling-symbol bug that only detonates once the
referencing file itself later stops being NonMatching (NonMatching files
never get real-link-tested, so a broken extern reference can sit
undetected indefinitely).

## Process gotcha

Editing `configure.py` programmatically via a Python list-slice replacement
is fast but an off-by-one bound can silently delete an UNRELATED
neighboring `Object()` entry that happens to sit right after the merge
target - the build fails later with "Missing configuration for X.c," not an
obvious signal at edit time. **Always grep the surrounding lines
immediately after any Python-slice-based `configure.py` edit** to confirm
nothing adjacent got silently eaten.

`python3` on this machine resolves to the Windows Store's no-op alias
(prints "not found" and exits, but can appear to "succeed" silently in a
heredoc) - use the real `python` binary for one-off verification scripts.
