#include <dolphin/types.h>

extern s8 lbl_8029BDE8[8];
void fn_800CDDA4(s32 a, s32 b);

/**
 * @note Address: 0x800CC628
 * @note Size: 0x30
 *
 * See game/MaybeSetBgmVolume.c's own doc comment - same shared
 * indexed-byte source and fixed 2nd argument, targeting the SE-side
 * setter (fn_800CDDA4) instead of the BGM-side one (fn_800CDDE4), and
 * the same `s32`-not-`s8` 1st-arg-type finding.
 *
 * TRUE 100% - rawdiff IDENTICAL.
 */
void MaybeSetSeVolume(s32 arg0) {
    fn_800CDDA4(lbl_8029BDE8[arg0], 0x14);
}
