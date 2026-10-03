#ifndef _GAME_APPLYSTROKEPLAYAIMINPUT
#define _GAME_APPLYSTROKEPLAYAIMINPUT

#include <dolphin/types.h>

struct LevelData;
#include "game/GameSystem.h"
#include "game/Scene.h"

void ApplyStrokePlayAimInput(struct LevelData *level, SceneView *view, PadSlot *pad, f32 dt);

#endif
