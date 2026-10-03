#include <dolphin/types.h>
#include "game/TransformPoint.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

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
