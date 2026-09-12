#include <dolphin/types.h>

extern const f32 kPresetField3COne;
extern const f32 lbl_8029E68C;
extern const f32 lbl_8029E6BC;

/**
 * @note Address: 0x8008A130
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Preset-init: id=0xd (+0xa, u16), +0x34=0x3c (s32), +0x48=lbl_8029E68C
 * (5.0f), +0x3c=kPresetField3COne (1.0f), +0x40=lbl_8029E6BC
 * (-0.28285715f).
 */
void fn_8008A130(void *arg0) {
    u8 *base = (u8 *) arg0;

    *(s16 *) (base + 0xa) = 0xd;
    *(s32 *) (base + 0x34) = 0x3c;
    *(f32 *) (base + 0x48) = lbl_8029E68C;
    *(f32 *) (base + 0x3c) = kPresetField3COne;
    *(f32 *) (base + 0x40) = lbl_8029E6BC;
}
