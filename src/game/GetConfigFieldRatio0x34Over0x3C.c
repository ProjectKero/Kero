#include <dolphin/types.h>

extern u8 lbl_802689C0[0x68];

/**
 * @note Address: 0x800AFC18
 * @note Size: 0x28
 *
 * Retail-contiguous with game/GetConfigField0x38.c above and
 * game/GetConfigField0x64.c below - same 0x68-byte config struct, same
 * "no argument used" pure-getter shape. Divides the +0x34 s32 field by
 * the +0x3C s32 field (unsigned division), returning 0 instead of
 * dividing by zero. Real struct/field names unconfirmed. No direct bl
 * callers found - likely function-pointer-table referenced, same as its
 * siblings.
 */
u32 MaybeGetConfigFieldRatio0x34Over0x3C(void) {
    u32 divisor = *(u32 *) (lbl_802689C0 + 0x3C);
    if (divisor != 0) {
        return *(u32 *) (lbl_802689C0 + 0x34) / divisor;
    }
    return 0;
}
