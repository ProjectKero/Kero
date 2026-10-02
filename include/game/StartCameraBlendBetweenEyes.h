#ifndef _GAME_FN_80083B50
#define _GAME_FN_80083B50

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

void StartCameraBlendBetweenEyes(SceneView *view, Actor *from, Actor *target, f32 nearDistance, f32 farDistance, f32 duration);

#endif
