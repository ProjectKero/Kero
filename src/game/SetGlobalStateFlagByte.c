#include <dolphin/types.h>

extern void *lbl_8029C0D8;

/**
 * @note Address: 0x80026ECC
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Real first arg (r3) is dead - truncates the s32 at `end`-4 (a
 * stack-relative request block field) into lbl_8029C0D8's own +2 byte
 * field. No direct bl callers found - likely function-pointer-table
 * referenced. Real struct/field names unconfirmed.
 */
void MaybeSetGlobalStateFlagByte(s32 unused, u8 *end) {
    *(s8 *) ((u8 *) lbl_8029C0D8 + 2) = (s8) *(s32 *) (end - 4);
}
