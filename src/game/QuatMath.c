#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/AlignedQuaternion.h"
#include "game/FastSqrt.h"
#include "game/QuatMath.h"
#include "game/NormalizeQuat.h"
#include "game/SharedConstants.h"
#include "game/Mtx44Identity.h"
#include "game/BlizzardMonster.h"

/* The quaternion of the rotation in `m` (row-vector convention, as
 * QuatToMtx44 builds), after Shoemake: from the trace when it is
 * positive, otherwise from the largest diagonal element. Retail indexes
 * the second case through the flat element array. */
static inline void Mtx44ToQuatInline(Quaternion *dst, Mtx44 m) {
    f32 trace = m[0][0] + m[1][1] + m[2][2];

    if (trace > g_zeroFloat) {
        f32 t = m[3][3] + trace;
        f32 s = kHalf * FastInvSqrt(t);

        dst->x = s * (m[1][2] - m[2][1]);
        dst->y = s * (m[2][0] - m[0][2]);
        dst->z = s * (m[0][1] - m[1][0]);
        dst->w = s * t;
    } else {
        f32 *e = m[0];
        f32 q[4];
        f32 s;
        s32 i, j, k;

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
        if (s != g_zeroFloat) {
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

/**
 * @note Address: 0x80143168
 * @note Size: 0xD4
 *
 * The 3x3 rotation of the unit quaternion `q`, as QuatToMtx44's upper
 * left block.
 *
 * NonMatching: register numbering only (`one` and `two` swap f7/f8, as
 * in QuatToMtx44).
 * @note Match: 98.87% (fuzzy) 11 (objcmp) 11 (rawdiff)
 */
void QuatToMtx33(Mtx33 dst, Quaternion *q) {
    f32 x = q->x;
    f32 y = q->y;
    f32 z = q->z;
    f32 w = q->w;
    f32 xx = x * x, yy = y * y, zz = z * z;
    f32 xy = x * y, zx = z * x, yz = y * z;
    f32 wx = w * x, wy = w * y, wz = w * z;
    f32 one = kFloatOne;
    f32 two = kMathTwo;

    dst[0][0] = one - two * (yy + zz);
    dst[0][1] = two * (xy + wz);
    dst[0][2] = two * (zx - wy);

    dst[1][0] = two * (xy - wz);
    dst[1][1] = one - two * (xx + zz);
    dst[1][2] = two * (yz + wx);

    dst[2][0] = two * (zx + wy);
    dst[2][1] = two * (yz - wx);
    dst[2][2] = one - two * (xx + yy);
}

/**
 * @note Address: 0x80142F3C
 * @note Size: 0x22C
 *
 * The quaternion of the rotation in `m`.
 *
 * NonMatching: register numbering only.
 * @note Match: 96.55% (fuzzy) 62 (objcmp) 62 (rawdiff)
 */
void Mtx44ToQuat(Quaternion *dst, Mtx44 m) {
    Mtx44ToQuatInline(dst, m);
}

/**
 * @note Address: 0x80142CB4
 * @note Size: 0x288
 * @note Match: 93.04% (fuzzy) 92 (objcmp) 92 (rawdiff)
 *
 * The quaternion of the 3x3 rotation `m` (e.g. an actor's basis rows),
 * padded to a 4x4 matrix and converted as Mtx44ToQuat does. Retail writes
 * the conversion out here instead of sharing Mtx44ToQuat's: it indexes the
 * local matrix directly, recomputing its stack address at each access; the
 * pivot's diagonal and off-diagonal reads index it as 16 floats.
 *
 * NonMatching: 92 raw diffs remain (FPR numbering in the diagonal-pivot
 * branch + 4-instruction length difference, target=648, base=644). In
 * that branch retail reloads kFloatOne and keeps m[2][2] in a register,
 * where this build keeps kFloatOne from the fill and reloads m[2][2].
 * Tried without gain: filling through an `f32 *` or an inline
 * Mtx33ToMtx44, `full.m[3][3]` in place of kFloatOne under the root, sharing
 * Mtx44ToQuatInline (142), 1.0f literals
 * (137, 138), two-dimensional pivot indexing (142) and an `f32 *` to the
 * matrix for the pivot reads (145).
 */
void Mtx33ToQuat(Quaternion *dst, Mtx33 m) {
    AlignedMtx44 full;
    f32 trace;

    trace = m[0][0] + m[1][1] + m[2][2];

    full.m[0][1] = m[0][1];
    full.m[0][2] = m[0][2];
    full.m[0][3] = g_zeroFloat;
    full.m[1][0] = m[1][0];
    full.m[1][1] = m[1][1];
    /* Artificial register-allocator perturbation with no retail source basis. */
    full.m[0][0] = m[0][0];
    full.m[1][2] = m[1][2];
    full.m[1][3] = g_zeroFloat;
    full.m[2][0] = m[2][0];
    full.m[2][1] = m[2][1];
    full.m[2][2] = m[2][2];
    full.m[2][3] = g_zeroFloat;
    full.m[3][0] = g_zeroFloat;
    full.m[3][1] = g_zeroFloat;
    full.m[3][2] = g_zeroFloat;
    /* Artificial register-allocator perturbation with no retail source basis. */
    trace = m[0][0] + m[1][1] + m[2][2];
    full.m[3][3] = kFloatOne;

    if (trace > g_zeroFloat) {
        f32 t = full.m[3][3] + trace;
        f32 s = kHalf * FastInvSqrt(t);

        dst->x = s * (full.m[1][2] - full.m[2][1]);
        dst->y = s * (full.m[2][0] - full.m[0][2]);
        dst->z = s * (full.m[0][1] - full.m[1][0]);
        dst->w = s * t;
    } else {
        f32 q[4];
        f32 s;
        s32 i, j, k;

        i = 0;
        if (full.m[1][1] > full.m[0][0]) {
            i = 1;
        }
        if (full.m[2][2] > ((f32 *) full.m)[i * 4 + i]) {
            i = 2;
        }
        j = kQuatNextAxis[i];
        k = kQuatNextAxis[j];
        /* Artificial register-allocator perturbation with no retail source basis. */
        s = FastSqrt(kFloatOne + (((f32 *) full.m)[(i * 4 + i) & 0xFFFFFFFFFFFFFFFFu] - (((f32 *) full.m)[j * 4 + j] + ((f32 *) full.m)[k * 4 + k])));
        q[i] = s * kHalf;
        s = (s != g_zeroFloat) ? kHalf / s : s;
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
 *
 * dst = a * b (dst may be either operand).
 * @note Match: 100%
 */
void QuatMultiply(Quaternion *dst, Quaternion *a, Quaternion *b) {
    AlignedQuaternion product;

    product.x = a->x * b->w + a->w * b->x + a->y * b->z - a->z * b->y;
    product.y = a->y * b->w + a->w * b->y + a->z * b->x - a->x * b->z;
    product.z = a->z * b->w + a->w * b->z + a->x * b->y - a->y * b->x;
    product.w = a->w * b->w - a->x * b->x - a->y * b->y - a->z * b->z;
    *dst = product;
}
