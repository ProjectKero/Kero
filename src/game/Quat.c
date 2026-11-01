#include <dolphin/types.h>
#include "game/TrigPoly.h"
#include "game/QuatSlerp.h"
#include "game/Mtx44.h"
#include "game/GetReflectionAngle.h"
#include "dolphin/mtx.h"
#include "game/MathConstants.h"
#include "game/FastSqrt.h"
#include "game/NormalizeQuat.h"
#include "game/QuatInvert.h"
#include "game/QuatExpLog.h"
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/AlignedQuaternion.h"
#include "game/QuatMath.h"
#include "game/QuatToMtx44.h"
#include "game/AsmQualifier.h"

/**
 * @note Address: 0x80143340
 * @note Size: 0x74
 * @note Match: 100%
 *
 * dst = the rotation `axisAngle` describes: {axis * sin(angle / 2),
 * cos(angle / 2)}. Returns dst.
 *
 * Asm: paired-single code has no C form.
 */
Quaternion *AxisAngleToQuat(register Quaternion *dst, register AxisAngle *axisAngle) {
    f32 sinHalf;
    f32 cosHalf;

    SinCosPoly(&sinHalf, &cosHalf, axisAngle->angle * kHalf);
#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs     f0, sinHalf
        psq_l   f2, 8(axisAngle), 1, 0
        psq_l   f1, 0(axisAngle), 0, 0
        ps_mul  f2, f2, f0
        lfs     f3, cosHalf
        ps_mul  f1, f1, f0
        ps_merge00 f2, f2, f3
        psq_st  f1, 0(dst), 0, 0
        psq_st  f2, 8(dst), 0, 0
    }
#else // clang-format on
    dst->x = axisAngle->axis.x * sinHalf;
    dst->y = axisAngle->axis.y * sinHalf;
    dst->z = axisAngle->axis.z * sinHalf;
    dst->w = cosHalf;
#endif
    return dst;
}

/**
 * @note Address: 0x8014323C
 * @note Size: 0x104
 * @note Match: 100%
 *
 * Converts the unit quaternion `quat` ({x, y, z, w}) into the rotation
 * matrix `dst` (row-vector convention, as ConcatMtx44):
 *
 *   dst[0] = { 1-2(y^2+z^2),  2(xy+wz),     2(zx-wy),     0 }
 *   dst[1] = { 2(xy-wz),      1-2(x^2+z^2), 2(yz+wx),     0 }
 *   dst[2] = { 2(zx+wy),      2(yz-wx),     1-2(x^2+y^2), 0 }
 *   dst[3] = { 0,             0,            0,            1 }
 *
 * 1, 2 and 0 come from the shared math constants.
 */
void QuatToMtx44(Mtx44 dst, Quaternion *quat) {
    f32 x = quat->x;
    f32 y = quat->y;
    f32 z = quat->z;
    f32 w = quat->w;
    f32 xx = x * x, yy = y * y, zz = z * z;
    f32 xy = x * y, zx = z * x, yz = y * z;
    f32 wx = w * x, wy = w * y, wz = w * z;
    f32 one;
    f32 two = kMathTwo;
    f32 *twoPtr;
    f32 zero = kZeroFloat;

    one = kFloatOne;
    dst[0][0] = one - two * (yy + zz);
    dst[0][1] = two * (xy + wz);
    /* Artificial: reads `two` through a pointer, kept for register allocation. */
    twoPtr = &two;
    dst[0][2] = *twoPtr * (zx - wy);
    dst[1][0] = two * (xy - wz);
    dst[1][1] = one - two * (xx + zz);
    dst[1][2] = two * (yz + wx);

    dst[2][0] = two * (zx + wy);
    dst[2][1] = two * (yz - wx);
    dst[2][2] = one - two * (xx + yy);

    dst[0][3] = dst[1][3] = dst[2][3] = zero;
    dst[3][0] = dst[3][1] = dst[3][2] = zero;
    dst[3][3] = one;
}

/**
 * @note Address: 0x80143168
 * @note Size: 0xD4
 * @note Match: 100%
 *
 * The 3x3 rotation of the unit quaternion `q`, as QuatToMtx44's upper
 * left block.
 *
 */
void QuatToMtx33(Mtx33 dst, Quaternion *q) {
    f32 x = q->x;
    f32 y = q->y;
    f32 z = q->z;
    f32 w = q->w;
    f32 xx = x * x, yy = y * y, zz = z * z;
    f32 xy = x * y, zx = z * x, yz = y * z;
    f32 wx = w * x, wy = w * y, wz = w * z;
    f32 two = kMathTwo;
    f32 one = kFloatOne;

    dst[0][0] = one - two * (yy + zz);
    dst[0][1] = two * (xy + wz);
    dst[0][2] = two * (zx - wy);

    dst[1][0] = two * (xy - wz);
    dst[1][1] = one - two * (xx + zz);
    dst[1][2] = two * (yz + wx);

    /* Artificial: comma no-op, kept for register allocation. */
    dst[2][0] = ((0, two)) * (zx + wy);
    dst[2][1] = two * (yz - wx);
    dst[2][2] = one - two * (xx + yy);
}

/**
 * @note Address: 0x80142F3C
 * @note Size: 0x22C
 * @note Match: 100%
 *
 * The quaternion of the rotation in `m` (row-vector convention, as
 * QuatToMtx44 builds), after Shoemake: from the trace when it is
 * positive, otherwise from the largest diagonal element.
 */
void Mtx44ToQuat(Quaternion *dst, Mtx44 m) {
    f32 s, q[4];
    s32 i, j, k;

    if (m[0][0] + m[1][1] + m[2][2] > kZeroFloat) {
        f32 t = m[0][0] + m[1][1] + m[2][2] + m[3][3];

        s = kHalf * FastInvSqrt(t);
        dst->x = s * (m[1][2] - m[2][1]);
        dst->y = s * (m[2][0] - m[0][2]);
        dst->z = s * (m[0][1] - m[1][0]);
        dst->w = s * t;
    } else {
        i = 0;
        if (m[1][1] > m[0][0]) {
            i = 1;
        }
        if (m[2][2] > ((f32 *) m)[i * 4 + i]) {
            i = 2;
        }
        j = kQuatNextAxis[i];
        k = kQuatNextAxis[j];
        s = FastSqrt(kFloatOne + (((f32 *) m)[i * 4 + i] - (((f32 *) m)[j * 4 + j] + ((f32 *) m)[k * 4 + k])));
        q[i] = s * kHalf;
        if (s != kZeroFloat) {
            s = kHalf / s;
        }
        q[3] = s * (((f32 *) m)[j * 4 + k] - ((f32 *) m)[k * 4 + j]);
        q[j] = s * (((f32 *) m)[i * 4 + j] + ((f32 *) m)[j * 4 + i]);
        q[k] = s * (((f32 *) m)[i * 4 + k] + ((f32 *) m)[k * 4 + i]);
        dst->x = q[0];
        dst->y = q[1];
        dst->z = q[2];
        dst->w = q[3];
    }
}

/**
 * @note Address: 0x80142CB4
 * @note Size: 0x288
 * @note Match: 100%
 *
 * The quaternion of the 3x3 rotation `m` (e.g. an actor's basis rows):
 * pads it to a 4x4 matrix and converts that with Mtx44ToQuat, which the
 * compiler inlines here.
 */
void Mtx33ToQuat(Quaternion *dst, Mtx33 m) {
    AlignedMtx44 full;
    f32 *d = (f32 *)full.m;

    d[0] = m[0][0];
    d[1] = m[0][1];
    d[2] = m[0][2];
    d[3] = kZeroFloat;
    d[4] = m[1][0];
    d[5] = m[1][1];
    d[6] = m[1][2];
    d[7] = kZeroFloat;
    d[8] = m[2][0];
    d[9] = m[2][1];
    d[10] = m[2][2];
    d[11] = kZeroFloat;
    d[12] = kZeroFloat;
    d[13] = kZeroFloat;
    d[14] = kZeroFloat;
    d[15] = kFloatOne;

    Mtx44ToQuat(dst, full.m);
}

/**
 * @note Address: 0x80142C0C
 * @note Size: 0xA8
 * @note Match: 100%
 *
 * dst = a * b (dst may be either operand).
 */
void QuatMultiply(Quaternion *dst, Quaternion *a, Quaternion *b) {
    AlignedQuaternion product;

    product.x = a->x * b->w + a->w * b->x + a->y * b->z - a->z * b->y;
    product.y = a->y * b->w + a->w * b->y + a->z * b->x - a->x * b->z;
    product.z = a->z * b->w + a->w * b->z + a->x * b->y - a->y * b->x;
    product.w = a->w * b->w - a->x * b->x - a->y * b->y - a->z * b->z;
    *dst = product;
}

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

    if (dot < kZeroFloat) {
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

    if (length == kZeroFloat) {
        dst->w = kFloatOne;
        dst->x = kZeroFloat;
        dst->z = kZeroFloat;
        dst->y = kZeroFloat;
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

    if (norm == kZeroFloat) {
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

    if (len > kZeroFloat) {
        len = angle / len;
    }
    dst->x = q->x * len;
    dst->y = q->y * len;
    dst->z = q->z * len;
    dst->w = kZeroFloat;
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
