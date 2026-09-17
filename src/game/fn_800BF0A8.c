#include <dolphin/types.h>
#include "m2c_macros.h"

/* Real signature confirmed by DrawScoreboardMessageText's own already-landed
 * definition (game/DrawScoreboardMessageText.c). fn_800BF94C is still unclaimed;
 * this call site's own register shape (arg0 left untouched in r3,
 * arg2 moved into r4) confirms the same 2-arg shape. */
extern s32 DrawScoreboardMessageText(void *arg0, s32 arg1);
extern s32 fn_800BF94C(void *arg0, s32 arg1);

/**
 * @note Address: 0x800BF0A8
 * @note Size: 0x54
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
