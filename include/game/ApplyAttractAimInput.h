#ifndef _GAME_FN_80095534
#define _GAME_FN_80095534

#include <dolphin/types.h>

struct LevelData;
#include "game/GameSystem.h"
#include "game/Scene.h"

void ApplyAttractAimInput(struct LevelData *level, SceneView *view, PadSlot *pad, f32 dt);

#endif
