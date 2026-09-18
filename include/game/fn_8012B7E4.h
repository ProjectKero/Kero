#ifndef GAME_FN_8012B7E4
#define GAME_FN_8012B7E4

#include <dolphin/types.h>

/*
 * Not yet decompiled (still an evidenced-extern gap). Ground-truth disasm
 * (build/orig_main.dol @ 0x8012B7E4-0x8012BAD0, the WHOLE function body)
 * confirms exactly 5 real arguments are consumed at entry -
 * r3/r4/r5/r6/r7 each get an explicit `mr` into a callee-saved register
 * (r24/r26/r27/r21/r20) - and r3 returns a real s32 status (0 on an early
 * out-of-range bail, 1 on the normal path).
 *
 * IMPORTANT re-derived finding (2026-09-18): every one of this project's
 * 6 existing callers names the 2nd argument "kind" (as if it selects a
 * behavior), but disasm shows it is genuinely just an ITERATION COUNT -
 * the sole other use of that register (r26) in the whole function is the
 * final loop-bound compare (`cmpw r28, r26`). The 3rd argument (r27) is
 * walked as an array of `s16` (`lhz ...; addi r27, r27, 2` each
 * iteration) and the 4th argument (r25/r6) is written a `Vec3` (12 bytes)
 * per iteration (`addi r25, r25, 0xc`) - i.e. this is really
 * "for i in 0..count: outArray[i] = f(actor, indices[i])", not a
 * kind-dispatch. Existing callers' own local struct/array shapes at
 * their own call sites (all currently passing count 1-3) were not
 * re-verified byte-for-byte against this array reading (out of scope for
 * this pass - a real follow-up would re-check each caller's own 3rd/4th
 * argument object sizes against `count`), so parameter names below stay
 * deliberately generic (`void *`) rather than asserting `s16 *`/`f32 *`
 * array types this pass didn't fully chase into every caller.
 *
 * A 6th argument appears at 4 of this project's 21 real call sites
 * (project-wide; ~19 more real call sites exist elsewhere in the binary,
 * unclaimed by any landed .c file yet). Confirmed via disasm at every one
 * of this project's own 6-arg call sites (DispatchActorMovementState.c
 * x2 "arr" + x2 "NULL", UpdateCorridorFollowVariantMovementState.c x1
 * "arr2", UpdateSwingCorridorMovementState.c x1 "arr" + x1 "NULL"): the
 * real callee (per the disasm above) never touches r8 at all, in any code
 * path. At the "arr" sites, r8 happens to still hold a real, genuinely-
 * live value at the call purely because it was needed moments earlier for
 * an unrelated node-field copy (dropping it as an argument is a pure
 * no-op - the value stays live for its OTHER use regardless). At the
 * "NULL" sites, retail's own disasm has NO r8 setup whatsoever - the
 * previous 6-arg extern's literal `NULL` 6th argument was genuinely
 * fictional and caused a real spurious `li r8, 0` this project's own
 * compiled output had that retail never did. Fixed by dropping the 6th
 * argument everywhere (matches or improves every site).
 */
s32 fn_8012B7E4(void *actor, s32 count, void *indices, void *outArray, s32 flag);

#endif
