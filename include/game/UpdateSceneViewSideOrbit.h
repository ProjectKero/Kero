#ifndef GAME_UPDATESCENEVIEWSIDEORBIT_H
#define GAME_UPDATESCENEVIEWSIDEORBIT_H

#include <dolphin/types.h>
#include "game/Scene.h"

/* Camera mode 8: the eye sits off the followed actor along `sideAxis`,
 * turned into the actor's heading, looking at the actor. */
void UpdateSceneViewSideOrbit(SceneView *view, f32 dt);

#endif
