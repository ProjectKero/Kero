#ifndef GAME_HANDOVERSCENEVIEW_H
#define GAME_HANDOVERSCENEVIEW_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

SceneView *HandOverSceneView(Scene *scene, Actor *actor, s32 index, s32 copyCamera);

#endif
