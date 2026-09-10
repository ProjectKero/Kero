#include <dolphin/types.h>


extern u8 lbl_802689C0[0x68];

/**
 * @note Address: 0x800AFC08
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches this translation exactly).
 * Trivial getter for lbl_802689C0's own +0x38 s32 field - one of a
 * small cluster of pure getters (no argument used) into this same
 * 0x68-byte struct (see this file's siblings GetConfigField0x30.c/
 * 0x38.c/0x44.c/0x64.c). No direct bl callers found - likely
 * function-pointer-table referenced. Real struct/field names
 * unconfirmed.
 */
s32 MaybeGetConfigField0x38(void) {
    return *(s32 *) (lbl_802689C0 + 0x38);
}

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

/**
 * @note Address: 0x800AFC40
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches this translation exactly).
 * Trivial getter for lbl_802689C0's own +0x64 s32 field - one of a
 * small cluster of pure getters (no argument used) into this same
 * 0x68-byte struct (see this file's siblings GetConfigField0x30.c/
 * 0x38.c/0x44.c/0x64.c). No direct bl callers found - likely
 * function-pointer-table referenced. Real struct/field names
 * unconfirmed.
 */
s32 MaybeGetConfigField0x64(void) {
    return *(s32 *) (lbl_802689C0 + 0x64);
}
