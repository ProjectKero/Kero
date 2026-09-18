#include <dolphin/types.h>

extern const f32 kFive;
extern const f32 kPresetInitTwo;
extern const f32 kPresetInitScale;

/**
 * @note Address: 0x8008A4CC
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Preset-init: id=0xd (+0xa, u16), +0x34=0x1e (s32), +0x48=kFive,
 * +0x3c=kPresetInitTwo, +0x40=kPresetInitScale.
 */
void fn_8008A4CC(void *arg0) {
    u8 *base = (u8 *) arg0;

    *(s16 *) (base + 0xa) = 0xd;
    *(s32 *) (base + 0x34) = 0x1e;
    *(f32 *) (base + 0x48) = kFive;
    *(f32 *) (base + 0x3c) = kPresetInitTwo;
    *(f32 *) (base + 0x40) = kPresetInitScale;
}
