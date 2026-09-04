#include <dolphin/types.h>

extern f32 lbl_8029E630;
extern f32 lbl_8029E634;
extern f32 lbl_8029E69C;

/**
 * @note Address: 0x80089840
 * @note Size: 0x30
 *
 * Preset-init, same shape as game/fn_80088680.c's own comment
 * describes: id=0xd (+0xc), +0x48=lbl_8029E69C (a different constant
 * from fn_800886B0/fn_80088B34's lbl_8029E65C, same id value). Byte-
 * identical duplicate of fn_80089CF4 (game/fn_80089CF4.c).
 *
 * TRUE 100% (was 7/14 raw diffs) - same reversed-declaration-order
 * fix as game/fn_80088680.c - see that file's own comment for the
 * full writeup.
 */
void fn_80089840(void *a) {
    u8 *base = (u8 *) a;
    f32 t2, t1, t0;

    *(u16 *) (base + 0xa) = 0;
    t0 = lbl_8029E69C;
    *(u16 *) (base + 0xc) = 0xd;
    t1 = lbl_8029E630;
    *(s32 *) (base + 0x34) = 0;
    t2 = lbl_8029E634;
    *(f32 *) (base + 0x48) = t0;
    *(f32 *) (base + 0x3c) = t1;
    *(f32 *) (base + 0x40) = t2;
}
