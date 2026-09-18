#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x80140C38
 * @note Size: 0x7C
 * @note Match: 97.23% (fuzzy)
 *
 * The raw (un-normalized) cross-product core of game/ComputeTriangleNormal.c -
 * same consecutive-edge cross product (`edgeA = p1-p0`, `edgeB = p2-p1`,
 * result = edgeA x edgeB) via the identical paired-single shuffle
 * (`ps_merge10`/`ps_msub`/`ps_merge11`/`ps_merge01`), just without that
 * function's own normalize tail. Real Gekko paired-single SIMD (m2c
 * can't decode it), hand-transcribed directly from disasm matching
 * this project's existing asm-block idiom. No caller found yet; real
 * name/param types unconfirmed beyond the disasm-confirmed
 * (dst, p0, p1, p2) shape.
 *
 * NonMatching, 13/31 real word diffs (correct 124-byte length) - the
 * exact same "4 cross-product spill slots land at different stack
 * offsets than retail" MWCC stack-slot-allocation residual already
 * documented and confirmed unfixable-via-reordering on
 * game/ComputeTriangleNormal.c's own doc comment (same 4 locals, same
 * bucketing behavior). Not re-investigated here - see that file's own
 * writeup for what was tried.
 */
void fn_80140C38(register void *dst, register void *p0, register void *p1, register void *p2) {
    f32 edgeBxy[2] __attribute__((aligned(8)));
    f32 edgeBz;
    f32 edgeAxy[2] __attribute__((aligned(8)));
    f32 edgeAz;
    register f32 *pEdgeBxy = edgeBxy;
    register f32 *pEdgeBz = &edgeBz;
    register f32 *pEdgeAxy = edgeAxy;
    register f32 *pEdgeAz = &edgeAz;
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l      ps_1, 8(p1), 1, 0
        psq_l      ps_0, 8(p0), 1, 0
        psq_l      ps_2, 0(p1), 0, 0
        ps_sub     ps_1, ps_1, ps_0
        psq_l      ps_0, 0(p0), 0, 0
        psq_l      ps_4, 8(p2), 1, 0
        ps_sub     ps_2, ps_2, ps_0
        psq_l      ps_3, 8(p1), 1, 0
        psq_st     ps_1, 0(pEdgeAz), 1, 0
        ps_sub     ps_4, ps_4, ps_3
        psq_l      ps_1, 0(p2), 0, 0
        psq_l      ps_0, 0(p1), 0, 0
        lfs        ps_6, 0(pEdgeAz)
        ps_sub     ps_1, ps_1, ps_0
        psq_st     ps_4, 0(pEdgeBz), 1, 0
        lfs        ps_5, 0(pEdgeBz)
        ps_mul     ps_6, ps_1, ps_6
        psq_st     ps_1, 0(pEdgeBxy), 0, 0
        ps_merge10 ps_0, ps_1, ps_1
        ps_muls0   ps_1, ps_1, ps_2
        psq_st     ps_2, 0(pEdgeAxy), 0, 0
        ps_msub    ps_6, ps_2, ps_5, ps_6
        ps_msub    ps_0, ps_2, ps_0, ps_1
        ps_merge11 ps_1, ps_6, ps_6
        ps_merge01 ps_0, ps_6, ps_0
        psq_st     ps_1, 0(dst), 1, 0
        ps_neg     ps_0, ps_0
        psq_st     ps_0, 4(dst), 0, 0
    }
#endif // clang-format on
}
