#include <dolphin/types.h>

extern const f32 kPresetField3COne;
extern const f32 kPresetField40Zero;
extern const f32 kPresetField48Value32;
extern const f32 kPresetField48Value128;

/**
 * @note Address: 0x80088B04
 * @note Size: 0x30
 *
 * Byte-identical duplicate of fn_80088680 (game/fn_80088680.c) - see
 * its own comment for the full field-shape writeup.
 *
 * TRUE 100% (was 7/14 raw diffs) - same reversed-declaration-order
 * fix as fn_80088680 - see that file's own comment for the full
 * writeup.
 */
void fn_80088B04(void *a) {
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
 * @note Address: 0x80088B34
 * @note Size: 0x30
 *
 * Byte-identical duplicate of fn_800886B0 (game/fn_80088680.c) - see
 * its own comment for the full field-shape writeup.
 *
 * TRUE 100% (was 7/14 raw diffs) - same reversed-declaration-order
 * fix as fn_80088B04 above - see that function's own comment for the
 * full writeup.
 */
void fn_80088B34(void *a) {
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
