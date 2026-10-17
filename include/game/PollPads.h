#ifndef GAME_POLLPADS_H
#define GAME_POLLPADS_H

#include <dolphin/types.h>
#include "game/GameSystem.h"

/* Reads all four pads for one simulated tick: pad 0 is polled again only after the first tick, since
 * the frame already read it into g_padStatus. */
static inline void PollPads(PadSlot *pads[4], s32 tick) {
    if (tick > 0) {
        pads[0] = GetPadState(0);
    } else {
        pads[0] = g_padStatus;
    }
    pads[1] = GetPadState(1);
    pads[2] = GetPadState(2);
    pads[3] = GetPadState(3);
}

#endif
