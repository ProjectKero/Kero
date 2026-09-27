#include <dolphin/types.h>
#include "game/PsVec.h"
#include "game/SharedConstants.h"

extern const f32 kDeltaVectorYZero; /* 0.0f: the direction's Y */

/**
 * @note Address: 0x80140CB4
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * Writes the horizontal (XZ-plane) direction from `a` to `b` into `dst`,
 * with Y zeroed, normalized unless shorter than kNormalizeEpsilon.
 */
void ComputeNormalizedXZDelta(f32 *dst, void *a, void *b) {
    Vec *dir = (Vec *) dst;
    Vec *from = a;
    Vec *to = b;
    f32 mag;

    dir->x = to->x - from->x;
    dir->z = to->z - from->z;
    dir->y = kDeltaVectorYZero;
    mag = MagVec(dir);
    if (mag >= kNormalizeEpsilon) {
        ScaleVec(dir, dir, kFloatOne / mag);
    }
}
