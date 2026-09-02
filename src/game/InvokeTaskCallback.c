#include <dolphin/types.h>

/**
 * @note Address: 0x8013D198
 * @note Size: 0x34
 *
 * Confirmed via ground-truth disasm. Invokes the function pointer at
 * ctx1+0x24 with (ctx1+0x28, a, ctx1) - the same callback field
 * MaybeCancelAndResetTask (game/CancelAndResetTask.c) calls directly
 * (not through this function) with only the first 2 of these 3
 * arguments in its phase 4/5 branch, leaving the 3rd register as
 * whatever it already held - confirming the real callback signature is
 * 3 args wide. 4 direct `bl` callers found (0x8013DBDC, 0x8013E8A4,
 * 0x8013EB64, and MaybeCancelAndResetTask's own phase-6 branch at
 * 0x8013EC38), none of the other 3 yet identified. Real struct/field
 * names unconfirmed.
 */
void MaybeInvokeTaskCallback(s32 a, void *ctx1) {
    s32 (*callback)(s32, s32, void *) = *(s32 (**)(s32, s32, void *)) ((u8 *) ctx1 + 0x24);

    callback(*(s32 *) ((u8 *) ctx1 + 0x28), a, ctx1);
}
