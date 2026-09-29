#ifndef GAME_STARTSCENEVIEWDUEL_H
#define GAME_STARTSCENEVIEWDUEL_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

void StartSceneViewDuel(SceneView *view, Actor *target, Actor *partner, s32 keepView, f32 radius, f32 angle, f32 height, f32 lift, f32 blend);

#endif
