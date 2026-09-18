#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/DrawScoreboardMessageText.h"

extern s32 fn_800BF94C(void *arg0, s32 arg1);

/**
 * @note Address: 0x800BF0A8
 * @note Size: 0x54
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. A small
 * message-kind dispatcher: kind 3 always forwards to DrawScoreboardMessageText, kind
 * 2 forwards to fn_800BF94C only if `arg0`'s own +0x28 u16 field has
 * both of bits 0x1800 clear, and every other kind (or a failed bit
 * check) returns 0. Real struct/field names and function names
 * unconfirmed.
 */
s32 fn_800BF0A8(void *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 3) {
        return DrawScoreboardMessageText(arg0, arg2);
    }
    if (arg1 == 2 && (M2C_FIELD(arg0, u16 *, 0x28) & 0x1800) == 0) {
        return fn_800BF94C(arg0, arg2);
    }
    return 0;
}
