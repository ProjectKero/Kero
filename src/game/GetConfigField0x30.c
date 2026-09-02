#include <dolphin/types.h>

extern u8 lbl_802689C0[0x68];

/**
 * @note Address: 0x800AF1C4
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches this translation exactly).
 * Trivial getter for lbl_802689C0's own +0x30 s32 field - one of a
 * small cluster of pure getters (no argument used) into this same
 * 0x68-byte struct (see this file's siblings GetConfigField0x30.c/
 * 0x38.c/0x44.c/0x64.c). No direct bl callers found - likely
 * function-pointer-table referenced. Real struct/field names
 * unconfirmed.
 */
s32 MaybeGetConfigField0x30(void) {
    return *(s32 *) (lbl_802689C0 + 0x30);
}
