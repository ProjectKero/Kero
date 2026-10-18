#ifndef GAME_TARGETZONESETS_H
#define GAME_TARGETZONESETS_H

#include <dolphin/types.h>

void AddTargetBox(s32 table, s32 index, f32 halfX, f32 halfZ);
void AddTargetRingRadius1(s32 unused, f32 radius);
void AddTargetRingRadius0(s32 unused, f32 radius);

#endif
