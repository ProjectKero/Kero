#include <dolphin/types.h>
#include "game/SaveSlotState.h"
#include "game/MaybeSetUnlockFlag.h"

/**
 * @note Address: 0x800CECD4
 * @note Size: 0x120
 * @note Match: 100% (fuzzy)
 *
 * Sets bit `a & 7` of the active save slot's "achievement/unlock" flag
 * byte-array at `g_currentSaveSlot + 0xF0 + ((a >> 3) + 1)` (byte
 * `0xF1 + (a >> 3)`). If the bit is already set this is a no-op.
 * Otherwise it sets the bit and marks the slot dirty via a 1-byte
 * flag at +0xF0. Flag 7 is a "meta" flag gated on flags 0-6 all
 * already being set. The `BitAnd()` helper wrapping `a & b` is
 * required, not cosmetic - removing it in favor of a plain `&`
 * regresses a register-allocation boundary in the prerequisite-check
 * loop; do not inline it away.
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
