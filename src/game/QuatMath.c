#include <dolphin/types.h>
#include <dolphin/mtx.h>

#include "game/AlignedMtx44.h"
#include "game/AlignedQuaternion.h"
#include "game/FastSqrt.h"
#include "game/QuatMath.h"
#include "game/Mtx44Identity.h"
#include "game/MathConstants.h"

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

    // Artificial register-allocator perturbation: `(0, two)` evaluates to two
    // and has no basis in retail source.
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
 * positive, otherwise from the largest diagonal element. Retail indexes
 * the second case through the flat element array.
 */
void Mtx44ToQuat(Quaternion *dst, Mtx44 m) {
    f32 s, q[4];
    s32 i, j, k;
    f32 *e = m[0];

    if (m[0][0] + m[1][1] + m[2][2] > kZeroFloat) {
        f32 t = m[0][0] + m[1][1] + m[2][2] + m[3][3];

        s = kHalf * FastInvSqrt(t);
        dst->x = s * (m[1][2] - m[2][1]);
        dst->y = s * (m[2][0] - m[0][2]);
        dst->z = s * (m[0][1] - m[1][0]);
        dst->w = s * t;
    } else {
        i = 0;
        if (e[5] > e[0]) {
            i = 1;
        }
        if (e[10] > e[i * 4 + i]) {
            i = 2;
        }
        j = kQuatNextAxis[i];
        k = kQuatNextAxis[j];
        s = FastSqrt(kFloatOne + (e[i * 4 + i] - (e[j * 4 + j] + e[k * 4 + k])));
        q[i] = s * kHalf;
        if (s != kZeroFloat) {
            s = kHalf / s;
        }
        q[3] = s * (e[j * 4 + k] - e[k * 4 + j]);
        q[j] = s * (e[i * 4 + j] + e[j * 4 + i]);
        q[k] = s * (e[i * 4 + k] + e[k * 4 + i]);
        dst->x = q[0];
        dst->y = q[1];
        dst->z = q[2];
        dst->w = q[3];
    }
}

/* The axis after `axis` in x, y, z order, wrapping. Mtx33ToQuat looks the
 * axes up through it; Mtx44ToQuat indexes kQuatNextAxis directly. */
static inline s32 NextQuatAxis(s32 axis) {
    return kQuatNextAxis[axis];
}

/**
 * @note Address: 0x80142CB4
 * @note Size: 0x288
 * @note Match: 98.49% (fuzzy) 28 (objcmp) 28 (rawdiff) equivalent
 *
 * The quaternion of the 3x3 rotation `m` (e.g. an actor's basis rows),
 * padded to a 4x4 matrix and converted as Mtx44ToQuat does. Retail fills
 * the padded matrix through an `f32 *` (so kFloatOne, a writable global,
 * is reloaded in the pivot branch), picks the pivot from the source
 * diagonal and indexes the padded matrix as 16 floats, recomputing its
 * stack address at each access.
 *
 * j and k come through the NextQuatAxis accessor: that call boundary puts
 * the pivot branch's index arithmetic in retail's order (40 raw diffs
 * reading the table directly, 28 through it).
 *
 * NonMatching, equivalent to retail: register numbering only. Tried
 * without gain before the accessor: declaration orders and block scopes,
 * int, u8 and u32 indices, other index spellings, two-dimensional or `d[]`
 * pivot reads, the ternary for `kHalf / s`, sharing Mtx44ToQuat's body as
 * an inline, and calling Mtx44ToQuat (MWCC inlines it but keeps the matrix
 * base in a register).
 */
void Mtx33ToQuat(Quaternion *dst, Mtx33 m) {
    AlignedMtx44 full;
    f32 s, q[4];
    s32 i, j, k;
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

    if (m[0][0] + m[1][1] + m[2][2] > kZeroFloat) {
        f32 t = m[0][0] + m[1][1] + m[2][2] + full.m[3][3];

        s = kHalf * FastInvSqrt(t);
        dst->x = s * (full.m[1][2] - full.m[2][1]);
        dst->y = s * (full.m[2][0] - full.m[0][2]);
        dst->z = s * (full.m[0][1] - full.m[1][0]);
        dst->w = s * t;
    } else {
        i = 0;
        if (m[1][1] > m[0][0]) {
            i = 1;
        }
        if (m[2][2] > ((f32 *) full.m)[i * 4 + i]) {
            i = 2;
        }
        j = NextQuatAxis(i);
        k = NextQuatAxis(j);
        s = FastSqrt(kFloatOne + (((f32 *) full.m)[i * 4 + i] - (((f32 *) full.m)[j * 4 + j] + ((f32 *) full.m)[k * 4 + k])));
        q[i] = s * kHalf;
        if (s != kZeroFloat) {
            s = kHalf / s;
        }
        q[3] = s * (((f32 *) full.m)[j * 4 + k] - ((f32 *) full.m)[k * 4 + j]);
        q[j] = s * (((f32 *) full.m)[i * 4 + j] + ((f32 *) full.m)[j * 4 + i]);
        q[k] = s * (((f32 *) full.m)[i * 4 + k] + ((f32 *) full.m)[k * 4 + i]);
        dst->x = q[0];
        dst->y = q[1];
        dst->z = q[2];
        dst->w = q[3];
    }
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
