#include <dolphin/types.h>
#include "game/SinPoly.h"
extern const f32 lbl_8029E6D8;

/**
 * @note Address: 0x8008A840
 * @note Size: 0x74
 * @note Match: 100.00% (fuzzy)
 *
 * Eased interpolation: t = SinPoly(lbl_8029E6D8 * out[1] / out[0]),
 * then writes ctx+0x68 + (ctx+0x70 - ctx+0x68) * t into out[2]. Always
 * returns 1. Reached only through a function-pointer table.
 */
s32 MaybeInterpolateEasedValue(void *ctx, f32 *out) {
    f32 start = *(f32 *) ((u8 *) ctx + 0x68);
    f32 eased = SinPoly(lbl_8029E6D8 * (out[1] / out[0]));
    f32 end = *(f32 *) ((u8 *) ctx + 0x70);

    f32 delta = end - start;
    out[2] = delta * eased + start;
    return 1;
}
