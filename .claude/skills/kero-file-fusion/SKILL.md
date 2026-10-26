---
name: kero-file-fusion
description: Use when merging numbered split files (foo.c/foo_2.c/foo_3.c or address-contiguous fragments) back into one canonical file in the Kero decomp project, or when a project-side split forces duplicated types/externs - covers how to find real candidates, the mechanics, and the checks that catch cross-TU bugs a merge exposes. Prioritize OS/SDK clusters with a known real TU boundary over anonymous game/ address-contiguity.
---

# File fusion (Kero decomp)

Many files were split while being landed incrementally, before anyone
noticed they were one retail translation unit. Merging them back is not
cosmetic - see "Why fuse".

## Finding candidates

1. **Run `python tools/fusion_scan.py` first.** It parses `splits.txt` for
   address-contiguous `.text` runs and cross-references
   Matching/NonMatching status in `configure.py`. `--same-status` is the
   safe default; without it you also see mixed-status runs (still
   mergeable - verify every function afterwards).
2. **Prefer OS/SDK clusters with a known real TU boundary.** Numbered
   fragments of one base name under `src/dolphin/`:
   ```
   ls src/dolphin/*/ 2>/dev/null | grep -E "_[0-9]+\.c$" | sed 's/_[0-9]*\.c$//' | sort -u
   ```
   A fragment's doc comment citing a pikmin2/tww/ac-decomp single-file
   match is the real confidence signal, not the numbering. Fusing anonymous
   `game/fn_*.c` purely on contiguity is low-risk but lower confidence;
   name the functions first so the confidence level is visible.
3. **Duplicated types/externs are a fusion signal.** When project-side
   split files each need their own copy of a shared type, struct or extern
   block just to compile, check `config/GKREB2/splits.txt` for
   contiguity (`.text` AND any `.data`/`.rodata`) before adding a shared
   header. If contiguous, and 2-3 reference decomps keep that code in one
   file (often `static`, no header), fusing is the retail-accurate fix.
4. **A contiguous run is not automatically one file.** Adjacent real
   library files (e.g. `MSL/qsort.c`, `MSL/string.c`) link next to each
   other. Only fuse fragments of ONE real file.

## Why fuse

- **It catches cross-TU bugs.** Separate files can carry mismatched
  `extern` signatures for the same symbol, or two definitions of the same
  absolute-address global; one TU makes MWCC report the conflict. On every
  merge, grep both sides for non-`extern` global/bitfield definitions as
  well as prototypes.
- **An artificial split can cap match quality** on functions far from the
  split point, because register pressure and scheduling depend on the
  surrounding TU. When the gap that forced a split is solvable, close it
  and recombine rather than accepting the split permanently.
- **It can restore real linkage.** Functions that had to become non-static
  only because the split separated caller and callee can go back to
  `static` - re-verify with `rawdiff`, since linkage changes inlining (see
  `kero-register-tiebreak`, linkage lever).

## Mechanics

1. **Before editing**, capture every function's current `src/`-compiled
   bytes via `raw_symbol_bytes` (the existing `.o` files are valid until
   the next rebuild). Baseline rules: `kero-verification-discipline`.
2. Merge the C source in REVERSE address order. Game code (every `game`
   and `game/sweep` lib) is compiled with `-inline auto,deferred`: MWCC
   emits functions in reverse definition order, while literal and
   constant pools stay in definition order. The highest-address function
   is defined first, and a function can inline a helper defined after it.
   `elfutil.py fuse` does this for `game` paths; other libs stay in
   address order.
3. Consolidate each fragment's partial/offset-based view of shared
   globals into ONE canonical struct. Agreement of independently derived
   offsets with the canonical struct is itself evidence of one TU.
4. Drop redundant `extern`/typedef/register-macro duplicates, including a
   local `#define` block that duplicates a header (e.g. `hw_regs.h`) the
   base file already includes.
5. A `static` helper defined identically in 2+ fragments: check with `nm`
   whether either produced an out-of-line copy. If both were fully
   inlined, one shared definition is safe; otherwise merging call sites
   can flip inlining - rebuild and verify.
6. Collapse the `splits.txt` entries into one range and the `configure.py`
   `Object()` entries into one (NonMatching if any constituent function is;
   per-function `rawdiff` still works by symbol name). `elfutil.py fuse`
   automates this for plain single-`.text` files; do multi-section files
   by hand. After a scripted `configure.py` edit, check the neighbouring
   entries - an off-by-one slice can delete an unrelated `Object()` and
   only fail later with "Missing configuration for X.c".
7. Delete absorbed files, `rm build/GKREB2/config.json`,
   `python configure.py && ninja`.
8. **Verify every function**: `src/` after vs the step-1 `src/` baseline,
   plus `obj/` vs `src/` via `rawdiff`, plus unchanged `report.json`
   values for the unit. Also check **function length**, not just diff
   count (see over-inlining below).
9. **Verify data per unit, not just the DOL hash.** A NonMatching unit
   links retail's own object, so `build.sha1` passes whatever its source
   does. Refresh the fused unit's `symbols.txt` names for its data
   sections, then compare each unit's `matched_data` with the old units'
   sum. A shortfall can be a real TU boundary: each TU's `.data` starts
   8-aligned, so a 4-byte gap in retail's `.data` (an object at +0x88
   where the fused file puts it at +0x84) marks where one file ended.
   Example: the script natives split into KeroNatives.c and
   GimmickNatives.c at 0x80167D18.
   `.bss` works the same way: each TU's uninitialized globals start
   8-aligned, so a 4-byte gap after an object is the next TU's
   alignment, not padding inside the object. Define each global in the
   file that owns it, and end that file's `.bss` split at its last
   object, not at the next TU's start.

## Over-inlining after a merge

A callee with one call site in a bigger merged TU can get folded whole
into its caller by the `-O4` auto-inliner even though retail kept it
out-of-line (retail's real source often carries `ASSERTMSG`-style calls
that keep the callee above the size threshold; Kero's NDEBUG build lacks
them). Symptom: a function's byte length grows by about another function's
size, with a cascading diff. Fix: wrap the CALLERS in
`#pragma dont_inline on` / `#pragma dont_inline reset` - not the callee,
which would also disable its own required internal inlining. If one
function needs both at once, record the open gap in its handoff note
(`handoffs/`) rather than forcing a bad trade-off.

Under deferred codegen a helper defined anywhere in the TU can be
inlined, so new inlining after a fusion is also a hint that the run spans
two retail files. It is only a hint (see the `ASSERTMSG` explanation
above); prefer data evidence before splitting a run.

What the oracle says about the four `dont_inline` helpers left
(LoadSaveSlotSelectTextureAssets, DrawShopGridBadges,
ClipPolygonAgainstPlane, DrawPicwickScreenBackdrop): each call is a
"bottom-up inline decision" (`tools/oracle/dump.py ... "{'inline_cost':
'NAME'}"`), not a cost estimate. The helper was flagged an automatic
inline candidate when it was defined, and retail's was not. Only
LoadSaveSlotSelectTextureAssets sits at a unit edge (the last function
before 0x8009DB04). The other three are mid-unit, so a file boundary does
not explain them. Each helper has a loop and is defined before its
caller. In gc2's sources the candidate test is `CInline_IsSmallFunction`
(at most 30 statements, at most 1024 bytes of locals), but 1.3.2's
inliner was rewritten (mwcc-tools docs/gc132-differences.md), so the
1.3.2 rule is still open. The other inlining pragmas were fusion
leftovers and are gone (4c0a26f, 5d66fe3).

## One straggler shouldn't hide a verified file

If fusing leaves exactly one function with a real open residual while
everything else verifies, it's fine to split just that function back out
into its own small file so the rest can be `Matching`, rather than letting
one function force the whole file to link retail bytes.

## After the merge

- If the functions share a real relationship (a create/resume/destroy
  lifecycle), name the FILE for it rather than keeping whichever fragment
  sorted first.
- Make sure a real header declares every function in it.
- Grep the whole project for references to pre-fusion names or old
  per-function headers. A stale scattered extern can hide a dangling-symbol
  bug that only fails once the referencing file becomes Matching
  (NonMatching files never link their own code).
