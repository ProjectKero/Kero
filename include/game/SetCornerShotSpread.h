#ifndef GAME_SETCORNERSHOTSPREAD_H
#define GAME_SETCORNERSHOTSPREAD_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Scene.h"

void SetCornerShotSpread(f32 value);
void SetCornerShotField4(f32 value);
void UpdateSceneViewIdle16(SceneView *view, f32 dt);
void SetSceneViewLookAt(SceneView *view, s32 unused1, s32 unused2, Vec *v1, Vec *v2);

#endif
