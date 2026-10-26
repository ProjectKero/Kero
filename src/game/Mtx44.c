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
 * Writes a 4x4 identity matrix into `dst`. Not the SDK's own
 * PSMTXIdentity (that one operates on the SDK's 3x4 Mtx and uses a
 * different instruction pattern); this is a distinct game-specific
 * Mtx44 writer. Real Gekko paired-single SIMD, hand-transcribed
 * directly from disasm.
 *
 * Asm: written with paired-single stores; MWCC compiles the C form below
 * to scalar loads and stores instead.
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
 * Single-vector (non-looping) version of RotateVectors's per-point math:
 * rotates one packed vec3 direction vector (`src`) by the 3x3 part of `mtx`
 * only (3 row-pairs reloaded fresh, no loop to amortize them across), with no
 * translation added, writing the result to `dst`. Gekko paired-single SIMD,
 * hand-transcribed from disasm.
 *
 * Confirmed 3-arg (dst, src, mtx) signature via its call site (game/
 * OpSpawnActorFromDirectionVector, already landed, declaring this exact signature as an
 * extern). Part of the same small matrix-transform utility cluster at
 * 0x8014038C-0x80140570 as game/TransformPoints.c/
 * TransformAndNormalizeVectors, RotateVectors/
 * TransformPoint.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void RotatePoint(register void *dst, register void *src, register void *mtx) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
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
#endif // clang-format on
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
 * Single-point (non-looping) version of game/TransformPoints.c's per-point
 * math: transforms one packed vec3 point (`pt`) by the 4x3 part of `mtx` (3
 * row-pairs reloaded fresh rather than kept live, since there's no loop to
 * amortize them across) plus a translation bias (`mtx+0x30`/`mtx+0x38`),
 * writing the result to `dst`. Gekko paired-single SIMD, hand-transcribed
 * from disasm.
 *
 * 3-arg (dst, pt, mtx) signature, as declared by every one of its call sites
 * (DrawItemListSetup, TestPointWithinScaledRadiusOfAabb,
 * TestPointInsideConvexFaceRegion, game/RenderSlotItems.c). It only reads
 * r3-r5.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void TransformPoint(register void *dst, register void *pt, register void *mtx) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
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
#endif // clang-format on
}

/**
 * @note Address: 0x8014048C
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Same shape as game/TransformPoints.c's per-point paired-single
 * multiply-accumulate loop, but only reads the first 3 matrix row-pairs
 * (f0-f5, 0x30 bytes) and never adds a translation bias - i.e. rotates
 * `count` packed vec3 direction vectors from `src` into `dst` by the 3x3 part
 * of `mtx` only, ignoring any translation row. Gekko paired-single SIMD,
 * hand-transcribed from disasm.
 *
 * No confirmed callers yet. Part of the same small matrix-transform
 * utility cluster at 0x8014038C-0x80140570 as game/TransformPoints.c/
 * TransformAndNormalizeVectors, TransformPoint/
 * game/RotatePoint.c.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void RotateVectors(register void *mtx, register void *dst, register void *src, register s32 count) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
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
#endif // clang-format on
}

/**
 * @note Address: 0x801403E8
 * @note Size: 0xA4
 * @note Match: 100%
 *
 * Same 4x4-matrix point transform as game/TransformPoints.c (mtx rows in
 * f0-f5, translation bias in f6/f7), but additionally re-normalizes each
 * transformed point afterward via the standard Gekko paired-single
 * fast-inverse-magnitude idiom (`ps_rsqrte` + one Newton-Raphson refine step
 * against the same `kRsqrtNRCoeffs` coefficient pair game/ Vec3NormalizeH.c
 * uses - no threshold-skip branch here though, always refines). Needs all 14
 * volatile float registers (f0-f13) live at once for the matrix rows +
 * per-point accumulators, forcing the loop-invariant NR coefficient into
 * nonvolatile f31 (hence the real stack frame/stfd-f31 save here, absent from
 * TransformPoints.c). Gekko paired-single SIMD, hand-transcribed from disasm.
 *
 * Real caller confirmed: UpdateYawSpinAnimation calls this with `count`=3
 * to re-normalize 3 in-place vectors after building a rotation matrix.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). It takes the
 * ps_rsqrte estimate.
 */
void TransformAndNormalizeVectors(register void *mtx, register void *dst, register void *src, register s32 count) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9, ps_10, ps_11, ps_12, ps_13, ps_c;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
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
#endif // clang-format on
}

/**
 * @note Address: 0x8014038C
 * @note Size: 0x5C
 * @note Match: 100%
 *
 * Transforms `count` packed vec3 points from `src` into `dst` by the 4x4
 * paired-single matrix `mtx` (8 psq_l pairs = 16 floats: 3 row-pairs used as
 * multiply rows, the 4th row-pair - `mtx+0x30`/`mtx+0x38` - added once per
 * point as a translation bias rather than multiplied, matching a
 * row-vector*matrix convention with the translation stored as the matrix's
 * own last row). Each point is read as (x,y) via a paired load then (z) via a
 * single (W=1) load - the hardware fills the unread second lane with 1.0,
 * though that implicit w is never actually consumed here (the bias is added
 * directly, not multiplied by it). Output is stored the same way: (x,y)
 * paired, (z) single (discarding the padding lane). Gekko paired-single SIMD,
 * hand-transcribed from disasm (game/MtxRowConcat.c,
 * dolphin/gx/GXTransform.c).
 *
 * Confirmed 4-arg (mtx, dst, src, count) signature via every one of its 6
 * call sites (BuildAabbCorners, TestSweepVsSkinnedMeshEntry,
 * TestSweepVsStaticMeshEntry, TestSweepVsFaceMesh, TestAabbAgainstFrustum - the first
 * 5 all already landed and already declared this exact signature as an
 * extern). A generic "transform N points by a 4x4 matrix" utility reused
 * throughout collision/culling/rendering code.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void TransformPoints(register void *mtx, register void *dst, register void *src, register s32 count) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9, ps_10, ps_11;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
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
#endif // clang-format on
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
 * A 4x4-matrix "concat"-shaped operation: `heldMtx` (r5, read once as 4
 * paired-single rows) is combined with each row of `rowSrc` (r4, read 4
 * floats per output row) via the standard row-vector*matrix
 * multiply-accumulate idiom (ps_muls0/ps_madds0/ps_madds1), writing 4
 * output rows to `dst` (r3). NOT the SDK's own PSMTXConcat (that one operates on
 * 3x4 Mtx (0x30 bytes) with an interleaved/scheduled instruction order
 * and a `Unit01` constant; this one is unscheduled/sequential and
 * operates on 4x4 (0x40-byte) matrices, e.g. Mtx44) - likely a
 * game-specific utility. Called from game/
 * DrawEngineFlush.c and DrawItemListSetup as
 * `ConcatMtx44(dst, rowSrc, heldMtx)` (their own `base`/`src` parameter
 * names refer to rowSrc/heldMtx respectively - kept for call-site
 * consistency, not renamed here). `register f32 ps_N`
 * locals let MWCC's own allocator pick the physical f-regs, matching the
 * project's existing asm-block idiom (dolphin/gx/GXTransform.c).
 *
 * Asm: written with paired-single multiply-accumulates; MWCC compiles the
 * C form below to scalar loads and fused multiplies instead.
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
 * In-place sibling of game/MtxTranspose44.c (TransposeMtx44) - the exact same
 * paired-single 4x4 transpose shuffle, just with a single `mtx` argument used
 * as both the read source and write destination instead of separate
 * `dst`/`src`.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void TransposeMtx44InPlace(register Mtx44 mtx) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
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
#endif // clang-format on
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
 * A 4x4-matrix transpose-shaped shuffle: reads 4 paired-single rows from
 * `src` and, via ps_merge00 (take both ps0 halves) / ps_merge11 (take
 * both ps1 halves), interleaves them into `dst` - the classic
 * paired-single 4x4 transpose idiom (2x2 block transpose applied to
 * each of the 4 row-pairs). Real dst buffer is a full 4x4 (0x40 bytes,
 * Mtx44), NOT a 3x4 Mtx (0x30 bytes) - confirmed via disasm (writes 16
 * floats at offsets 0x0/0x8/../0x38). Called from game/RenderPipeline.c
 * as `TransposeMtx44(dst, src)` to build camera/texture matrices from
 * g_renderState+0x80/+0x1190/+0xB40-relative source data (itself not yet
 * modeled). Hand-transcribed directly from disasm, not derived - `register f32 ps_N` locals let MWCC's own
 * allocator pick the physical f-regs, matching the project's existing
 * asm-block idiom (dolphin/gx/GXTransform.c).
 *
 * Asm: written with paired-single loads and merges; MWCC compiles a C
 * transpose to scalar loads and stores instead.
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
 * Scales every one of a Mtx44's own 4 rows, all 4 columns, element-wise by a
 * shared per-axis vector (col0 *= v.x, col1 *= v.y, col2 *= v.z, col3 *=
 * v[3]) - confirmed via retail disasm (a real Gekko paired-single ps_mul
 * sequence applied identically to all 4 rows, no branches). Was previously
 * unclaimed, address-contiguous right after ScaleMtx44Rows3 above; called by
 * BuildNodeWorldToLocalMtx (with an inverse-scale vector, to undo a Actor's
 * own per-axis scale when building its world-to-local transform) and game/
 * UpdateBottleCapGallery. Hand-transcribed as a real asm island, same
 * convention as ScaleMtx44Rows3 above.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void ScaleMtx44ByAxisVec(register void *outMtx, register void *scale) {
    /* FIXME: asm with no C equivalent for non-MWCC builds. */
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
#endif // clang-format on
}

/**
 * @note Address: 0x80140120
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Scales a Mtx44's own first 3 rows in place by a per-axis scale vector (row0
 * *= scale.x, row1 *= scale.y, row2 *= scale.z, row3 untouched) - confirmed
 * via retail disasm (a real Gekko paired-single ps_muls0/ps_muls1 sequence,
 * no branches). Hand-transcribed as a real asm island (matching this
 * project's own ps_math_asm_blocks convention) rather than plain scalar C,
 * since MWCC's own auto-vectorizer did not reproduce retail's exact
 * paired-single form from a straightforward scalar rewrite (0xC4 vs retail's
 * 0x54 bytes). Was previously unclaimed; called by BuildNodeWorldToLocalMtx's
 * own 3 functions whenever a Actor's own ACTOR_FLAG_SCALED bit is set.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void ScaleMtx44Rows3(register void *outMtx, register void *scale) {
    /* FIXME: asm with no C equivalent for non-MWCC builds. */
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
#endif // clang-format on
}
