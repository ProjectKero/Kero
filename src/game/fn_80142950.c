#include <dolphin/types.h>
#include "game/fn_80142950.h"
#include "game/SharedConstants.h"

extern f32 lbl_8029C898; /* real .sbss global, always 0.0f at runtime -
                           * same "divide by zero" guard sentinel as
                           * game/ComputeNormalizedDelta.c's own use. */

/**
 * @note Address: 0x80142950
 * @note Size: 0x7C
 * @note Match: 96.29% (fuzzy)
 *
 * NonMatching: pure register-allocation tiebreak on the sum-of-squares
 * accumulation order (after 2 rounds of closing 31->12 mismatches by
 * matching retail's own literal statement/reload order) - 12/31-
 * instruction residual, accepted as an honest tiebreak.
 *
 * Given a 4-component vector `a` (e.g. a plane equation or quaternion),
 * computes the sum of squares of all 4 components (falling back to
 * `kFloatOne` if that sum is exactly `lbl_8029C898`/0, the same
 * divide-by-zero guard idiom as game/ComputeNormalizedDelta.c's own
 * family), then scales `a[0..2]` by `-kFloatOne / sumSquares` and
 * `a[3]` by the POSITIVE reciprocal (`+kFloatOne / sumSquares`) - a
 * real, deliberate sign asymmetry, not a typo (confirmed via disasm's
 * own extra `fneg` on the scale before the 4th store). No sqrt
 * involved - this normalizes by the squared magnitude, not the
 * magnitude itself. Was previously unclaimed; 2 real call sites
 * confirmed (0x80138c28 and a sibling), both themselves still fully
 * unclaimed.
 */
void fn_80142950(f32 *a) {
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
}
