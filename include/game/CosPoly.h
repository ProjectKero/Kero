#ifndef GAME_COSPOLY_H
#define GAME_COSPOLY_H

#include <dolphin/types.h>

/* Paired-single polynomial approximation of cos(a) (range-reduced via
 * g_sinCosRangeReduction on |a|). The body reads only `a`; callers still
 * set up `b` and `c`. */
f32 CosPoly(f32 a);

#endif
