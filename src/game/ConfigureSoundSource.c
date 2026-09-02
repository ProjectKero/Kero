#include <dolphin/types.h>

extern void fn_8008AE08(s32 a, f32 b);
extern void fn_8008AE10(s32 a, f32 b);
extern void fn_8008AE18(s32 a, s32 b);
extern void fn_8008AE20(s32 a, s32 b);
extern void fn_8008AE28(s32 a, s32 b);
extern void MaybeSetSoundSourceParams(s32 a, f32 b, f32 c);
extern void fn_8008AE90(s32 a, u32 b);

extern void *lbl_8029C0D8;
extern f32 lbl_8029DFD8;
extern f32 lbl_8029DFDC;
extern f32 lbl_8029DFE0;
extern f32 lbl_8029DFE4;

/**
 * @note Address: 0x8006FEE4
 * @note Size: 0xB4
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8006F794_text.s).
 * Configures a sound source handle (lbl_8029C0D8+0x13CC) with a cluster of
 * still-unported setters (loop mode? pan/volume/pitch defaults from
 * lbl_8029DFD8..lbl_8029DFE4), then sets or clears flag bit 4 on
 * lbl_8029C0D8+4 depending on whether `enable` is nonzero. True 100% -
 * the +0x13CC handle field must be re-read fresh before each of the 7
 * calls (retail does), not cached in a local (same "always re-fetch" tell
 * as game/RenderSlotLink.c, this time on a plain integer field).
 */
void MaybeConfigureSoundSource(u32 enable) {
    u8 *state = lbl_8029C0D8;

    fn_8008AE90(*(s32 *) (state + 0x13CC), enable);
    MaybeSetSoundSourceParams(*(s32 *) (state + 0x13CC), lbl_8029DFD8, lbl_8029DFDC);
    fn_8008AE28(*(s32 *) (state + 0x13CC), 0);
    fn_8008AE20(*(s32 *) (state + 0x13CC), 0x12);
    fn_8008AE18(*(s32 *) (state + 0x13CC), 0xC800);
    fn_8008AE10(*(s32 *) (state + 0x13CC), lbl_8029DFE0);
    fn_8008AE08(*(s32 *) (state + 0x13CC), lbl_8029DFE4);

    if (enable != 0) {
        *(s32 *) (state + 4) |= 4;
    } else {
        *(s32 *) (state + 4) &= ~4;
    }
}
