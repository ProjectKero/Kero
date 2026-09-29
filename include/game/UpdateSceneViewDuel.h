#ifndef GAME_UPDATESCENEVIEWDUEL_H
#define GAME_UPDATESCENEVIEWDUEL_H

#include <dolphin/types.h>
#include "game/Scene.h"

/* Camera mode 18: keeps the followed actor and a partner actor in frame. */
void UpdateSceneViewDuel(SceneView *view, f32 dt);

#endif
