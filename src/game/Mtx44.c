#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Mtx44Identity.h"
#include "game/MathConstants.h"
#include "game/RotatePoint.h"
#include "game/TransformPoints.h"
#include "game/MathConstants.h" // IWYU pragma: keep
#include "game/MtxRowConcat.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/MtxTranspose44.h"
#include "game/ScaleMtx44Rows3.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

const f32 kZeroFloat;

/**
 * @note Address: 0x80140570
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Writes a 4x4 identity matrix into `dst`. Not the SDK's PSMTXIdentity
 * (that one writes a 3x4 Mtx); this is the game's own Mtx44 writer, in
 * Gekko paired-single asm.
 */
void Mtx44Identity(register Mtx44 dst) {
    register f32 ps_0, ps_1, ps_2;
    register const f32 *pOne = &kFloatOne;
    register const f32 *pZero = &kZeroFloat;

#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs        ps_1, 0(pOne)
        lfs        ps_0, 0(pZero)
        ps_merge00 ps_2, ps_0, ps_1
        ps_merge00 ps_1, ps_1, ps_0
        psq_st     ps_1, 0(dst), 0, 0
        psq_st     ps_0, 8(dst), 0, 0
        psq_st     ps_2, 0x10(dst), 0, 0
        psq_st     ps_0, 0x18(dst), 0, 0
        psq_st     ps_0, 0x20(dst), 0, 0
        psq_st     ps_1, 0x28(dst), 0, 0
        psq_st     ps_0, 0x30(dst), 0, 0
        psq_st     ps_2, 0x38(dst), 0, 0
    }
#else
    s32 row, col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            dst[row][col] = (row == col) ? *pOne : *pZero;
        }
    }
#endif // clang-format on
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x8014052C
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Single-vector version of RotateVectors's per-point math: rotates one
 * packed vec3 direction vector (`src`) by the 3x3 part of `mtx`, with no
 * translation added, writing the result to `dst`. Gekko paired-single asm.
 *
 * Called by OpSpawnActorFromDirectionVector. Part of the same small
 * matrix-transform group (0x8014038C-0x80140570) as TransformPoints,
 * TransformAndNormalizeVectors, RotateVectors and TransformPoint.
 */
void RotatePoint(register void *dst, register void *src, register void *mtx) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l     ps_0, 0(src), 0, 0
        psq_l     ps_2, 0(mtx), 0, 0
        psq_l     ps_3, 8(mtx), 0, 0
        ps_muls0  ps_4, ps_2, ps_0
        psq_l     ps_2, 0x10(mtx), 0, 0
        ps_muls0  ps_5, ps_3, ps_0
        psq_l     ps_3, 0x18(mtx), 0, 0
        psq_l     ps_1, 8(src), 1, 0
        ps_madds1 ps_4, ps_2, ps_0, ps_4
        psq_l     ps_2, 0x20(mtx), 0, 0
        ps_madds1 ps_5, ps_3, ps_0, ps_5
        psq_l     ps_3, 0x28(mtx), 0, 0
        ps_madds0 ps_4, ps_2, ps_1, ps_4
        ps_madds0 ps_5, ps_3, ps_1, ps_5
        psq_st    ps_4, 0(dst), 0, 0
        psq_st    ps_5, 8(dst), 1, 0
    }
#else // clang-format on
    const f32 (*m)[4] = mtx;
    const f32 *in = src;
    f32 *out = dst;
    f32 x = in[0], y = in[1], z = in[2];
    s32 i;

    for (i = 0; i < 3; i++) {
        out[i] = m[0][i] * x + m[1][i] * y + m[2][i] * z;
    }
#endif
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x801404E0
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Single-point version of game/TransformPoints.c's per-point math:
 * transforms one packed vec3 point (`pt`) by the 4x3 part of `mtx` plus a
 * translation bias (`mtx+0x30`/`mtx+0x38`), writing the result to `dst`.
 * Gekko paired-single asm.
 *
 * Callers: DrawItemListSetup, TestPointWithinScaledRadiusOfAabb,
 * TestPointInsideConvexFaceRegion, game/RenderSlotItems.c.
 */
void TransformPoint(register void *dst, register void *pt, register void *mtx) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l     ps_0, 0(pt), 0, 0
        psq_l     ps_2, 0(mtx), 0, 0
        psq_l     ps_4, 0x30(mtx), 0, 0
        psq_l     ps_3, 8(mtx), 0, 0
        ps_madds0 ps_4, ps_2, ps_0, ps_4
        psq_l     ps_5, 0x38(mtx), 0, 0
        psq_l     ps_2, 0x10(mtx), 0, 0
        ps_madds0 ps_5, ps_3, ps_0, ps_5
        psq_l     ps_3, 0x18(mtx), 0, 0
        ps_madds1 ps_4, ps_2, ps_0, ps_4
        psq_l     ps_1, 8(pt), 1, 0
        psq_l     ps_2, 0x20(mtx), 0, 0
        ps_madds1 ps_5, ps_3, ps_0, ps_5
        psq_l     ps_3, 0x28(mtx), 0, 0
        ps_madds0 ps_4, ps_2, ps_1, ps_4
        ps_madds0 ps_5, ps_3, ps_1, ps_5
        psq_st    ps_4, 0(dst), 0, 0
        psq_st    ps_5, 8(dst), 1, 0
    }
#else // clang-format on
    const f32 (*m)[4] = mtx;
    const f32 *in = pt;
    f32 *out = dst;
    f32 x = in[0], y = in[1], z = in[2];
    s32 i;

    for (i = 0; i < 3; i++) {
        out[i] = m[3][i] + m[0][i] * x + m[1][i] * y + m[2][i] * z;
    }
#endif
}

/**
 * @note Address: 0x8014048C
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Same shape as game/TransformPoints.c's per-point paired-single
 * multiply-accumulate loop, but only reads the first 3 matrix row-pairs
 * (0x30 bytes) and never adds a translation bias - i.e. rotates `count`
 * packed vec3 direction vectors from `src` into `dst` by the 3x3 part of
 * `mtx` only, ignoring any translation row. Gekko paired-single asm.
 *
 * No callers are known. Part of the same small matrix-transform group
 * (0x8014038C-0x80140570) as TransformPoints, TransformAndNormalizeVectors,
 * TransformPoint and game/RotatePoint.c.
 */
void RotateVectors(register void *mtx, register void *dst, register void *src, register s32 count) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l     ps_0, 0(mtx), 0, 0
        psq_l     ps_1, 8(mtx), 0, 0
        psq_l     ps_2, 0x10(mtx), 0, 0
        psq_l     ps_3, 0x18(mtx), 0, 0
        psq_l     ps_4, 0x20(mtx), 0, 0
        psq_l     ps_5, 0x28(mtx), 0, 0
        mtctr     count
    loop:
        psq_l     ps_6, 0(src), 0, 0
        psq_l     ps_7, 8(src), 1, 0
        addi      src, src, 0xc
        ps_muls0  ps_8, ps_0, ps_6
        ps_muls0  ps_9, ps_1, ps_6
        ps_madds1 ps_8, ps_2, ps_6, ps_8
        ps_madds1 ps_9, ps_3, ps_6, ps_9
        ps_madds0 ps_8, ps_4, ps_7, ps_8
        ps_madds0 ps_9, ps_5, ps_7, ps_9
        psq_st    ps_8, 0(dst), 0, 0
        psq_st    ps_9, 8(dst), 1, 0
        addi      dst, dst, 0xc
        bdnz      loop
    }
#else // clang-format on
    const f32 (*m)[4] = mtx;
    const f32 *in = src;
    f32 *out = dst;
    s32 i;

    for (; count > 0; count--) {
        f32 x = in[0], y = in[1], z = in[2];

        for (i = 0; i < 3; i++) {
            out[i] = m[0][i] * x + m[1][i] * y + m[2][i] * z;
        }
        in += 3;
        out += 3;
    }
#endif
}

/**
 * @note Address: 0x801403E8
 * @note Size: 0xA4
 * @note Match: 100%
 *
 * Same 4x4-matrix point transform as game/TransformPoints.c, but also
 * re-normalizes each transformed point afterward with the paired-single
 * fast inverse magnitude (`ps_rsqrte` + one Newton-Raphson step against the
 * same `kRsqrtNRCoeffs` pair game/Vec3NormalizeH.c uses, always refined, with
 * no threshold skip). Gekko paired-single asm; it needs every volatile float
 * register for the matrix rows and accumulators, so the Newton-Raphson
 * coefficient lives in f31.
 *
 * UpdateYawSpinAnimation calls this with `count` = 3 to re-normalize 3
 * in-place vectors after building a rotation matrix.
 */
void TransformAndNormalizeVectors(register void *mtx, register void *dst, register void *src, register s32 count) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9, ps_10, ps_11, ps_12, ps_13, ps_c;

#ifdef __MWERKS__ // clang-format off
    ASM {
        mtctr     count
        la        count, kRsqrtNRCoeffs(r0) /* count is dead after mtctr; its register takes the coefficients */
        psq_l     ps_c, 0(count), 0, 0
        psq_l     ps_0, 0(mtx), 0, 0
        psq_l     ps_1, 8(mtx), 0, 0
        psq_l     ps_2, 0x10(mtx), 0, 0
        psq_l     ps_3, 0x18(mtx), 0, 0
        psq_l     ps_4, 0x20(mtx), 0, 0
        psq_l     ps_5, 0x28(mtx), 0, 0
        psq_l     ps_6, 0x30(mtx), 0, 0
        psq_l     ps_7, 0x38(mtx), 0, 0
    loop:
        psq_l     ps_8, 0(src), 0, 0
        psq_l     ps_9, 8(src), 1, 0
        addi      src, src, 0xc
        ps_madds0 ps_10, ps_0, ps_8, ps_6
        ps_madds0 ps_11, ps_1, ps_8, ps_7
        ps_madds1 ps_10, ps_2, ps_8, ps_10
        ps_madds1 ps_11, ps_3, ps_8, ps_11
        ps_madds0 ps_12, ps_4, ps_9, ps_10
        ps_madds0 ps_13, ps_5, ps_9, ps_11
        ps_mul    ps_10, ps_12, ps_12
        ps_madd   ps_11, ps_13, ps_13, ps_10
        ps_sum0   ps_10, ps_11, ps_10, ps_10
        ps_rsqrte ps_8, ps_10
        fmuls     ps_9, ps_8, ps_10
        ps_muls1  ps_11, ps_8, ps_c
        fnmsubs   ps_9, ps_9, ps_8, ps_c
        fmuls     ps_8, ps_9, ps_11
        ps_muls0  ps_10, ps_12, ps_8
        ps_muls0  ps_11, ps_13, ps_8
        psq_st    ps_10, 0(dst), 0, 0
        psq_st    ps_11, 8(dst), 1, 0
        addi      dst, dst, 0xc
        bdnz      loop
    }
#else // clang-format on
    const f32 (*m)[4] = mtx;
    const f32 *in = src;
    f32 *out = dst;
    s32 i;

    for (; count > 0; count--) {
        f32 x = in[0], y = in[1], z = in[2];
        f32 v[3];
        f32 invLen;

        for (i = 0; i < 3; i++) {
            v[i] = m[3][i] + m[0][i] * x + m[1][i] * y + m[2][i] * z;
        }
        invLen = 1.0f / __builtin_sqrtf(v[2] * v[2] + v[0] * v[0] + v[1] * v[1]);
        for (i = 0; i < 3; i++) {
            out[i] = v[i] * invLen;
        }
        in += 3;
        out += 3;
    }
#endif
}

/**
 * @note Address: 0x8014038C
 * @note Size: 0x5C
 * @note Match: 100%
 *
 * Transforms `count` packed vec3 points from `src` into `dst` by the 4x4
 * paired-single matrix `mtx` (3 row-pairs used as multiply rows, the 4th
 * row-pair - `mtx+0x30`/`mtx+0x38` - added once per point as a translation
 * bias rather than multiplied: a row-vector*matrix convention with the
 * translation stored as the matrix's last row). Each point is read as (x,y)
 * via a paired load then (z) via a single load (the hardware fills the
 * second lane with 1.0, which is never used), and stored the same way.
 * Gekko paired-single asm.
 *
 * Callers: BuildAabbCorners, TestSweepVsSkinnedMeshEntry,
 * TestSweepVsStaticMeshEntry, TestSweepVsFaceMesh, TestAabbAgainstFrustum. A
 * generic "transform N points by a 4x4 matrix" utility used throughout the
 * collision, culling and rendering code.
 */
void TransformPoints(register void *mtx, register void *dst, register void *src, register s32 count) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9, ps_10, ps_11;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l     ps_0, 0(mtx), 0, 0
        psq_l     ps_1, 8(mtx), 0, 0
        psq_l     ps_2, 0x10(mtx), 0, 0
        psq_l     ps_3, 0x18(mtx), 0, 0
        psq_l     ps_4, 0x20(mtx), 0, 0
        psq_l     ps_5, 0x28(mtx), 0, 0
        psq_l     ps_6, 0x30(mtx), 0, 0
        psq_l     ps_7, 0x38(mtx), 0, 0
        mtctr     count
    loop:
        psq_l     ps_8, 0(src), 0, 0
        psq_l     ps_9, 8(src), 1, 0
        addi      src, src, 0xc
        ps_madds0 ps_10, ps_0, ps_8, ps_6
        ps_madds0 ps_11, ps_1, ps_8, ps_7
        ps_madds1 ps_10, ps_2, ps_8, ps_10
        ps_madds1 ps_11, ps_3, ps_8, ps_11
        ps_madds0 ps_10, ps_4, ps_9, ps_10
        ps_madds0 ps_11, ps_5, ps_9, ps_11
        psq_st    ps_10, 0(dst), 0, 0
        psq_st    ps_11, 8(dst), 1, 0
        addi      dst, dst, 0xc
        bdnz      loop
    }
#else // clang-format on
    const f32 (*m)[4] = mtx;
    const f32 *in = src;
    f32 *out = dst;
    s32 i;

    for (; count > 0; count--) {
        f32 x = in[0], y = in[1], z = in[2];

        for (i = 0; i < 3; i++) {
            out[i] = m[3][i] + m[0][i] * x + m[1][i] * y + m[2][i] * z;
        }
        in += 3;
        out += 3;
    }
#endif
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x801402A8
 * @note Size: 0xE4
 * @note Match: 100%
 *
 * A 4x4 matrix concatenation: `heldMtx` (read once as 4 paired-single rows)
 * is combined with each row of `rowSrc` (4 floats per output row) with the
 * row-vector*matrix multiply-accumulate idiom (ps_muls0/ps_madds0/ps_madds1),
 * writing 4 output rows to `dst`. Not the SDK's PSMTXConcat, which works on
 * 3x4 Mtx (0x30 bytes); this one works on 4x4 (0x40-byte) matrices, e.g.
 * Mtx44. Called from game/DrawEngineFlush.c and DrawItemListSetup as
 * `ConcatMtx44(dst, rowSrc, heldMtx)` (their `base`/`src` parameters are
 * rowSrc/heldMtx). Gekko paired-single asm.
 */
void ConcatMtx44(register void *dst, register void *rowSrc, register void *heldMtx) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9, ps_10, ps_11;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l     ps_0, 0(heldMtx), 0, 0
        psq_l     ps_8, 0(rowSrc), 0, 0
        psq_l     ps_1, 8(heldMtx), 0, 0
        ps_muls0  ps_10, ps_0, ps_8
        psq_l     ps_2, 0x10(heldMtx), 0, 0
        ps_muls0  ps_11, ps_1, ps_8
        psq_l     ps_3, 0x18(heldMtx), 0, 0
        psq_l     ps_4, 0x20(heldMtx), 0, 0
        ps_madds1 ps_10, ps_2, ps_8, ps_10
        ps_madds1 ps_11, ps_3, ps_8, ps_11
        psq_l     ps_9, 8(rowSrc), 0, 0
        psq_l     ps_5, 0x28(heldMtx), 0, 0
        ps_madds0 ps_10, ps_4, ps_9, ps_10
        psq_l     ps_6, 0x30(heldMtx), 0, 0
        ps_madds0 ps_11, ps_5, ps_9, ps_11
        psq_l     ps_7, 0x38(heldMtx), 0, 0
        ps_madds1 ps_10, ps_6, ps_9, ps_10
        psq_l     ps_8, 0x10(rowSrc), 0, 0
        ps_madds1 ps_11, ps_7, ps_9, ps_11
        psq_l     ps_9, 0x18(rowSrc), 0, 0
        psq_st    ps_10, 0(dst), 0, 0
        ps_muls0  ps_10, ps_0, ps_8
        psq_st    ps_11, 8(dst), 0, 0
        ps_muls0  ps_11, ps_1, ps_8
        ps_madds1 ps_10, ps_2, ps_8, ps_10
        ps_madds1 ps_11, ps_3, ps_8, ps_11
        psq_l     ps_8, 0x20(rowSrc), 0, 0
        ps_madds0 ps_10, ps_4, ps_9, ps_10
        ps_madds0 ps_11, ps_5, ps_9, ps_11
        ps_madds1 ps_10, ps_6, ps_9, ps_10
        ps_madds1 ps_11, ps_7, ps_9, ps_11
        psq_l     ps_9, 0x28(rowSrc), 0, 0
        psq_st    ps_10, 0x10(dst), 0, 0
        ps_muls0  ps_10, ps_0, ps_8
        psq_st    ps_11, 0x18(dst), 0, 0
        ps_muls0  ps_11, ps_1, ps_8
        ps_madds1 ps_10, ps_2, ps_8, ps_10
        ps_madds1 ps_11, ps_3, ps_8, ps_11
        psq_l     ps_8, 0x30(rowSrc), 0, 0
        ps_madds0 ps_10, ps_4, ps_9, ps_10
        ps_madds0 ps_11, ps_5, ps_9, ps_11
        ps_madds1 ps_10, ps_6, ps_9, ps_10
        ps_madds1 ps_11, ps_7, ps_9, ps_11
        psq_l     ps_9, 0x38(rowSrc), 0, 0
        psq_st    ps_10, 0x20(dst), 0, 0
        ps_muls0  ps_10, ps_0, ps_8
        psq_st    ps_11, 0x28(dst), 0, 0
        ps_muls0  ps_11, ps_1, ps_8
        ps_madds1 ps_10, ps_2, ps_8, ps_10
        ps_madds1 ps_11, ps_3, ps_8, ps_11
        ps_madds0 ps_10, ps_4, ps_9, ps_10
        ps_madds0 ps_11, ps_5, ps_9, ps_11
        ps_madds1 ps_10, ps_6, ps_9, ps_10
        ps_madds1 ps_11, ps_7, ps_9, ps_11
        psq_st    ps_10, 0x30(dst), 0, 0
        psq_st    ps_11, 0x38(dst), 0, 0
    }
#else
    f32 (*out)[4] = dst;
    const f32 (*rows)[4] = rowSrc;
    f32 held[4][4];
    s32 row, col;

    /* The asm reads all of heldMtx and each rowSrc row before storing, so dst may alias either. */
    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            held[row][col] = ((const f32 (*)[4]) heldMtx)[row][col];
        }
    }
    for (row = 0; row < 4; row++) {
        f32 a0 = rows[row][0], a1 = rows[row][1], a2 = rows[row][2], a3 = rows[row][3];

        for (col = 0; col < 4; col++) {
            out[row][col] = a0 * held[0][col] + a1 * held[1][col] + a2 * held[2][col] + a3 * held[3][col];
        }
    }
#endif // clang-format on
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x80140244
 * @note Size: 0x64
 * @note Match: 100%
 *
 * In-place sibling of game/MtxTranspose44.c (TransposeMtx44) - the same
 * paired-single 4x4 transpose shuffle, with a single `mtx` argument used as
 * both the source and the destination instead of separate `dst`/`src`.
 * Gekko paired-single asm.
 */
void TransposeMtx44InPlace(register Mtx44 mtx) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l      ps_0, 0(mtx), 0, 0
        psq_l      ps_2, 0x10(mtx), 0, 0
        psq_l      ps_4, 0x20(mtx), 0, 0
        psq_l      ps_6, 0x30(mtx), 0, 0
        ps_merge00 ps_8, ps_0, ps_2
        psq_l      ps_1, 8(mtx), 0, 0
        psq_l      ps_3, 0x18(mtx), 0, 0
        ps_merge00 ps_9, ps_4, ps_6
        psq_l      ps_5, 0x28(mtx), 0, 0
        psq_l      ps_7, 0x38(mtx), 0, 0
        psq_st     ps_8, 0(mtx), 0, 0
        ps_merge11 ps_8, ps_0, ps_2
        psq_st     ps_9, 8(mtx), 0, 0
        ps_merge11 ps_9, ps_4, ps_6
        psq_st     ps_8, 0x10(mtx), 0, 0
        ps_merge00 ps_8, ps_1, ps_3
        psq_st     ps_9, 0x18(mtx), 0, 0
        ps_merge00 ps_9, ps_5, ps_7
        psq_st     ps_8, 0x20(mtx), 0, 0
        ps_merge11 ps_8, ps_1, ps_3
        psq_st     ps_9, 0x28(mtx), 0, 0
        ps_merge11 ps_9, ps_5, ps_7
        psq_st     ps_8, 0x30(mtx), 0, 0
        psq_st     ps_9, 0x38(mtx), 0, 0
    }
#else // clang-format on
    s32 row, col;

    for (row = 0; row < 4; row++) {
        for (col = row + 1; col < 4; col++) {
            f32 t = mtx[row][col];

            mtx[row][col] = mtx[col][row];
            mtx[col][row] = t;
        }
    }
#endif
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x801401E0
 * @note Size: 0x64
 * @note Match: 100%
 *
 * A 4x4 transpose: reads 4 paired-single rows from `src` and, via
 * ps_merge00 (both ps0 halves) / ps_merge11 (both ps1 halves), interleaves
 * them into `dst` - the paired-single 4x4 transpose idiom (a 2x2 block
 * transpose applied to each of the 4 row-pairs). `dst` is a full 4x4 (Mtx44,
 * 16 floats), not a 3x4 Mtx. Called from game/RenderPipeline.c as
 * `TransposeMtx44(dst, src)` to build camera/texture matrices from
 * g_renderState+0x80/+0x1190/+0xB40-relative source data. Gekko
 * paired-single asm.
 */
void TransposeMtx44(register Mtx44 dst, register void *src) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l      ps_0, 0(src), 0, 0
        psq_l      ps_2, 0x10(src), 0, 0
        psq_l      ps_4, 0x20(src), 0, 0
        psq_l      ps_6, 0x30(src), 0, 0
        ps_merge00 ps_8, ps_0, ps_2
        psq_l      ps_1, 8(src), 0, 0
        psq_l      ps_3, 0x18(src), 0, 0
        ps_merge00 ps_9, ps_4, ps_6
        psq_l      ps_5, 0x28(src), 0, 0
        psq_l      ps_7, 0x38(src), 0, 0
        psq_st     ps_8, 0(dst), 0, 0
        ps_merge11 ps_8, ps_0, ps_2
        psq_st     ps_9, 8(dst), 0, 0
        ps_merge11 ps_9, ps_4, ps_6
        psq_st     ps_8, 0x10(dst), 0, 0
        ps_merge00 ps_8, ps_1, ps_3
        psq_st     ps_9, 0x18(dst), 0, 0
        ps_merge00 ps_9, ps_5, ps_7
        psq_st     ps_8, 0x20(dst), 0, 0
        ps_merge11 ps_8, ps_1, ps_3
        psq_st     ps_9, 0x28(dst), 0, 0
        ps_merge11 ps_9, ps_5, ps_7
        psq_st     ps_8, 0x30(dst), 0, 0
        psq_st     ps_9, 0x38(dst), 0, 0
    }
#else
    const f32 (*in)[4] = src;
    f32 tmp[4][4];
    s32 row, col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            tmp[col][row] = in[row][col];
        }
    }
    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            dst[row][col] = tmp[row][col];
        }
    }
#endif // clang-format on
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x80140174
 * @note Size: 0x6C
 * @note Match: 100%
 *
 * Scales all 4 rows of a Mtx44 element-wise by a per-axis vector (col0 *=
 * v.x, col1 *= v.y, col2 *= v.z, col3 untouched). Called by
 * BuildNodeWorldToLocalMtx (with an inverse-scale vector, to undo an actor's
 * per-axis scale when building its world-to-local transform) and
 * UpdateBottleCapGallery. Gekko paired-single asm.
 */
void ScaleMtx44ByAxisVec(register void *outMtx, register void *scale) {
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l   f0, 0(scale), 0, 0
        psq_l   f2, 0(outMtx), 0, 0
        psq_l   f1, 8(scale), 1, 0
        psq_l   f3, 8(outMtx), 0, 0
        ps_mul  f2, f2, f0
        ps_mul  f3, f3, f1
        psq_st  f2, 0(outMtx), 0, 0
        psq_st  f3, 8(outMtx), 0, 0
        psq_l   f2, 0x10(outMtx), 0, 0
        psq_l   f3, 0x18(outMtx), 0, 0
        ps_mul  f2, f2, f0
        ps_mul  f3, f3, f1
        psq_st  f2, 0x10(outMtx), 0, 0
        psq_st  f3, 0x18(outMtx), 0, 0
        psq_l   f2, 0x20(outMtx), 0, 0
        psq_l   f3, 0x28(outMtx), 0, 0
        ps_mul  f2, f2, f0
        ps_mul  f3, f3, f1
        psq_st  f2, 0x20(outMtx), 0, 0
        psq_st  f3, 0x28(outMtx), 0, 0
        psq_l   f2, 0x30(outMtx), 0, 0
        psq_l   f3, 0x38(outMtx), 0, 0
        ps_mul  f2, f2, f0
        ps_mul  f3, f3, f1
        psq_st  f2, 0x30(outMtx), 0, 0
        psq_st  f3, 0x38(outMtx), 0, 0
    }
#else // clang-format on
    f32 (*m)[4] = outMtx;
    const f32 *s = scale;
    s32 row;

    for (row = 0; row < 4; row++) {
        m[row][0] *= s[0];
        m[row][1] *= s[1];
        m[row][2] *= s[2];
    }
#endif
}

/**
 * @note Address: 0x80140120
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Scales the first 3 rows of a Mtx44 in place by a per-axis scale vector
 * (row0 *= scale.x, row1 *= scale.y, row2 *= scale.z, row3 untouched).
 * Called by BuildNodeWorldToLocalMtx's 3 functions whenever an actor's
 * ACTOR_FLAG_SCALED bit is set. Gekko paired-single asm.
 */
void ScaleMtx44Rows3(register void *outMtx, register void *scale) {
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l   f0, 0(scale), 0, 0
        psq_l   f2, 0(outMtx), 0, 0
        psq_l   f3, 8(outMtx), 0, 0
        ps_muls0 f2, f2, f0
        psq_l   f1, 8(scale), 1, 0
        ps_muls0 f3, f3, f0
        psq_st  f2, 0(outMtx), 0, 0
        psq_st  f3, 8(outMtx), 0, 0
        psq_l   f2, 0x10(outMtx), 0, 0
        psq_l   f3, 0x18(outMtx), 0, 0
        ps_muls1 f2, f2, f0
        ps_muls1 f3, f3, f0
        psq_st  f2, 0x10(outMtx), 0, 0
        psq_st  f3, 0x18(outMtx), 0, 0
        psq_l   f2, 0x20(outMtx), 0, 0
        psq_l   f3, 0x28(outMtx), 0, 0
        ps_muls0 f2, f2, f1
        ps_muls0 f3, f3, f1
        psq_st  f2, 0x20(outMtx), 0, 0
        psq_st  f3, 0x28(outMtx), 0, 0
    }
#else // clang-format on
    f32 (*m)[4] = outMtx;
    const f32 *s = scale;
    s32 row, col;

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 4; col++) {
            m[row][col] *= s[row];
        }
    }
#endif
}
