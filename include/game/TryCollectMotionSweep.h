#ifndef _GAME_TRYCOLLECTMOTIONSWEEP
#define _GAME_TRYCOLLECTMOTIONSWEEP

#include <dolphin/types.h>
#include "game/MotionSweep.h"
#include "game/ProjectileSweep.h"

/* Offers the sweep's state to SimulateProjectileLanding; when it accepts, collects the
 * sweep's contacts and clears pathCursor. Returns whether it was accepted. */
static inline s32 TryCollectMotionSweep(MotionSweep *sweep) {
    if (SimulateProjectileLanding(sweep, &sweep->landing, 0) != 0) {
        CollectSweepHits(sweep);
        sweep->pathCursor = 0;
        return 1;
    }
    return 0;
}

#endif
