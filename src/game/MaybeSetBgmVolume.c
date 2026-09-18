#include <dolphin/types.h>

extern s8 lbl_8029BDE8[8];
void fn_800CDDE4(s32 a, s32 b);

/**
 * @note Address: 0x800CC658
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Sibling of game/MaybeSetSeVolume.c: same shared indexed-byte source
 * (`lbl_8029BDE8`) and fixed 2nd argument (0x14 = 20, a fade-duration
 * constant), targeting the BGM-side setter (fn_800CDDE4). fn_800CDDE4's
 * real 1st-arg type is `s32`, but is declared `s8` in this file's own
 * local extern - an `s8` parameter needs no `extsb` promotion at this
 * call site, matching retail exactly.
 */
void MaybeSetBgmVolume(s32 arg0) {
    fn_800CDDE4(lbl_8029BDE8[arg0], 0x14);
}
