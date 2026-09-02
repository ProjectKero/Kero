#include <dolphin/types.h>

extern s32 lbl_8026D270;

/**
 * @note Address: 0x800F4690
 * @note Size: 0xC
 *
 * Confirmed via ground-truth disasm (matches this translation exactly).
 * Trivial setter storing `value` into lbl_8026D270, a .bss word right
 * after TRK_MINNOW_DOLPHIN/Portable/dispatch.c's own claimed .bss
 * range (0x8026D268-0x8026D270) - likely a static belonging to that
 * file or a sibling TRK source, not otherwise identified. 2 direct bl
 * callers found, neither yet identified.
 */
void MaybeSetTrkDispatchWord(s32 value) {
    lbl_8026D270 = value;
}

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
