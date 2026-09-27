#ifndef _GAME_COMPUTETRIANGLECROSS
#define _GAME_COMPUTETRIANGLECROSS

#include <dolphin/types.h>

/* dst = (p1 - p0) x (p2 - p1), the unnormalized normal of triangle
 * p0,p1,p2. */
void ComputeTriangleCross(void *dst, void *p0, void *p1, void *p2);

#endif
