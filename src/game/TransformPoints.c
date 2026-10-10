#include <dolphin/types.h>
#include "game/TransformPoints.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"

/**
 * @note Address: 0x801404E0
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Single-point (non-looping) version of game/TransformPoints.c's per-point
 * math: transforms one packed vec3 point (`pt`) by the 4x3 part of `mtx`
 * (3 row-pairs reloaded fresh rather than kept live, since there's no loop
 * to amortize them across) plus a translation bias (`mtx+0x30`/`mtx+0x38`),
 * writing the result to `dst`. Real Gekko paired-single SIMD (m2c can't
 * decode it), hand-transcribed directly from disasm matching this
 * project's existing asm-block idiom.
 *
 * Confirmed 3-arg (dst, pt, mtx) signature via every one of its call sites
 * (game/DrawItemListSetup.c, game/TestPointWithinScaledRadiusOfAabb.c, game/TestPointInsideConvexFaceRegion.c,
 * game/RenderSlotItems.c - all already landed and declaring this exact
 * signature as an extern). game/LevelStateUpdate.c used to declare a
 * stale local extern `fn_801404E0(f32*,f32*,f32*,f32,f32)` (5 args) for
 * the same symbol name - confirmed via real disasm and fixed to call the
 * real 3-arg `TransformPoint` through this shared header instead (this
 * function only ever reads r3-r5; the site's other 2 "args" were just
 * m2c overcounting nearby-live registers, same class of bug documented
 * elsewhere in this project for GXSetViewport).
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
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
#endif // clang-format on
}

/**
 * @note Address: 0x8014048C
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Same shape as game/TransformPoints.c's per-point paired-single
 * multiply-accumulate loop, but only reads the first 3 matrix row-pairs
 * (f0-f5, 0x30 bytes) and never adds a translation bias - i.e. rotates
 * `count` packed vec3 direction vectors from `src` into `dst` by the 3x3
 * part of `mtx` only, ignoring any translation row. Real Gekko
 * paired-single SIMD (m2c can't decode it), hand-transcribed directly
 * from disasm matching this project's existing asm-block idiom.
 *
 * No confirmed callers yet. Part of the same small matrix-transform
 * utility cluster at 0x8014038C-0x80140570 as game/TransformPoints.c/
 * game/TransformAndNormalizeVectors.c/game/TransformPoint.c/
 * game/RotatePoint.c. Real name/param types unconfirmed beyond the
 * disasm-confirmed (mtx, dst, src, count) shape.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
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
#endif // clang-format on
}

/**
 * @note Address: 0x801403E8
 * @note Size: 0xA4
 * @note Match: 100% (fuzzy)
 *
 * Same 4x4-matrix point transform as game/TransformPoints.c (mtx rows in
 * f0-f5, translation bias in f6/f7), but additionally re-normalizes each
 * transformed point afterward via the standard Gekko paired-single
 * fast-inverse-magnitude idiom (`ps_rsqrte` + one Newton-Raphson refine
 * step against the same `kRsqrtNRCoeffs` coefficient pair game/
 * Vec3NormalizeH.c uses - no threshold-skip branch here though, always
 * refines). Needs all 14 volatile float registers (f0-f13) live at once
 * for the matrix rows + per-point accumulators, forcing the loop-invariant
 * NR coefficient into nonvolatile f31 (hence the real stack
 * frame/stfd-f31 save here, absent from TransformPoints.c). Real Gekko
 * paired-single SIMD (m2c can't decode it), hand-transcribed directly
 * from disasm matching this project's existing asm-block idiom.
 *
 * Real caller confirmed: UpdateYawSpinMotion calls this with `count`=3
 * to re-normalize 3 in-place vectors after building a rotation matrix.
 * Real name/param types otherwise unconfirmed beyond the disasm-
 * confirmed (mtx, dst, src, count) shape.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). It takes the
 * ps_rsqrte estimate.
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
#endif // clang-format on
}

/**
 * @note Address: 0x8014038C
 * @note Size: 0x5C
 * @note Match: 100% (fuzzy)
 *
 * Transforms `count` packed vec3 points from `src` into `dst` by the 4x4
 * paired-single matrix `mtx` (8 psq_l pairs = 16 floats: 3 row-pairs used
 * as multiply rows, the 4th row-pair - `mtx+0x30`/`mtx+0x38` - added once
 * per point as a translation bias rather than multiplied, matching a
 * row-vector*matrix convention with the translation stored as the
 * matrix's own last row). Each point is read as (x,y) via a paired load
 * then (z) via a single (W=1) load - the hardware fills the unread second
 * lane with 1.0, though that implicit w is never actually consumed here
 * (the bias is added directly, not multiplied by it). Output is stored
 * the same way: (x,y) paired, (z) single (discarding the padding lane).
 * Real Gekko paired-single SIMD (m2c can't decode it), hand-transcribed
 * directly from disasm matching this project's existing asm-block idiom
 * (game/MtxRowConcat.c, dolphin/gx/GXTransform.c).
 *
 * Confirmed 4-arg (mtx, dst, src, count) signature via every one of its 6
 * call sites (game/BuildAabbCorners.c, game/TestSweepVsSkinnedMeshEntry.c,
 * game/TestSweepVsStaticMeshEntry.c, game/TestSweepVsFaceMesh.c, game/TestAabbAgainstFrustum.c - the first
 * 5 all already landed and already declared this exact signature as an
 * extern). A generic "transform N points by a 4x4 matrix" utility reused
 * throughout collision/culling/rendering code - real name unconfirmed.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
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
#endif // clang-format on
}
