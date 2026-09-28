#ifndef _GAME_BUILDROTATIONMATRICES
#define _GAME_BUILDROTATIONMATRICES

#include <dolphin/types.h>
#include <dolphin/mtx.h>

void *RotZToMtx44(Mtx44 dst, f32 angle);
void *RotYToMtx44(Mtx44 dst, f32 angle);
void *RotXToMtx44(Mtx44 dst, f32 angle);
void *RotXYToMtx44(Mtx44 dst, f32 xAngle, f32 yAngle);
void *fn_801421E8(Mtx44 dst, f32 angle1, f32 angle2, f32 angle3);
void *fn_80142330(Mtx44 dst, f32 angle1, f32 angle2, f32 angle3);

Mtx44Ptr AxisAngleToMtx44(Mtx44 dst, Vec *axis, f32 angle);
void InverseAffineMtx44(Mtx44 dst, Mtx44 src);

#endif
