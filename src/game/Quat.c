#include <dolphin/types.h>
#include "game/TrigPoly.h"
#include "game/QuatSlerp.h"
#include "game/Mtx44Identity.h"
#include "game/GetReflectionAngle.h"
#include "dolphin/mtx.h"
#include "game/MathConstants.h"
#include <dolphin/mtx.h>
#include "game/FastSqrt.h"
#include "game/NormalizeQuat.h"
#include "game/QuatInvert.h"
#include "game/QuatExpLog.h"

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

/**
 * @note Address: 0x801429CC
 * @note Size: 0xC8
 * @note Match: 100%
 *
 * Writes `src` scaled to unit length to `dst`: the length is the fast
 * square root of the sum of the four squares, and a quaternion of length
 * exactly zero becomes the identity (0, 0, 0, 1) instead of dividing.
 */
void NormalizeQuat(Quaternion *dst, Quaternion *src) {
    f32 length = FastSqrt(src->x * src->x + src->y * src->y + src->z * src->z + src->w * src->w);

    if (length == g_zeroFloat) {
        dst->w = kFloatOne;
        dst->x = g_zeroFloat;
        dst->z = g_zeroFloat;
        dst->y = g_zeroFloat;
    } else {
        f32 inverse = kFloatOne / length;

        dst->x = src->x * inverse;
        dst->y = src->y * inverse;
        dst->z = src->z * inverse;
        dst->w = src->w * inverse;
    }
}

/**
 * @note Address: 0x80142950
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * Inverts the quaternion `q` in place and returns it: the sum of squares of
 * its 4 components (1 if that is exactly 0, the same divide-by-zero guard as
 * ComputeNormalizedDelta) divides the conjugate: x, y and z are scaled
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

/**
 * @note Address: 0x80142860
 * @note Size: 0xF0
 * @note Match: 100%
 *
 * log of a unit quaternion: the vector part scaled by atan2(len, w) / len,
 * where `len` is its length (left unscaled by 0 when `len` is not
 * positive), with w set to 0.
 */
Quaternion *QuatLog(Quaternion *dst, Quaternion *q) {
    f32 len = FastSqrt(q->x * q->x + q->y * q->y + q->z * q->z);
    f32 angle = Atan2Poly(len, q->w);

    if (len > g_zeroFloat) {
        len = angle / len;
    }
    dst->x = q->x * len;
    dst->y = q->y * len;
    dst->z = q->z * len;
    dst->w = g_zeroFloat;
    return dst;
}

/**
 * @note Address: 0x80142768
 * @note Size: 0xF8
 * @note Match: 100%
 *
 * exp of the pure quaternion whose vector part is `q`'s x/y/z (its w is
 * ignored): with `len` the length of that vector, the result is
 * (v * sin(len) / len, cos(len)), or (v, cos(len)) when `len` is too small
 * to divide by.
 */
Quaternion *QuatExp(Quaternion *dst, Quaternion *q) {
    f32 len = FastSqrt(q->x * q->x + q->y * q->y + q->z * q->z);
    f32 scale;

    if (len > kFloatEpsilon) {
        scale = SinPoly(len) / len;
    } else {
        scale = kFloatOne;
    }
    dst->x = q->x * scale;
    dst->y = q->y * scale;
    dst->z = q->z * scale;
    dst->w = CosPoly(len);
    return dst;
}
