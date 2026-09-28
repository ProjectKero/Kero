#include <dolphin/types.h>
#include "game/SinPoly.h"
#include "game/QuatSlerp.h"
#include "game/SharedConstants.h"

extern f32 lbl_8029C898; /* .sbss float, always runtime-zero (never written anywhere in
                           * this project) - used here as the "dot < 0" shortest-arc-flip
                           * threshold, same shared zero-compare idiom as game/AxisAngleToMtx44.c's
                           * neighboring fn_80142768's own vector-normalize guard. */
#include "game/GetReflectionAngle.h"

/**
 * @note Address: 0x80142A94
 * @note Size: 0x178
 *
 * Spherical linear interpolation from `fromQuat` to `toQuat` ({x, y, z, w})
 * by `ratio`, into `outQuat` (returned). A negative dot product takes the
 * shorter arc by negating `toQuat`'s weight; nearly equal quaternions
 * (1 - dot <= 0.001) blend linearly instead of dividing by a sine near 0.
 * `ratio` itself becomes `toQuat`'s weight.
 */
f32 *QuatSlerp(f32 *outQuat, f32 *fromQuat, f32 *toQuat, f32 ratio) {
    f32 dot = fromQuat[0] * toQuat[0] + fromQuat[1] * toQuat[1] +
        fromQuat[2] * toQuat[2] + fromQuat[3] * toQuat[3];
    s32 negate = 0;
    f32 coeffFrom;
    s32 i;

    if (dot < lbl_8029C898) {
        dot = -dot;
        negate = 1;
    }

    coeffFrom = kFloatOne - ratio;
    if (kFloatOne - dot > 0.001f) {
        f32 angle = GetReflectionAngle(dot);
        f32 invSinAngle = kFloatOne / SinPoly(angle);

        coeffFrom = SinPoly(angle * coeffFrom) * invSinAngle;
        ratio = SinPoly(angle * ratio) * invSinAngle;
    }

    if (negate) {
        ratio = -ratio;
    }

    for (i = 0; i < 4; i++) {
        outQuat[i] = coeffFrom * fromQuat[i] + ratio * toQuat[i];
    }
    return outQuat;
}
