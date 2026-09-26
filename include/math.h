#ifndef _MATH_H_
#define _MATH_H_

#include <dolphin/types.h>
#include <float.h>

#define NAN       (*(float*) __float_nan)
#define HUGE_VALF (*(float*) __float_huge)

// Trimmed down from pikmin2's stl/fdlibm.h + PowerPC_EABI_Support/MSL_C/MSL_Common/math_api.h.
// Only what ansi_fp.c/printf.c actually need is declared here - GameCube/Broadway
// is big-endian, so the fdlibm __HI/__LO macros only need the big-endian half.
#define __HI(x)  (*(int*) &(x))
#define __LO(x)  (*(1 + (int*) &(x)))
#define __HIp(x) (*(int*) (x))
#define __LOp(x) (*(1 + (int*) (x)))

#define SIGNBIT(x) ((int) (__HI(x) & 0x80000000))

// int __fpclassifyd(f64): fdlibm-style classification (1=NaN, 2=Inf, 3=zero,
// 4=normal, 5=subnormal), from pikmin2's math_api.h.
static inline int __fpclassifyd(double x)
{
    switch (__HI(x) & 0x7ff00000) {
    case 0x7ff00000:
        if ((__HI(x) & 0x000fffff) || (__LO(x) & 0xffffffff))
            return 1;
        else
            return 2;
    case 0:
        if ((__HI(x) & 0x000fffff) || (__LO(x) & 0xffffffff))
            return 5;
        else
            return 3;
    }
    return 4;
}

#define fpclassify(x) (__fpclassifyd((double) (x)))
#define isinf(x)      (fpclassify(x) == 2)
#define isfinite(x)   (fpclassify(x) > 2)

double frexp(double x, int* eptr);
double ldexp(double x, int n);
double modf(double x, double* iptr);
double copysign(double x, double y);
double floor(double x);
static inline float floorf(float x) { return floor(x); }

#define PI 3.1415927f

/* real MWCC PowerPC intrinsic (reciprocal sqrt estimate), confirmed via
 * pikmin2's own include/stl/math.h declaration `f64 __frsqrte(f64);` */
extern f64 __frsqrte(f64);

/* MSL's inline sqrtf: three Newton-Raphson refinements of __frsqrte. */
static inline f32 sqrtf(f32 x) {
    static const f64 _half = .5;
    static const f64 _three = 3.0;
    volatile f32 y;
    if (x > 0.0f) {
        f64 guess = __frsqrte((f64)x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

/* MSL's inline sqrt: four Newton-Raphson refinements of __frsqrte. */
static inline double sqrt(double x) {
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x == 0) {
        return 0;
    } else if (x) {
        return NAN;
    }

    return HUGE_VALF;
}

double pow(double x, double y);
static inline float powf(float x, float y) { return pow(x, y); }
double fmod(double x, double y);
static inline float fmodf(float x, float y) { return fmod(x, y); }

double cos(double x);
f32 cosf(f32 x);

/* real MWCC PowerPC intrinsic (fabs.d), confirmed via pikmin2's own
 * include/stl/math.h declaration `f64 __fabs(f64);`. */
extern f64 __fabs(f64);
#define fabs(x) __fabs(x)

/* fdlibm kernel functions (Sun Microsystems fdlibm, ported from tww's
 * MSL_Common_Embedded/Math/Double_precision), needed by cos()'s real
 * argument-reduction chain. */
double __kernel_cos(double x, double y);
double __kernel_sin(double x, double y, int iy);
int __kernel_rem_pio2(double *x, double *y, int e0, int nx, int prec, const int *ipio2);
int __ieee754_rem_pio2(double x, double *y);
double __ieee754_fmod(double x, double y);
double __ieee754_pow(double x, double y);

#endif
