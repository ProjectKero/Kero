#ifndef _MATH_H_
#define _MATH_H_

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

#endif
