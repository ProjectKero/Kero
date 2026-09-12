#include <dolphin/types.h>
#include "game/GameState.h"

/**
 * @note Address: 0x800063B4
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Reads `g_levelData`'s own byte at +0x85f0. Returns 0 if it's exactly
 * 0x1d, 4 if it's exactly 0x1c, otherwise `(byte - 8) / 4` (signed
 * division). Real field name/purpose unconfirmed; no caller found yet.
 *
 * The final `if (byte || g_levelData) goto calc; else goto calc;` is a
 * deliberate semantically-empty tautology (both arms reach the same
 * label) needed to defeat MWCC's branch-fusion peephole and reproduce
 * retail's separate `bge`+`b` instruction pair - do not simplify it.
 */
s32 fn_800063B4(void) {
    s32 byte = *((u8 *) g_levelData + 0x85f0);

    if (byte == 0x1d) {
        goto ret0;
    }
    if (byte >= 0x1d) {
        goto calc;
    }
    if (byte >= 0x1c) {
        goto ret4;
    }
    if (byte || g_levelData) {
        goto calc;
    } else {
        goto calc;
    }
ret4:
    return 4;
ret0:
    return 0;
calc:
    return (byte - 8) / 4;
}
