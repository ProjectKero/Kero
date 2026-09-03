#include <dolphin/types.h>

extern f32 lbl_8029E630;
extern f32 lbl_8029E634;
extern f32 lbl_8029E69C;

/**
 * @note Address: 0x80089CF4
 * @note Size: 0x30
 *
 * Byte-identical duplicate of fn_80089840 (game/fn_80089840.c) - see
 * its own comment for the full field-shape writeup.
 *
 * NonMatching, 7/14 raw diffs - same instruction-scheduling residual
 * as game/fn_80088680.c - see that file's own comment.
 */
void fn_80089CF4(void *a) {
    u8 *base = (u8 *) a;

    *(u16 *) (base + 0xa) = 0;
    *(u16 *) (base + 0xc) = 0xd;
    *(s32 *) (base + 0x34) = 0;
    *(f32 *) (base + 0x48) = lbl_8029E69C;
    *(f32 *) (base + 0x3c) = lbl_8029E630;
    *(f32 *) (base + 0x40) = lbl_8029E634;
}
