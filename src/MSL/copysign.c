#include <math.h>

// Ported from pikmin2's src/Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_copysign.c
// (fdlibm, Sun Microsystems). Needed by ldexp (see ldexp.c).
//
// copysign(f64 x, f64 y)
// copysign(x,y) returns a value with the magnitude of x and
// with the sign bit of y.

/**
 * @note Address: 0x800FE3FC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 */
double copysign(double x, double y)
{
    __HI(x) = (__HI(x) & 0x7fffffff) | (__HI(y) & 0x80000000);
    return x;
}
