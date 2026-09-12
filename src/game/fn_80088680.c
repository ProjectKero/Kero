#include <dolphin/types.h>

extern const f32 kPresetField3COne;
extern const f32 kPresetField40Zero;
extern const f32 kPresetField48Value32;
extern const f32 kPresetField48Value128;

/**
 * @note Address: 0x80088680
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Preset-init: sets +0xa=0, +0xc=0x11 (both u16), +0x34=0 (s32),
 * +0x3c/+0x40 to shared constants kPresetField3COne/kPresetField40Zero,
 * and +0x48 to kPresetField48Value32. Real struct/field names
 * unconfirmed; no caller found yet. The 3 float temps `t2, t1, t0`
 * must stay declared in that reverse order to reproduce retail's real
 * f2/f1/f0 register assignment - do not reorder them.
 */
void fn_80088680(void *a) {
    u8 *base = (u8 *) a;
    f32 t2, t1, t0;

    *(u16 *) (base + 0xa) = 0;
    t0 = kPresetField48Value32;
    *(u16 *) (base + 0xc) = 0x11;
    t1 = kPresetField3COne;
    *(s32 *) (base + 0x34) = 0;
    t2 = kPresetField40Zero;
    *(f32 *) (base + 0x48) = t0;
    *(f32 *) (base + 0x3c) = t1;
    *(f32 *) (base + 0x40) = t2;
}

/**
 * @note Address: 0x800886B0
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Preset-init, same shape as fn_80088680 above: id=0xd (+0xc),
 * +0x48=kPresetField48Value128.
 */
void fn_800886B0(void *a) {
    u8 *base = (u8 *) a;
    f32 t2, t1, t0;

    *(u16 *) (base + 0xa) = 0;
    t0 = kPresetField48Value128;
    *(u16 *) (base + 0xc) = 0xd;
    t1 = kPresetField3COne;
    *(s32 *) (base + 0x34) = 0;
    t2 = kPresetField40Zero;
    *(f32 *) (base + 0x48) = t0;
    *(f32 *) (base + 0x3c) = t1;
    *(f32 *) (base + 0x40) = t2;
}
