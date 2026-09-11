#include <dolphin/types.h>
#include "game/SaveSlotState.h"
#include "game/MaybeSetUnlockFlag.h"

/**
 * @note Address: 0x800CECD4
 * @note Size: 0x120
 *
 * Sets bit `a & 7` of the active save slot's "achievement/unlock" flag
 * byte-array at `g_currentSaveSlot + 0xF0 + ((a >> 3) + 1)` (i.e. byte
 * `0xF1 + (a >> 3)`), documented in include/game/SaveSlotState.h as a
 * SEPARATE 8-bit-per-byte flag array from the +0x32 Bottle Cap bitmask.
 * If the bit is already set this is a no-op. Otherwise it sets the bit
 * and marks the slot dirty via a 1-byte flag at +0xF0. Flag 7 is a
 * "meta" flag gated on flags 0-6 all already being set (falls through
 * without setting anything if any of the 7 prerequisite bits is clear).
 * 6 real callers project-wide pass literal values 0-8:
 * game/ResultsStateExit.c (0, 2, 5), game/fn_80008A8C.c (3),
 * game/ActorEventHandlerCluster_80026A30.c (1, 4, 6 - Bottle Cap
 * milestone counts 10/20/30) and game/ApplyUnlockMask.c (7, 8 - unlock
 * mask bits 0x20/0x10).
 *
 * TRUE 100% (raw_bytes_match: IDENTICAL). The 2 real call sites of
 * BitAnd below aren't semantically necessary (a plain `&` gives the same
 * logic) - they're a real, decomp-permuter-found register-allocation
 * boundary: without them MWCC keeps the unrolled-loop iteration value
 * live in r8 across the whole prerequisite-check block, while retail
 * reuses r0/r3 fresh in each of the 7 unrolled blocks (no persistent
 * loop-carried register). Every other call site variant tried (a plain
 * `for`, `do-while`, manual reassignment, a non-inlined helper) either
 * reproduced this same r8 residual or collapsed to constant-folded
 * short-circuit code entirely unlike retail's shape.
 */
static int BitAnd(s32 a, int b) {
    return a & b;
}

void MaybeSetUnlockFlag(s32 a) {
    u8 *slot = (u8 *) g_currentSaveSlot;
    s32 byteIndex = a >> 3;
    s32 mask = 1 << (a & 7);

    if (a == 7) {
        s32 i;
        for (i = 0; i < 7; i++) {
            if (!(slot[(i >> 3) + 0xF1] & (1 << BitAnd(i, 7)))) {
                return;
            }
        }
    }

    if (!BitAnd(slot[byteIndex + 0xF1], mask)) {
        slot[byteIndex + 0xF1] |= mask;
        slot[0xF0] = 1;
    }
}
