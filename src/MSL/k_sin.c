#include <math.h>

// Ported from tww's PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_sin.c
// (fdlibm, Sun Microsystems). Kernel sine on [-pi/4, pi/4].

static const double half = 5.00000000000000000000e-01;
static const double S1 = -1.66666666666666324348e-01;
static const double S2 = 8.33333333332248946124e-03;
static const double S3 = -1.98412698298579493134e-04;
static const double S4 = 2.75573137070700676789e-06;
static const double S5 = -2.50507602534068634195e-08;
static const double S6 = 1.58969099521155010221e-10;

/**
 * @note Address: 0x800FE35C
 * @note Size: 0xA0
 * @note Match: 80.00% (32/40 instructions)
 *
 * NonMatching: honest anonymous-vs-named pooled-constant gap, same
 * accepted class as game/FloatSplitUtil.c - not source-fixable.
 */
double __kernel_sin(double x, double y, int iy) {
    double z, r, v;
    int ix;
    ix = __HI(x) & 0x7fffffff;
    if (ix < 0x3e400000) {
        if ((int)x == 0)
            return x;
    }
    z = x * x;
    v = z * x;
    r = S2 + z * (S3 + z * (S4 + z * (S5 + z * S6)));
    if (iy == 0)
        return x + v * (S1 + z * r);
    else
        return x - ((z * (half * y - v * r) - y) - v * S1);
}
