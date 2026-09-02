#include <dolphin/types.h>

extern s32 lbl_8026D270;

/**
 * @note Address: 0x800F469C
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Trivial getter for lbl_8026D270, the same .bss word set by
 * MaybeSetTrkDispatchWord (game/SetTrkDispatchWord.c), sitting
 * immediately after it in retail. No direct bl callers found, likely
 * function-pointer-table referenced.
 */
s32 MaybeGetTrkDispatchWord(void) {
    return lbl_8026D270;
}
