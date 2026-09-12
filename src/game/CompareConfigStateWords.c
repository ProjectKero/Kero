#include <dolphin/types.h>

extern u8 lbl_80263D90[0x18]; /* real config-state blob - see game/GetConfigStateWord0x4.c/SetConfigStateWord.c */

/**
 * @note Address: 0x80066E64
 * @note Size: 0x34
 *
 * First-time decompile of a previously fully-unclaimed gap. Real 0-arg
 * signature (m2c/ground-truth disasm both confirm neither incoming
 * register is ever read) - disagrees with the existing
 * include/game/fn_80066E64.h's guessed `u8 fn_80066E64(s8 slotIdx)`,
 * which was never verified against this function's own real body; the
 * sole real caller (game/fn_8004ADBC.c) was passing a bogus argument
 * that this function never reads - a real dropped/extra-arg bug, fixed
 * at the call site too.
 *
 * If `lbl_80263D90`'s own offset-0 flag is clear, returns 0. Otherwise
 * returns `lbl_80263D90`'s own +4 s32 field >= its own +8 s32 field (a
 * plain signed comparison, real 0/1 boolean) - the same +4/+8 fields
 * game/fn_80066E18.c's own sibling function already establishes as real
 * s32 fields of this same config-state blob.
 *
 * TRUE 100%.
 */
s32 CompareConfigStateWords(void) {
    s32 a;
    s32 b;

    if (lbl_80263D90[0] == 0) {
        return 0;
    }
    a = *(s32 *) (lbl_80263D90 + 4);
    b = *(s32 *) (lbl_80263D90 + 8);
    return a >= b;
}
