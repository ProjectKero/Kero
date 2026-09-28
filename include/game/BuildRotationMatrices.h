#ifndef _GAME_BUILDROTATIONMATRICES
#define _GAME_BUILDROTATIONMATRICES

#include <dolphin/types.h>
#include <dolphin/mtx.h>

void *RotZToMtx44(Mtx44 dst, f32 angle);
void *RotYToMtx44(Mtx44 dst, f32 angle);
void *RotXToMtx44(Mtx44 dst, f32 angle);
void *RotXYToMtx44(Mtx44 dst, f32 xAngle, f32 yAngle);
void *RotZXYToMtx44(Mtx44 dst, f32 xAngle, f32 yAngle, f32 zAngle);
void *RotYXZToMtx44(Mtx44 dst, f32 xAngle, f32 yAngle, f32 zAngle);

Mtx44Ptr AxisAngleToMtx44(Mtx44 dst, Vec *axis, f32 angle);
void InverseAffineMtx44(Mtx44 dst, Mtx44 src);

#endif
