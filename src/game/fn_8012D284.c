#include <dolphin/types.h>

extern const f32 lbl_8029FD80;
extern const f32 lbl_8029FD90;

/**
 * @note Address: 0x8012D284
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Resets a 3x3 float block at +0xC..+0x2C to identity (1.0 on the
 * diagonal at +0xC/+0x1C/+0x2C, 0.0 elsewhere) - likely an orientation
 * or basis-matrix reset. lbl_8029FD80/lbl_8029FD90 are this file's own
 * separately-pooled 1.0f/0.0f constants (a different .sdata2 address
 * than game/fn_80088680.c's kPresetField3COne/kPresetField40Zero,
 * which hold the same values but were pooled by a different original
 * translation unit).
 *
 * TRUE 100% - found via m2c_sweep automated scan; the only fix needed
 * was referencing the real named float constants instead of m2c's bare
 * 1.0f/0.0f literals (which compile to anonymous, differently-pooled
 * constants and mismatch the relocation target).
 */
void fn_8012D284(void *arg0) {
    u8 *base = (u8 *) arg0;

    *(f32 *) (base + 0xc) = lbl_8029FD80;
    *(f32 *) (base + 0x10) = lbl_8029FD90;
    *(f32 *) (base + 0x14) = lbl_8029FD90;
    *(f32 *) (base + 0x18) = lbl_8029FD90;
    *(f32 *) (base + 0x1c) = lbl_8029FD80;
    *(f32 *) (base + 0x20) = lbl_8029FD90;
    *(f32 *) (base + 0x24) = lbl_8029FD90;
    *(f32 *) (base + 0x28) = lbl_8029FD90;
    *(f32 *) (base + 0x2c) = lbl_8029FD80;
}
