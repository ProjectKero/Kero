#ifndef _GAME_QUATSLERP
#define _GAME_QUATSLERP

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Spherical linear interpolation between two quaternions (x,y,z,w each).
 * Result is written to `outQuat` (also returned - see game/QuatSlerp.c). */
Quaternion *QuatSlerp(Quaternion *outQuat, Quaternion *fromQuat, Quaternion *toQuat, f32 ratio);

#endif
