#include <dolphin/types.h>
#include "game/QuatInvert.h"
#include "game/SharedConstants.h"
#include "game/Mtx44Identity.h"
#include "game/BlizzardMonster.h"

/**
 * @note Address: 0x80142950
 * @note Size: 0x7C
 * @note Match: 100.00% (fuzzy)
 *
 * Inverts the quaternion `q` in place and returns it: the sum of squares of
 * its 4 components (1 if that is exactly 0, the same divide-by-zero guard as
 * game/ComputeNormalizedDelta.c) divides the conjugate: x, y and z are scaled
 * by `-1 / norm` and w by `1 / norm`. No
 * sqrt, so it inverts a quaternion of any length, not just a unit one.
 * ComputeQuatSplineTangents calls it.
 */
Quaternion *QuatInvert(Quaternion *q) {
    f32 norm = q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w;
    f32 scale;

    if (norm == g_zeroFloat) {
        norm = kFloatOne;
    }
    scale = -kFloatOne / norm;
    q->x = q->x * scale;
    q->y = q->y * scale;
    q->z = q->z * scale;
    q->w = q->w * -scale;
    return q;
}
