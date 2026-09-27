#include <dolphin/types.h>
#include "game/PsVec.h"
#include "game/SharedConstants.h"


/**
 * @note Address: 0x80140D50
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * Writes the direction from `a` to `b` into `dir` and returns the
 * distance; `dir` is normalized unless the distance is below
 * kNormalizeEpsilon.
 */
f32 ComputeNormalizedDelta(Vec *dir, Vec *a, Vec *b) {
    f32 mag;

    SubVec(dir, b, a);
    mag = MagVec(dir);
    if (mag >= kNormalizeEpsilon) {
        ScaleVec(dir, dir, kFloatOne / mag);
    }
    return mag;
}
