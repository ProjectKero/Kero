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
 * @note Match: 100% (fuzzy)
 *
 * Computes a point-vs-N-planes "outcode" bitmask: bit `i` (1<<i) is
 * set when `point` is on the reject side (`dot < 0.0f`) of `planes[i]`
 * (`nx*x + ny*y + nz*z + d`, the plane's own `d` folded in via
 * `point`'s implicit homogeneous w=1.0). Real Gekko paired-single dot
 * product, hand-transcribed as an asm island: `point` is loaded as one
 * {x,y} pair plus a single-element {z,1.0} pair, and `planes[i]` as
 * {nx,ny} + {nz,d} pairs, with the implicit 1.0 multiplying against
 * `d` to fold the plane's constant term into the dot product.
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
