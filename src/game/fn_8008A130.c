#include <dolphin/types.h>

extern const f32 kPresetField3COne;
extern const f32 kFive;
extern const f32 kPresetInitAltScale;

/**
 * @note Address: 0x8008A130
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Preset-init: id=0xd (+0xa, u16), +0x34=0x3c (s32), +0x48=kFive,
 * +0x3c=kPresetField3COne, +0x40=kPresetInitAltScale.
 */
void fn_8008A130(void *arg0) {
    u8 *base = (u8 *) arg0;

    *(s16 *) (base + 0xa) = 0xd;
    *(s32 *) (base + 0x34) = 0x3c;
    *(f32 *) (base + 0x48) = kFive;
    *(f32 *) (base + 0x3c) = kPresetField3COne;
    *(f32 *) (base + 0x40) = kPresetInitAltScale;
}
