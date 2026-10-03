#ifndef _GAME_COMPUTETRIANGLECROSS
#define _GAME_COMPUTETRIANGLECROSS

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* dst = (p1 - p0) x (p2 - p1), the unnormalized normal of triangle
 * p0,p1,p2. */
void ComputeTriangleCross(Vec *dst, Vec *p0, Vec *p1, Vec *p2);

#endif
