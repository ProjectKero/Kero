#ifndef GAME_STARTCAMERABLENDBETWEENEYES_H
#define GAME_STARTCAMERABLENDBETWEENEYES_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

void StartCameraBlendBetweenEyes(SceneView *view, Actor *from, Actor *target, f32 nearDistance, f32 farDistance, f32 duration);

#endif
