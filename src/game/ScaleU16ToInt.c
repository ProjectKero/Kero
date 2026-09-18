#include <dolphin/types.h>

extern f32 lbl_8029FBD8;

/**
 * @note Address: 0x801135E8
 * @note Size: 0x3C
 * @note Match: 93.33% (14/15 instructions)
 *
 * Scales a u16 by a real constant and truncates to s32. The only diff is
 * the u16->f32 conversion's MWCC-synthesized magic-constant pooling gap
 * (retail names it lbl_8029FBE0, this compile pools it anonymously as
 * @6) - not expressible as a source-level literal, same accepted class
 * as game/FloatSplitUtil.c.
 */
s32 ScaleU16ToInt(u16 value) {
    return (s32) (lbl_8029FBD8 * (f32) value);
}
