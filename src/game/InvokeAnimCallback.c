#include <dolphin/types.h>

extern s32 (*lbl_8029C6B8)(s32, s32);

/**
 * @note Address: 0x80118078
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Forwards (arg1, ctx+0x18) to the global callback lbl_8029C6B8, or
 * returns 0 if that callback isn't set. 11 direct `bl` callers found,
 * none yet identified. Real struct/field names unconfirmed.
 */
s32 MaybeInvokeAnimCallback(void *ctx, s32 arg1) {
    if (lbl_8029C6B8 == NULL) {
        return 0;
    }
    return lbl_8029C6B8(arg1, *(s32 *) ((u8 *) ctx + 0x18));
}
