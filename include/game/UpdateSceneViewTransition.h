#ifndef GAME_UPDATESCENEVIEWTRANSITION_H
#define GAME_UPDATESCENEVIEWTRANSITION_H

#include <dolphin/types.h>
#include "game/Scene.h"

/* Camera mode 14: blends the view's eye and orientation from where it started
 * to where it is going over the transition's duration, then goes back to
 * status 0. */
void UpdateSceneViewTransition(SceneView *view, f32 dt);

#endif
