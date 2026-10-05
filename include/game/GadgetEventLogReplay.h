#ifndef GAME_GADGETEVENTLOGREPLAY_H
#define GAME_GADGETEVENTLOGREPLAY_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/BubbleGhostExtraData.h"
#include "game/AppendMotionFrame.h"
#include "game/ReleaseActorPoolNode.h"

/* Plays back the entries of one of the timed event logs onto the actor that
 * records them (the gadget's child). */
static inline void ReplayTimedEventLog(BubbleGhostExtraData *extra, Actor **ids, f32 *values, u8 *count) {
    s32 i;

    ResetMotionPlayback(extra->child);
    for (i = 0; i < *count; i++) {
        AppendMotionFrame(extra->child, ids[i]->param2, values[i], 0);
    }
}

#endif
