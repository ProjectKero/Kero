#include <dolphin/types.h>

extern const f32 lbl_8029E68C;
extern const f32 lbl_8029E690;
extern const f32 lbl_8029E6D4;

/**
 * @note Address: 0x8008A4CC
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Preset-init: id=0xd (+0xa, u16), +0x34=0x1e (s32), +0x48=lbl_8029E68C
 * (5.0f), +0x3c=lbl_8029E690 (2.0f), +0x40=lbl_8029E6D4 (-0.5571429f).
 */
void fn_8008A4CC(void *arg0) {
    u8 *base = (u8 *) arg0;

    *(s16 *) (base + 0xa) = 0xd;
    *(s32 *) (base + 0x34) = 0x1e;
    *(f32 *) (base + 0x48) = lbl_8029E68C;
    *(f32 *) (base + 0x3c) = lbl_8029E690;
    *(f32 *) (base + 0x40) = lbl_8029E6D4;
}
