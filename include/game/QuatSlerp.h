#ifndef _GAME_QUATSLERP
#define _GAME_QUATSLERP

#include <dolphin/types.h>

/* Spherical linear interpolation between two quaternions (x,y,z,w each).
 * Result is written to `outQuat` (also returned - see game/QuatSlerp.c). */
f32 *QuatSlerp(f32 *outQuat, f32 *fromQuat, f32 *toQuat, f32 ratio);

#endif
