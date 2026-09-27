#include <dolphin/types.h>
#include "game/PsVec.h"
#include "game/SharedConstants.h"

extern const f32 kDeltaVectorYZero; /* 0.0f: the direction's Y */

/**
 * @note Address: 0x80140CB4
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * Writes the horizontal (XZ-plane) direction from `from` to `to` into
 * `dir`, with Y zeroed, normalized unless shorter than kNormalizeEpsilon,
 * and returns its length.
 */
f32 ComputeNormalizedXZDelta(Vec *dir, Vec *from, Vec *to) {
    f32 mag;

    dir->x = to->x - from->x;
    dir->z = to->z - from->z;
    dir->y = kDeltaVectorYZero;
    mag = MagVec(dir);
    if (mag >= kNormalizeEpsilon) {
        ScaleVec(dir, dir, kFloatOne / mag);
    }
    return mag;
}
