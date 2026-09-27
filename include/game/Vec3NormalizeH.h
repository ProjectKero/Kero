#ifndef _GAME_VEC3NORMALIZEH
#define _GAME_VEC3NORMALIZEH

#include <dolphin/types.h>

/* Scales the 3-float vector `v` to unit length (unless it is shorter than
 * 1e-7) and returns its original length. */
f32 NormalizeVec3(void *v);

#endif
