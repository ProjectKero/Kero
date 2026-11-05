#ifndef GAME_QUAT_H
#define GAME_QUAT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Converts a unit quaternion (x,y,z,w) into a 4x4 pure-rotation matrix -
 * see QuatToMtx44 (game/Quat.c) for the real formula. */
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

void NormalizeQuat(Quaternion *dst, Quaternion *src);

/* exp of the pure quaternion (q.x, q.y, q.z, 0): a unit quaternion. */
Quaternion *QuatExp(Quaternion *dst, Quaternion *q);
/* log of a unit quaternion: a pure quaternion (its w is 0). */
Quaternion *QuatLog(Quaternion *dst, Quaternion *q);

Quaternion *QuatInvert(Quaternion *q);

void QuatMultiply(Quaternion *dst, Quaternion *a, Quaternion *b);

void Mtx33ToQuat(Quaternion *dst, Mtx33 m);

void Mtx44ToQuat(Quaternion *dst, Mtx44 m);

void QuatToMtx33(Mtx33 dst, Quaternion *q);

/* Spherical linear interpolation between two quaternions (x,y,z,w each).
 * Result is written to `outQuat` (also returned - see QuatSlerp (game/Quat.c)). */
Quaternion *QuatSlerp(Quaternion *outQuat, Quaternion *fromQuat, Quaternion *toQuat, f32 ratio);

#endif
