#ifndef GAME_UPDATESCENEVIEWFACINGUP_H
#define GAME_UPDATESCENEVIEWFACINGUP_H

#include <dolphin/types.h>
#include "game/Scene.h"

/* Camera mode 7: eye offset from the followed actor along `sideAxis`,
 * looking at the actor with a horizontal up vector. */
void UpdateSceneViewFacingUp(SceneView *view, f32 dt);

#endif
