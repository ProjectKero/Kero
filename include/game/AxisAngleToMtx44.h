#ifndef _GAME_AXISANGLETOMTX44
#define _GAME_AXISANGLETOMTX44

#include <dolphin/types.h>
#include <dolphin/mtx.h>

void AxisAngleToMtx44(Mtx44 dst, f32 *src, f32 angle);

void fn_8014257C(Mtx44 dst, Mtx44 src);

#endif
