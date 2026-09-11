#include <dolphin/types.h>

extern s8 lbl_8029BDE8[8];
void fn_800CDDE4(s32 a, s32 b);

/**
 * @note Address: 0x800CC658
 * @note Size: 0x30
 *
 * Sibling of game/MaybeSetSeVolume.c - same shared indexed-byte source
 * (`lbl_8029BDE8`, presumably a per-channel/per-context volume table)
 * and fixed 2nd argument (0x14 = 20, likely a fade-duration constant),
 * targeting the BGM-side setter (fn_800CDDE4) instead of the SE-side
 * one (fn_800CDDA4). `fn_800CDDE4`'s real 1st-arg type is `s32`, not
 * `s8` - declaring it `s8` (matching the source array's own element
 * type) let MWCC skip the `extsb` retail's real disasm always shows
 * before the call, since a full prototype's `s8` parameter needs no
 * further promotion at the call site.
 *
 * TRUE 100% - rawdiff IDENTICAL.
 */
void MaybeSetBgmVolume(s32 arg0) {
    fn_800CDDE4(lbl_8029BDE8[arg0], 0x14);
}
