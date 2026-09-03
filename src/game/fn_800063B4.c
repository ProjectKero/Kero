#include <dolphin/types.h>
#include "game/GameState.h"

/**
 * @note Address: 0x800063B4
 * @note Size: 0x44
 *
 * Reads `g_levelData`'s own byte at +0x85f0. Returns 0 if it's exactly
 * 0x1d, 4 if it's exactly 0x1c, otherwise `(byte - 8) / 4` (signed
 * division). Real field name/purpose unconfirmed; no caller found
 * yet.
 *
 * NonMatching, 4/17 instructions differ (12/68 raw bytes): logic/values fully confirmed correct
 * (same branch targets, same divide sequence). Retail keeps a
 * redundant `bge ret4; b calc` pair where the same control-flow graph
 * written here (as `if (byte>=0x1c) goto ret4; goto calc;`) always
 * optimizes to a single inverted `blt calc` - MWCC being more
 * aggressive here than retail's own build was, not a logic gap.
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
    goto calc;
ret4:
    return 4;
ret0:
    return 0;
calc:
    return (byte - 8) / 4;
}
