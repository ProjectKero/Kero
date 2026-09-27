#ifndef _GAME_BUILDROTATIONMATRICES
#define _GAME_BUILDROTATIONMATRICES

#include <dolphin/types.h>
#include <dolphin/mtx.h>

void *fn_80142080(Mtx44 dst, f32 farg0);
void *fn_801420F8(Mtx44 dst, f32 farg0);
void *fn_80142170(Mtx44 dst, f32 farg0);
void *fn_801421E8(Mtx44 dst, f32 angle1, f32 angle2, f32 angle3);
void *fn_80142330(Mtx44 dst, f32 angle1, f32 angle2, f32 angle3);

Mtx44Ptr AxisAngleToMtx44(Mtx44 dst, f32 *axis, f32 angle);
void fn_8014257C(Mtx44 dst, Mtx44 src);

#endif
