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
 * Was NonMatching, 4/17 instructions differ (12/68 raw bytes): logic/values
 * fully confirmed correct (same branch targets, same divide sequence).
 * Retail keeps a redundant `bge ret4; b calc` pair where the same
 * control-flow graph written the obvious way (as `if (byte>=0x1c) goto
 * ret4; goto calc;`) always optimizes to a single inverted `blt calc` -
 * MWCC being more aggressive here than retail's own build was, not a
 * logic gap. Closed via decomp-permuter (tools/permuter_work/fn_800063B4,
 * ~365 iterations): replacing the final `goto calc;` with an
 * `if (byte || g_levelData) goto calc; else goto calc;` (both arms reach
 * the same label) defeats MWCC's branch-fusion peephole, reproducing
 * retail's separate `bge`+`b` pair exactly. This is a genuinely
 * artificial, semantically-empty perturbation - the condition is a
 * tautology-shaped no-op with no claim about retail's real source shape;
 * `byte` alone or `g_levelData` alone were independently confirmed NOT
 * sufficient (regressed to the same 12-byte gap), only the OR of both.
 * Verified byte-identical via raw_bytes_match.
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
