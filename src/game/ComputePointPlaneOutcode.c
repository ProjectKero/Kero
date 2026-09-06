#include <dolphin/types.h>
#include "game/PlaneOutcode.h"
#include "game/PSMathAsm.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern f32 lbl_8029FD90; /* 0.0f, confirmed via direct DOL byte read @ 0x8029FD90 */

/**
 * @note Address: 0x8012CE6C
 * @note Size: 0x54
 *
 * Computes a point-vs-N-planes "outcode" bitmask: bit `i` (1<<i) is set
 * when `point` is on the reject side (`dot < 0.0f`) of `planes[i]`
 * (`nx*x + ny*y + nz*z + d`, the plane's own `d` folded in via `point`'s
 * implicit homogeneous w=1.0 - see doc comment below). Used by the level's
 * box-vs-clip-planes classifier (game/ClassifyBoxVsPlanes.c, tests all 8
 * corners of an AABB this way and AND/OR-folds the 8 outcodes) and, per
 * that function's own caller fn_800C7AFC (still undecompiled - a large
 * recursive octree walk mixing this box test with per-node geometry
 * clipping/rendering, deferred as too large for a single pass), a
 * rendering-octree frustum/clip-plane cull.
 *
 * Real Gekko paired-single dot product, hand-transcribed as an asm island
 * (m2c cannot decode ps_* instructions - see include/game/PSMathAsm.h):
 * `point` is loaded as one {x,y} pair plus a single-element {z,1.0} pair
 * (format 1 forces the 2nd slot to the literal 1.0), and `planes[i]` as
 * {nx,ny} + {nz,d} pairs (both format 0, no filler - `d` is a real stored
 * value) - the implicit 1.0 multiplies against `d` in the `ps_madd`, which
 * is exactly how the plane's constant term folds into the fold-summed dot
 * product without a separate scalar add.
 *
 * TRUE 100% (raw_bytes_match) - the `point` load hoisted above the loop
 * and declaring `bit` before `mask` were both needed to get retail's
 * exact register assignment (r0=bit, r4=mask); the initial reload-inside-
 * loop / `mask`-first draft only fuzzy-matched 67%.
 */
s32 ComputePointPlaneOutcode(f32 *point, s32 planeCount, Plane *planes) {
    s32 bit;
    s32 mask = 1 << planeCount;
    s32 outcode = 0;
    Plane *pl = planes;
    register f32 ps_1, ps_2;
    register f32 *pp = point;
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    ps_1, 0(pp), 0, 0
        psq_l    ps_2, 8(pp), 1, 0
    }
#endif // clang-format on

    for (bit = 1; bit < mask; bit <<= 1, pl++) {
        f32 dot;
        {
            register f32 ps_0, ps_3, ps_4;
            register Plane *ppl = pl;
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l    ps_3, 0(ppl), 0, 0
                psq_l    ps_4, 8(ppl), 0, 0
                ps_mul   ps_3, ps_3, ps_1
                PS_DOT_MADD_SUM0(ps_3, ps_3, ps_3, ps_4, ps_2)
            }
#endif // clang-format on
            dot = ps_3;
        }
        if (dot < lbl_8029FD90) {
            outcode |= bit;
        }
    }
    return outcode;
}
