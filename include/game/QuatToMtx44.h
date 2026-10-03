#ifndef _GAME_QUATTOMTX44
#define _GAME_QUATTOMTX44

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Converts a unit quaternion (x,y,z,w) into a 4x4 pure-rotation matrix -
 * see game/QuatToMtx44.c for the real formula. */
void QuatToMtx44(Mtx44 dst, Quaternion *quat);

/* A rotation as a unit axis and an angle in radians about it. */
typedef struct AxisAngle {
    Vec axis;
    f32 angle;
} AxisAngle;

/* An AxisAngle the game keeps 16-byte aligned. */
typedef AxisAngle AlignedAxisAngle __attribute__((aligned(16)));

/* dst = the rotation `axisAngle` describes. */
Quaternion *AxisAngleToQuat(Quaternion *dst, AxisAngle *axisAngle);

#endif
