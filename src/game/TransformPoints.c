#include <dolphin/types.h>
#include "game/TransformPoints.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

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
