#ifndef _GAME_APPLYCHAMPIONAIMINPUT
#define _GAME_APPLYCHAMPIONAIMINPUT

#include <dolphin/types.h>

struct LevelData;
#include "game/GameSystem.h"
#include "game/Scene.h"

void ApplyChampionAimInput(struct LevelData *level, SceneView *view, PadSlot *pad, f32 dt);

#endif
