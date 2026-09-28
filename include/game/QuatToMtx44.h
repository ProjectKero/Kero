#ifndef _GAME_QUATTOMTX44
#define _GAME_QUATTOMTX44

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Converts a unit quaternion (x,y,z,w) into a 4x4 pure-rotation matrix -
 * see game/QuatToMtx44.c for the real formula. */
void QuatToMtx44(Mtx44 dst, f32 *quat);

/* dst = the rotation by axisAngle[3] radians about the unit axis
 * axisAngle[0..2]. */
Quaternion *AxisAngleToQuat(Quaternion *dst, f32 *axisAngle);

#endif
