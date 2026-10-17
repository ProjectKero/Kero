#ifndef _GAME_MTRANDOM
#define _GAME_MTRANDOM

#include <dolphin/types.h>

/* A 32-bit Mersenne Twister output. */
u32 MTRandom(void);

/* A uniform random value in [-range, range): 15 random bits centred on
 * zero, scaled. A macro, not an inline function: an inline call changes
 * the scheduling at every retail site. */
#define RANDOM_SPREAD(range) (((range) / 16384.0f) * (f32) ((s32) (MTRandom() & 0x7FFF) - 0x4000))

#endif
