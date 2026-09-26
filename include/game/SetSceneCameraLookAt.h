#ifndef _GAME_SETSCENECAMERALOOKAT
#define _GAME_SETSCENECAMERALOOKAT

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Scene.h"

BOOL SetSceneCameraLookAt(SceneCamera *camera, Vec *eye, Vec *target, Vec *up);

#endif
