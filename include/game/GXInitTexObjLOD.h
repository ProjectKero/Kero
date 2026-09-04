#ifndef _GAME_GXINITTEXOBJLOD
#define _GAME_GXINITTEXOBJLOD

#include <dolphin/types.h>

void GXInitTexObjLOD(void *texObj, u8 minFilt, u8 magFilt, u8 minLod, u8 maxLod, u8 lodBias, f32 biasClamp, f32 edgeLod, f32 maxAniso);

#endif
