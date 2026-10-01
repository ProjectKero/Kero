#ifndef GAME_SIMULATEPROJECTILELANDING_H
#define GAME_SIMULATEPROJECTILELANDING_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/MotionSweep.h"

/* Marches the arc of `sweep` (launched from its origin along its heading) in
 * fine fixed steps, recording each point in `sweep->path`, until it comes down
 * on the ground or falls below the world; `useExtraAccel` adds the sweep's
 * extraAccel to the pull (unless the level is in mode 0x10). On landing it
 * fills in `landing` (where it came down), `sweep->landingNormal`,
 * `sweep->landed` and `sweep->pathCount`, and returns 1; 0 if it never
 * landed. */
s32 SimulateProjectileLanding(MotionSweep *sweep, Vec *landing, BOOL useExtraAccel);

#endif
