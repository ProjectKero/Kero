#include <dolphin/types.h>

extern const f32 lbl_8029EE00;
extern const f32 lbl_8029EE04;
extern const f32 lbl_8029EE08;
extern const f32 lbl_8029EE0C;
extern const f32 lbl_8029EE10;

/**
 * @note Address: 0x800BCBF8
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Init-style setter: +0x33c=lbl_8029EE04 (1.5f), +0x334=lbl_8029EE08
 * (-0.5235988f), +0x348=lbl_8029EE0C (2.5f), +0x34c=lbl_8029EE10
 * (0.5f), +0x300=arg1 (s32), +0x2f4/+0x2fc=lbl_8029EE00 (0.0f),
 * +0x2f8=lbl_8029EE10 (0.5f), +0x2f0=0x11 (u8/s8). Real struct/field
 * names unconfirmed; no caller found yet.
 */
void fn_800BCBF8(void *arg0, s32 arg1) {
    u8 *base = (u8 *) arg0;

    *(f32 *) (base + 0x33c) = lbl_8029EE04;
    *(f32 *) (base + 0x334) = lbl_8029EE08;
    *(f32 *) (base + 0x348) = lbl_8029EE0C;
    *(f32 *) (base + 0x34c) = lbl_8029EE10;
    *(s32 *) (base + 0x300) = arg1;
    *(f32 *) (base + 0x2f4) = lbl_8029EE00;
    *(f32 *) (base + 0x2f8) = lbl_8029EE10;
    *(f32 *) (base + 0x2fc) = lbl_8029EE00;
    *(s8 *) (base + 0x2f0) = 0x11;
}
