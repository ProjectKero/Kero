#include <dolphin/types.h>
#include "game/PsVec.h"
#include "game/SharedConstants.h"


/**
 * @note Address: 0x80140D50
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * Writes the direction from `a` to `b` into `out` and returns the
 * distance; `out` is normalized unless the distance is below
 * kNormalizeEpsilon.
 */
f32 ComputeNormalizedDelta(f32 *out, f32 *a, f32 *b) {
    Vec *dir = (Vec *) out;
    f32 mag;

    SubVec(dir, (Vec *) b, (Vec *) a);
    mag = MagVec(dir);
    if (mag >= kNormalizeEpsilon) {
        ScaleVec(dir, dir, kFloatOne / mag);
    }
    return mag;
}
