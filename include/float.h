#ifndef _FLOAT_H_
#define _FLOAT_H_

// Kero's f64 is IEEE-754 double (53-bit mantissa incl. implicit bit); see
// pikmin2's stl/float.h for the full MSL float.h this is trimmed from.
#define DBL_MANT_DIG 53
#define FLT_MAX 3.4028235e+38f
#define FLT_EPSILON 1.1920928955078125e-07f

extern unsigned long __float_nan[];
extern unsigned long __float_huge[];

#endif
