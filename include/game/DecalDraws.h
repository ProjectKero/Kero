#ifndef GAME_DECALDRAWS_H
#define GAME_DECALDRAWS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/IndexedElementArray.h"
#include "game/CourseMeshNode.h"

void DrawCourseMeshDecal(CourseMeshDecal *decal);
void DrawChampionTrailMarkerDecal(IndexedElementArray *trail, Vec *from, Vec *landing, Vec *normal, s32 packed, f32 scale);

#endif
