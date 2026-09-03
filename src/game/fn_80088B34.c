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
 * NonMatching, 7/14 raw diffs - same instruction-scheduling residual
 * as game/fn_80088680.c - see that file's own comment.
 */
void fn_80088B34(void *a) {
    u8 *base = (u8 *) a;

    *(u16 *) (base + 0xa) = 0;
    *(u16 *) (base + 0xc) = 0xd;
    *(s32 *) (base + 0x34) = 0;
    *(f32 *) (base + 0x48) = lbl_8029E65C;
    *(f32 *) (base + 0x3c) = lbl_8029E630;
    *(f32 *) (base + 0x40) = lbl_8029E634;
}
