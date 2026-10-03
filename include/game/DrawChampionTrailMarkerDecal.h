#ifndef _GAME_DRAWCHAMPIONTRAILMARKERDECAL
#define _GAME_DRAWCHAMPIONTRAILMARKERDECAL

#include <dolphin/types.h>

#include <dolphin/mtx.h>
#include "game/IndexedElementArray.h"

void DrawChampionTrailMarkerDecal(IndexedElementArray *trail, Vec *from, Vec *landing, Vec *normal, s32 packed, f32 scale);

#endif
