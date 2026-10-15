---
name: kero-union-audit
description: Use when touching a struct union, a cast-heavy accessor, or when asked to audit types in the Kero decomp. Finds unions and casts that are noise - two views of one value where every use could have the real type (an s32 next to an Actor *, a void * next to a typed pointer, two names for one u16) - and collapses them to the one true type.
---

# Unnecessary unions and casts (Kero decomp)

m2c output and early guesses left many fields with several "views": a
union of an integer and a pointer, a `void *` beside the typed pointer,
two names for the same `u16`, or a typed local that every use casts back
(`((Actor *) hitNode)->flags` when `hitNode` is already an `Actor *`).
When every access can legitimately use one type, the extra views are
noise: they hide what the field is and invite bugs (the mirrored-frog bug
came from code mixing `rot[n]` and `basisRowN` views of the same rows).

An earlier pass by another agent found the problem but fixed little. Most
integer/pointer unions are gone from `include/`; what is left is mostly
same-value aliases and redundant casts.

## Is a union real?

A union is legitimate when the bytes really mean different things in
different contexts. The usual case is per actor type, as with
`RenderSlotExtraData`'s `markerTime` (walkers) and `lavaBounces` (the
frog). It is noise when every reader and writer could use one member.
To decide:

1. `grep -rn '\.member\b\|->member\b'` for every member of the union, in
   `src/` and `include/`.
2. If one member's type fits every access (a pointer that is only ever
   stored, compared with NULL and dereferenced as that type; an integer
   that is never dereferenced), the other members are noise.
3. If the accesses split by context (actor type, state, pose), the union
   is real. Keep it and say in each member's comment which context uses it.
4. Several views of one value can be load-bearing for codegen: indexing
   `rot[i]` and naming `basisRow1` can compile differently. Collapse a
   view only if `rawdiff` is unchanged for every function that used it.

## Fixing one

- Keep the member with the real type and the best name; move the others'
  accesses onto it. Put what they documented into its comment.
- Retype locals and parameters instead of casting at each use (see
  `kero-register-tiebreak`: retype the parameter, not a cast local), and
  fix every prototype and call site to match.
- Verify per `kero-verification-discipline`: `ninja build/GKREB2/ok`
  (the DOL must stay byte-identical), then `python
  tools/sync_match_percentages.py` must report no stale notes. A type
  change that moves any function's raw diff is not noise: stop and
  find out why.

## Current candidates (2026-10-15)

- `Actor.param2` / `Actor.shapeIndex` (0x14): two names for one `u16`,
  whose meaning varies by actor type.
- `Actor.freeListNext` (`void *`) / `Actor.resultNext` (`Actor *`) at
  0x1C: check whether the free list links actors. If it does, one
  `Actor *` field covers both uses.
- `Actor.rotMtx` / `rot[3]` / `basisRow0..2` at 0x44: three views of the
  same nine floats. Check which ones codegen needs before collapsing.
- Casts back to a variable's own type, e.g. `((Actor *) hitNode)` in
  `src/game/ActorMovement.c`. Find them with `grep -rnE '\(\(Actor \*\)
  [a-z]\w*\)'` and check each variable's declared type.
- `Scene.h`'s camera unions (0x35C on) overlay per-camera-status fields.
  These are likely real; confirm per status before touching them.
