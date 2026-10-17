#include <dolphin/types.h>
#include "game/TrigPoly.h"
#include "game/QuatSlerp.h"
#include "game/SharedConstants.h"
#include "game/Mtx44Identity.h"
#include "game/BlizzardMonster.h"
#include "game/GetReflectionAngle.h"

/**
 * @note Address: 0x80142A94
 * @note Size: 0x178
 * @note Match: 100%
 *
 * Spherical linear interpolation from `fromQuat` to `toQuat` ({x, y, z, w})
 * by `ratio`, into `outQuat` (returned). A negative dot product takes the
 * shorter arc by negating `toQuat`'s weight; nearly equal quaternions
 * (1 - dot <= 0.001) blend linearly instead of dividing by a sine near 0.
 * `ratio` itself becomes `toQuat`'s weight.
 */
Quaternion *QuatSlerp(Quaternion *outQuat, Quaternion *fromQuat, Quaternion *toQuat, f32 ratio) {
    f32 dot = fromQuat->x * toQuat->x + fromQuat->y * toQuat->y +
        fromQuat->z * toQuat->z + fromQuat->w * toQuat->w;
    s32 negate = 0;
    f32 coeffFrom;

    if (dot < g_zeroFloat) {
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

    outQuat->x = coeffFrom * fromQuat->x + ratio * toQuat->x;
    outQuat->y = coeffFrom * fromQuat->y + ratio * toQuat->y;
    outQuat->z = coeffFrom * fromQuat->z + ratio * toQuat->z;
    outQuat->w = coeffFrom * fromQuat->w + ratio * toQuat->w;
    return outQuat;
}
