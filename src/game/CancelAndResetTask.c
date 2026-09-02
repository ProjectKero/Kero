#include <dolphin/types.h>
#include "game/InvokeTaskCallback.h"

/**
 * @note Address: 0x8013EBD0
 * @note Size: 0xC8
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Cancels ctx0's current state and resets it: if `outPrevResult` is
 * non-NULL, writes ctx0's own +0x3C into it first. If ctx0's phase
 * (+0) is 4 or 5, calls the function pointer at ctx1+0x24 with
 * (ctx1+0x28, ctx0+0xC); if phase is 6, calls MaybeInvokeTaskCallback(ctx0+4,
 * ctx1) instead. Either way, zeroes ctx0's phase/+0x1C/+0x20, copies
 * ctx0's own +0x28 into both +0x34 and +0x30, and if ctx0+0x38 (another
 * function pointer) is set, calls it with (0, 0, 0) and stores the
 * result into both ctx0+0x3C and ctx1+0x30. Only 2 direct `bl` callers
 * found (0x8013C7C8, 0x8013CB68), neither yet identified. Real struct/
 * field names unconfirmed.
 */
void MaybeCancelAndResetTask(void *ctx0, void *ctx1, s32 *outPrevResult) {
    s32 (*callback1)(s32, s32);
    s32 (*callback2)(s32, s32, s32);
    s32 phase;
    s32 shared;
    s32 result;

    if (outPrevResult != NULL) {
        *outPrevResult = *(s32 *) ((u8 *) ctx0 + 0x3C);
    }

    phase = *(s32 *) ctx0;
    if (phase == 4 || phase == 5) {
        callback1 = *(s32 (**)(s32, s32)) ((u8 *) ctx1 + 0x24);
        callback1(*(s32 *) ((u8 *) ctx1 + 0x28), *(s32 *) ((u8 *) ctx0 + 0xC));
    }
    if (*(s32 *) ctx0 == 6) {
        MaybeInvokeTaskCallback(*(s32 *) ((u8 *) ctx0 + 4), ctx1);
    }

    *(s32 *) ctx0 = 0;
    *(s32 *) ((u8 *) ctx0 + 0x1C) = 0;
    *(s32 *) ((u8 *) ctx0 + 0x20) = 0;

    shared = *(s32 *) ((u8 *) ctx0 + 0x28);
    *(s32 *) ((u8 *) ctx0 + 0x34) = shared;
    *(s32 *) ((u8 *) ctx0 + 0x30) = shared;

    callback2 = *(s32 (**)(s32, s32, s32)) ((u8 *) ctx0 + 0x38);
    if (callback2 != NULL) {
        result = callback2(0, 0, 0);
        *(s32 *) ((u8 *) ctx0 + 0x3C) = result;
        *(s32 *) ((u8 *) ctx1 + 0x30) = result;
    }
}
