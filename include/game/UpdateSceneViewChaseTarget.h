#ifndef GAME_UPDATESCENEVIEWCHASETARGET_H
#define GAME_UPDATESCENEVIEWCHASETARGET_H

#include <dolphin/types.h>
#include "game/Scene.h"

/* Camera mode 4: the look target eases toward the followed actor. */
void UpdateSceneViewChaseTarget(SceneView *view, f32 dt);

#endif
