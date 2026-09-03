#include <dolphin/types.h>

extern f32 lbl_8029E630;
extern f32 lbl_8029E634;
extern f32 lbl_8029E65C;

/**
 * @note Address: 0x800886B0
 * @note Size: 0x30
 *
 * Preset-init, same shape as game/fn_80088680.c's own comment
 * describes: id=0xd (+0xc), +0x48=lbl_8029E65C. Byte-identical
 * duplicate of fn_80088B34 (game/fn_80088B34.c).
 *
 * NonMatching, 7/14 raw diffs - same instruction-scheduling residual
 * as fn_80088680 (game/fn_80088680.c) - see that file's own comment.
 */
void fn_800886B0(void *a) {
    u8 *base = (u8 *) a;

    *(u16 *) (base + 0xa) = 0;
    *(u16 *) (base + 0xc) = 0xd;
    *(s32 *) (base + 0x34) = 0;
    *(f32 *) (base + 0x48) = lbl_8029E65C;
    *(f32 *) (base + 0x3c) = lbl_8029E630;
    *(f32 *) (base + 0x40) = lbl_8029E634;
}
