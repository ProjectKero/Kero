#include <dolphin/types.h>

extern f32 lbl_8029E630;
extern f32 lbl_8029E634;
extern f32 lbl_8029E65C;

/**
 * @note Address: 0x80088B34
 * @note Size: 0x30
 *
 * Byte-identical duplicate of fn_800886B0 (game/fn_800886B0.c) - see
 * its own comment for the full field-shape writeup.
 *
 * TRUE 100% (was 7/14 raw diffs) - same reversed-declaration-order
 * fix as game/fn_80088680.c - see that file's own comment for the
 * full writeup.
 */
void fn_80088B34(void *a) {
    u8 *base = (u8 *) a;
    f32 t2, t1, t0;

    *(u16 *) (base + 0xa) = 0;
    t0 = lbl_8029E65C;
    *(u16 *) (base + 0xc) = 0xd;
    t1 = lbl_8029E630;
    *(s32 *) (base + 0x34) = 0;
    t2 = lbl_8029E634;
    *(f32 *) (base + 0x48) = t0;
    *(f32 *) (base + 0x3c) = t1;
    *(f32 *) (base + 0x40) = t2;
}
