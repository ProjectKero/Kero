#include <math.h>

// Ported from pikmin2's src/Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_ldexp.c
// (fdlibm, Sun Microsystems). Needed by __num2dec_internal (see ansi_fp.c).

static const double two54 = 1.80143985094819840000e+16; /* 0x43500000, 0x00000000 */
static const double twom54 = 5.55111512312578270212e-17; /* 0x3C900000, 0x00000000 */
static const double big = 1.0e+300;
static const double tiny = 1.0e-300;

/**
 * @note Address: 0x800FE6CC
 * @note Size: 0x1C4
 * @note Match: 91.15% (103/113 instructions)
 *
 * NonMatching: honest anonymous-vs-named pooled-constant gap, same
 * accepted class as game/FloatSplitUtil.c - not source-fixable.
 */
double ldexp(double x, int n)
{
    int k, hx, lx;
    if (!isfinite(x) || x == 0.0)
        return x;

    hx = __HI(x);
    lx = __LO(x);
    k = (hx & 0x7ff00000) >> 20; /* extract exponent */
    if (k == 0) { /* 0 or subnormal x */
        if ((lx | (hx & 0x7fffffff)) == 0)
            return x; /* +-0 */
        x *= two54;
        hx = __HI(x);
        k = ((hx & 0x7ff00000) >> 20) - 54;
        if (n < -50000)
            return tiny * x; /*underflow*/
    }
    if (k == 0x7ff)
        return x + x; /* NaN or Inf */
    k = k + n;
    if (k > 0x7fe)
        return big * copysign(big, x); /* overflow  */
    if (k > 0) /* normal result */
    {
        __HI(x) = (hx & 0x800fffff) | (k << 20);
        return x;
    }
    if (k <= -54)
        if (n > 50000) /* in case integer overflow in n+k */
            return big * copysign(big, x); /*overflow*/
        else
            return tiny * copysign(tiny, x); /*underflow*/
    k += 54; /* subnormal result */
    __HI(x) = (hx & 0x800fffff) | (k << 20);
    return x * twom54;
}
