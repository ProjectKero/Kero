#ifndef GAME_GADGETEVENTLOGREPLAY_H
#define GAME_GADGETEVENTLOGREPLAY_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/BubbleGhostExtraData.h"
#include "game/ActorAlloc.h"

/* Plays back the entries of one of the timed event logs onto the actor that
 * records them (the gadget's child). */
static inline void ReplayTimedEventLog(BubbleGhostExtraData *extra, Actor **ids, f32 *values, u8 *count) {
    s32 i;

    ResetAnimationPlayback(extra->child);
    for (i = 0; i < *count; i++) {
        AppendAnimationFrame(extra->child, ids[i]->shapeIndex, values[i], 0);
    }
}

#endif
