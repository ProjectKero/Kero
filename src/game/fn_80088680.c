#include <dolphin/types.h>

extern f32 lbl_8029E630;
extern f32 lbl_8029E634;
extern f32 lbl_8029E658;

/**
 * @note Address: 0x80088680
 * @note Size: 0x30
 *
 * Preset-init: sets +0xa=0, +0xc=0x11 (both u16), +0x34=0 (s32),
 * +0x3c/+0x40 to shared constants lbl_8029E630/lbl_8029E634, and
 * +0x48 to lbl_8029E658. Byte-identical duplicate of fn_80088B04
 * (game/fn_80088B04.c) - part of a small family of preset-init
 * functions sharing this same shape (see also game/fn_800886B0.c,
 * game/fn_80089840.c). Real struct/field names unconfirmed; no caller
 * found yet.
 *
 * NonMatching, 7/14 raw diffs (same residual on all 6 functions in
 * this family): logic/values are fully correct - retail hoists all 3
 * float loads to registers f2/f1/f0 (in that order) interleaved with
 * the integer stores, then does all 3 float stores together at the
 * end; every source ordering tried here (declaration order, reverse
 * order, a helper-function boundary) instead loads+stores each float
 * one at a time - an instruction-scheduling difference, not a logic
 * gap.
 */
void fn_80088680(void *a) {
    u8 *base = (u8 *) a;

    *(u16 *) (base + 0xa) = 0;
    *(u16 *) (base + 0xc) = 0x11;
    *(s32 *) (base + 0x34) = 0;
    *(f32 *) (base + 0x48) = lbl_8029E658;
    *(f32 *) (base + 0x3c) = lbl_8029E630;
    *(f32 *) (base + 0x40) = lbl_8029E634;
}
