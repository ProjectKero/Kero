#include <math.h>

// Landed 2026-09 (cross-reference pass against yannicksuter/smstrikers-decomp's
// byte-verified MSL_Common tree). This is fn_800FE4F8, a real, standalone
// MSL/fdlibm floor() - previously believed unreachable and folded as a
// private `static` helper inside MSL/k_rem_pio2.c (see that file's own
// former comment). Found via its RETAIL relocation: __kernel_rem_pio2's own
// `bl` to its floor() call (raw_bytes_match on k_rem_pio2.o's __kernel_rem_pio2
// at +0x384) targets 0x800FE4F8, which sits in a previously-unclaimed 0x148-byte
// splits.txt gap between MSL/cos.c (ends 0x800FE4F8) and MSL/frexp.c (starts
// 0x800FE640) - exactly this function's real size. Source confirmed identical
// to smstrikers-decomp's PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/s_floor.c
// (fdlibm, Sun Microsystems), itself `MatchingFor(...)` all 3 of that
// project's retail revisions. k_rem_pio2.c's local static `floor`/`floor_huge`
// duplicate has been removed in favor of calling this real external floor()
// (declared in math.h) - closing that file's own floor-call relocation gap
// (retail's real target is this function, not an anonymous local static).

static const double huge = 1.0e300;

/**
 * @note Address: 0x800FE4F8
 * @note Size: 0x148
 * @note Match: 92.68% (76/82 instructions)
 *
 * NonMatching: honest anonymous-vs-named pooled-constant gap, same
 * accepted class as game/FloatSplitUtil.c - not source-fixable.
 */
double floor(double x) {
    int i0, i1, j0;
    unsigned i, j;
    i0 = __HI(x);
    i1 = __LO(x);
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
    if (j0 < 20) {
        if (j0 < 0) {
            if (huge + x > 0.0) {
                if (i0 >= 0) {
                    i0 = i1 = 0;
                } else if (((i0 & 0x7fffffff) | i1) != 0) {
                    i0 = 0xbff00000;
                    i1 = 0;
                }
            }
        } else {
            i = (0x000fffff) >> j0;
            if (((i0 & i) | i1) == 0)
                return x;
            if (huge + x > 0.0) {
                if (i0 < 0)
                    i0 += (0x00100000) >> j0;
                i0 &= (~i);
                i1 = 0;
            }
        }
    } else if (j0 > 51) {
        if (j0 == 0x400)
            return x + x;
        else
            return x;
    } else {
        i = ((unsigned)(0xffffffff)) >> (j0 - 20);
        if ((i1 & i) == 0)
            return x;
        if (huge + x > 0.0) {
            if (i0 < 0) {
                if (j0 == 20)
                    i0 += 1;
                else {
                    j = i1 + (1 << (52 - j0));
                    if (j < i1)
                        i0 += 1;
                    i1 = j;
                }
            }
            i1 &= (~i);
        }
    }
    __HI(x) = i0;
    __LO(x) = i1;
    return x;
}
