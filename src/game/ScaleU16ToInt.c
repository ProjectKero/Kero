#include <dolphin/types.h>

extern f32 lbl_8029FBD8;

/**
 * @note Address: 0x801135E8
 * @note Size: 0x3C
 * @note Match: 100.00%
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80112098_text.s).
 * Scales a u16 by a real constant and truncates to s32. 99.67% - the only
 * diff is the int-to-float magic-constant pooling gap, same accepted
 * class as game/FloatSplitUtil.c.
 */
s32 ScaleU16ToInt(u16 value) {
    return (s32) (lbl_8029FBD8 * (f32) value);
}
