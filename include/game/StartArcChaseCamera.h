#ifndef GAME_STARTARCCHASECAMERA
#define GAME_STARTARCCHASECAMERA

#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/MotionSweep.h"

/* Puts `view`, the scene view ActivateSceneView just returned, on the chase
 * of the arc in `sweep`, the shot record at ctx+0x300; `keepEye` leaves the
 * eye goal where it is. */
void StartArcChaseCamera(SceneView *view, MotionSweep *sweep, s32 keepEye);

#endif
