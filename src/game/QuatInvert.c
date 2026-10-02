#include <dolphin/types.h>
#include "game/QuatInvert.h"
#include "game/SharedConstants.h"

/**
 * @note Address: 0x80142950
 * @note Size: 0x7C
 * @note Match: 97.10% (fuzzy)
 *
 * NonMatching: pure register-allocation tiebreak on the sum-of-squares
 * accumulation order (after 2 rounds of closing 31->12 mismatches by
 * matching retail's own literal statement/reload order) - 12/31-
 * instruction residual, accepted as an honest tiebreak.
 *
 * Inverts the quaternion `q` in place and returns it: the sum of squares of
 * its 4 components (1 if that is exactly 0, the same divide-by-zero guard as
 * game/ComputeNormalizedDelta.c) divides the conjugate: `a[0..2]` are scaled
 * by `-kFloatOne / sumSquares` and `a[3]` by the positive reciprocal. No
 * sqrt, so it inverts a quaternion of any length, not just a unit one.
 * ComputeQuatSplineTangents calls it.
 */
Quaternion *QuatInvert(Quaternion *q) {
    f32 *a = &q->x;
    f32 v0 = a[0];
    f32 v1 = a[1];
    f32 sq0 = v0 * v0;
    f32 v2 = a[2];
    f32 sq1 = v1 * v1;
    f32 v3 = a[3];
    f32 sq2 = v2 * v2;
    f32 sum;
    f32 sq3;
    f32 negScale, posScale, result;

    sum = sq0 + sq1;
    sq3 = v3 * v3;
    sum = sq2 + sum;
    sum = sq3 + sum;

    if (sum == lbl_8029C898) {
        sum = kFloatOne;
    }

    negScale = -kFloatOne / sum;
    result = v0 * negScale;
    posScale = -negScale;
    a[0] = result;

    result = a[1] * negScale;
    a[1] = result;

    result = a[2] * negScale;
    a[2] = result;

    result = a[3] * posScale;
    a[3] = result;
    return q;
}
