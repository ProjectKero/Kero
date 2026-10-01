#ifndef GAME_FINDPROJECTILEGROUNDHITS_H
#define GAME_FINDPROJECTILEGROUNDHITS_H

#include <dolphin/types.h>
#include "game/MotionSweep.h"

/* Marches the arc of `sweep` (launched from its origin along its heading) in
 * fixed steps, recording each point in `sweep->path`, and writes to
 * `hitSteps` the index of every step that ends on the ground, stopping at
 * the first once the arc has passed its apex. Returns how many steps hit the
 * ground, or minus that if the arc fell below the world first. `unused` is
 * not read. */
s32 FindProjectileGroundHits(MotionSweep *sweep, void *unused, u16 *hitSteps);

#endif
