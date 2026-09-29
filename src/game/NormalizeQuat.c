#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/FastSqrt.h"
#include "game/QuatMath.h"
#include "game/SharedConstants.h"

/**
 * @note Address: 0x801429CC
 * @note Size: 0xC8
 * @note Match: 100% (fuzzy)
 *
 * Writes `src` scaled to unit length to `dst`: the length is the fast
 * square root of the sum of the four squares, and a quaternion of length
 * exactly zero becomes the identity (0, 0, 0, 1) instead of dividing.
 */
void NormalizeQuat(Quaternion *dst, Quaternion *src) {
    f32 length = FastSqrt(src->x * src->x + src->y * src->y + src->z * src->z + src->w * src->w);

    if (length == lbl_8029C898) {
        dst->w = kFloatOne;
        dst->x = lbl_8029C898;
        dst->z = lbl_8029C898;
        dst->y = lbl_8029C898;
    } else {
        f32 inverse = kFloatOne / length;

        dst->x = src->x * inverse;
        dst->y = src->y * inverse;
        dst->z = src->z * inverse;
        dst->w = src->w * inverse;
    }
}
