#ifndef GAME_QUATMATH_H
#define GAME_QUATMATH_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

void QuatMultiply(Quaternion *dst, Quaternion *a, Quaternion *b);
void NormalizeQuat(Quaternion *dst, Quaternion *src);
void Mtx33ToQuat(Quaternion *dst, Mtx33 m);
void Mtx44ToQuat(Quaternion *dst, Mtx44 m);
void QuatToMtx33(Mtx33 dst, Quaternion *q);

#endif
