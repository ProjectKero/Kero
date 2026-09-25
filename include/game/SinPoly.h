#ifndef GAME_SINPOLY_H
#define GAME_SINPOLY_H

#include <dolphin/types.h>

/* Paired-single polynomial approximation of sin(a) (range-reduced via
 * g_sinCosRangeReduction, result carries a's sign). The body reads only
 * `a`; callers still set up `b`. */
f32 SinPoly(f32 a);

#endif
