#ifndef GAME_APPLYATTRACTAIMINPUT_H
#define GAME_APPLYATTRACTAIMINPUT_H

#include <dolphin/types.h>

struct LevelData;
#include "game/GameSystem.h"
#include "game/Scene.h"

void ApplyAttractAimInput(struct LevelData *level, SceneView *view, PadSlot *pad, f32 dt);

#endif
