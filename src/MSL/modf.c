#include <math.h>

// Ported from pikmin2's src/Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_modf.c
// (fdlibm, Sun Microsystems). Needed by __num2dec_internal (see ansi_fp.c).
//
// modf(f64 x, f64 *iptr)
// return fraction part of x, and return x's integral part in *iptr.
// Method: bit twiddling. Exception: no exception.

static const double one = 1.0;

/**
 * @note Address: 0x800FE890
 * @note Size: 0xFC
 * @note Match: 100% (fuzzy)
 */
double modf(double x, double* iptr)
{
    int i0, i1, j0;
    unsigned int i;
    i0 = __HI(x); /* high x */
    i1 = __LO(x); /* low  x */
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff; /* exponent of x */
    if (j0 < 20) { /* integer part in high x */
        if (j0 < 0) { /* |x|<1 */
            __HIp(iptr) = i0 & 0x80000000;
            __LOp(iptr) = 0; /* *iptr = +-0 */
            return x;
        } else {
            i = (0x000fffff) >> j0;
            if (((i0 & i) | i1) == 0) { /* x is integral */
                *iptr = x;
                __HI(x) &= 0x80000000;
                __LO(x) = 0; /* return +-0 */
                return x;
            } else {
                __HIp(iptr) = i0 & (~i);
                __LOp(iptr) = 0;
                return x - *iptr;
            }
        }
    } else if (j0 > 51) { /* no fraction part */
        *iptr = x * one;
        __HI(x) &= 0x80000000;
        __LO(x) = 0; /* return +-0 */
        return x;
    } else { /* fraction part in low x */
        i = ((unsigned) (0xffffffff)) >> (j0 - 20);
        if ((i1 & i) == 0) { /* x is integral */
            *iptr = x;
            __HI(x) &= 0x80000000;
            __LO(x) = 0; /* return +-0 */
            return x;
        } else {
            __HIp(iptr) = i0;
            __LOp(iptr) = i1 & (~i);
            return x - *iptr;
        }
    }
}
