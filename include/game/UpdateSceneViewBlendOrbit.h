#ifndef GAME_UPDATESCENEVIEWBLENDORBIT_H
#define GAME_UPDATESCENEVIEWBLENDORBIT_H

#include <dolphin/types.h>
#include "game/Scene.h"

/* Camera mode 15: an orbit camera around a point that moves between two
 * points over a fixed time. */
void UpdateSceneViewBlendOrbit(SceneView *view, f32 dt);

#endif
