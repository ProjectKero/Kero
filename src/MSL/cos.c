#include <math.h>

// Ported from tww's PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_cos.c
// (fdlibm, Sun Microsystems).

/**
 * @note Address: 0x800FE424
 * @note Size: 0xD4
 * @note Match: 98.11% (52/53 instructions)
 *
 * NonMatching: honest anonymous-vs-named pooled-constant gap, same
 * accepted class as game/FloatSplitUtil.c - not source-fixable.
 */
double cos(double x) {
    double y[2], z = 0.0;
    int n, ix;

    ix = __HI(x);
    ix &= 0x7fffffff;
    if (ix <= 0x3fe921fb)
        return __kernel_cos(x, z);
    else if (ix >= 0x7ff00000)
        return x - x;
    else {
        n = __ieee754_rem_pio2(x, y);
        switch (n & 3) {
        case 0:
            return __kernel_cos(y[0], y[1]);
        case 1:
            return -__kernel_sin(y[0], y[1], 1);
        case 2:
            return -__kernel_cos(y[0], y[1]);
        default:
            return __kernel_sin(y[0], y[1], 1);
        }
    }
}
