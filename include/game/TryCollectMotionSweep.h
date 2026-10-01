#ifndef _GAME_TRYCOLLECTMOTIONSWEEP
#define _GAME_TRYCOLLECTMOTIONSWEEP

#include <dolphin/types.h>
#include "game/MotionSweep.h"
#include "game/fn_80040FEC.h"
#include "game/fn_8003ED64.h"

/* Offers the sweep's state to fn_80040FEC; when it accepts, collects the
 * sweep's contacts and clears unk7E. Returns whether it was accepted. */
static inline s32 TryCollectMotionSweep(MotionSweep *sweep) {
    if (fn_80040FEC(sweep, sweep->state, 0) != 0) {
        fn_8003ED64(sweep);
        sweep->unk7E = 0;
        return 1;
    }
    return 0;
}

#endif
