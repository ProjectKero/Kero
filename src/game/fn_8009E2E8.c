#include <dolphin/types.h>
#include "game/MaybeShowSaveScreenMessage.h"

s32 fn_80099F2C(s32 a, s32 b, s32 c);               /* extern */
s32 fn_8009D334(void *ctx, s32 code);               /* extern */
void fn_800AEF3C(s32 code);                         /* extern */
s32 fn_800BC10C(void *handle, s32 *outResult);      /* extern */
void fn_800BC618(void *handle);                     /* extern */
s32 MaybeGetConfigField0x30(void);                  /* extern */

/**
 * @note Address: 0x8009E2E8
 * @note Size: 0x184
 *
 * A 4-state (arg0+0x2 byte) start/poll/finish state machine, run once
 * per tick:
 *  - state 0: calls MaybeShowSaveScreenMessage(arg0, 2), opens/starts something via
 *    fn_80099F2C(0x1B3, 0x154, 1) caching its handle into arg0's own
 *    +0x14, advances to state 1.
 *  - state 1: polls fn_8009D334(arg0, 0) (same family as the already-
 *    landed game/fn_8009ED88.c/game/fn_8009E03C.c) - a result outside
 *    [0,2) requests an early return of 1. Also polls fn_800BC10C(handle,
 *    &result): a 0 result advances the state byte, a nonzero result sets
 *    the return value to 0 and clears arg0's own +0x71 byte. Once either
 *    poll signals done (return value no longer -1) or the state byte has
 *    already advanced past 1, sets bit 0x4 on arg0's own +0x10 pointer's
 *    +0x20 u16 field, closes the handle via fn_800BC618, and clears
 *    +0x14.
 *  - state 2: calls fn_800AEF3C(0), sets arg0's own +0x72 s16 field to
 *    8, advances the state byte.
 *  - state 3: reads MaybeGetConfigField0x30() and returns 1 (clearing
 *    +0x72) for a result of 0 or -3, 0xC (setting +0x72 to 0xE) for any
 *    other result, or nothing (falls through, returns -1) for -1.
 * Returns -1 unless a terminal condition above set a different value.
 * Real struct/field names and function name unconfirmed; no caller
 * found yet.
 *
 * TRUE 100% via raw_bytes_match - m2c's own first-cut had dropped a
 * leading `arg0` argument from both the MaybeShowSaveScreenMessage and fn_8009D334
 * calls (both real 2-arg calls, confirmed via disasm: r3 is never
 * re-set between function entry and either `bl`, so it's still live
 * from the caller) - fixed.
 */
s32 fn_8009E2E8(void *arg0) {
    s32 result;
    s32 configResult;

    result = -1;
    switch (*(u8 *) ((u8 *) arg0 + 2)) {
    case 0:
        MaybeShowSaveScreenMessage(arg0, 2);
        *(s32 *) ((u8 *) arg0 + 0x14) = fn_80099F2C(0x1B3, 0x154, 1);
        *(u8 *) ((u8 *) arg0 + 2) = 1;
        break;
    case 1: {
        s32 outResult;
        s32 state = fn_8009D334(arg0, 0);

        if (state >= 2 || state < 0) {
            result = 1;
        }
        if (result == -1 && fn_800BC10C(*(void **) ((u8 *) arg0 + 0x14), &outResult) != 0) {
            if (outResult == 0) {
                *(u8 *) ((u8 *) arg0 + 2) += 1;
            } else {
                result = 0;
                *(s8 *) ((u8 *) arg0 + 0x71) = 0;
            }
        }
        if (result != -1 || *(u8 *) ((u8 *) arg0 + 2) != 1) {
            void *target = *(void **) ((u8 *) arg0 + 0x10);

            *(u16 *) ((u8 *) target + 0x20) |= 4;
            fn_800BC618(*(void **) ((u8 *) arg0 + 0x14));
            *(s32 *) ((u8 *) arg0 + 0x14) = 0;
        }
        break;
    }
    case 2:
        fn_800AEF3C(0);
        *(s16 *) ((u8 *) arg0 + 0x72) = 8;
        *(u8 *) ((u8 *) arg0 + 2) += 1;
        break;
    case 3:
        configResult = MaybeGetConfigField0x30();
        switch (configResult) {
        case -1:
            break;
        case 0:
        case -3:
            result = 1;
            *(s16 *) ((u8 *) arg0 + 0x72) = 0;
            break;
        default:
            result = 0xC;
            *(s16 *) ((u8 *) arg0 + 0x72) = 0xE;
            break;
        }
        break;
    }
    return result;
}
