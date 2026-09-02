#include <dolphin/types.h>

extern u8 lbl_8026FA30;

/**
 * @note Address: 0x800F73DC
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Trivial getter for lbl_8026FA30, the same .bss byte set by
 * MaybeSetTrkTargetByte (game/SetTrkTargetByte.c), sitting immediately
 * before it in retail. No direct bl callers found, likely
 * function-pointer-table referenced.
 */
u8 MaybeGetTrkTargetByte(void) {
    return lbl_8026FA30;
}
