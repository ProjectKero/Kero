#include <dolphin/types.h>

extern f32 lbl_8029E630;
extern f32 lbl_8029E634;
extern f32 lbl_8029E658;

/**
 * @note Address: 0x80088B04
 * @note Size: 0x30
 *
 * Byte-identical duplicate of fn_80088680 (game/fn_80088680.c) - see
 * its own comment for the full field-shape writeup.
 *
 * NonMatching, 7/14 raw diffs - same instruction-scheduling residual
 * as fn_80088680 - see that file's own comment.
 */
void fn_80088B04(void *a) {
    u8 *base = (u8 *) a;

    *(u16 *) (base + 0xa) = 0;
    *(u16 *) (base + 0xc) = 0x11;
    *(s32 *) (base + 0x34) = 0;
    *(f32 *) (base + 0x48) = lbl_8029E658;
    *(f32 *) (base + 0x3c) = lbl_8029E630;
    *(f32 *) (base + 0x40) = lbl_8029E634;
}
