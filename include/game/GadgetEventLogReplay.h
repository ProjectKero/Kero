#ifndef GAME_GADGETEVENTLOGREPLAY_H
#define GAME_GADGETEVENTLOGREPLAY_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode32ExtraData.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/ReleaseActorPoolNode.h"

/* Plays back the entries of one of the timed event logs onto the actor that
 * records them (the gadget's child). */
static inline void ReplayTimedEventLog(ActorCode32ExtraData *extra, Actor **ids, f32 *values, u8 *count) {
    s32 i;

    fn_8002F588(extra->child);
    for (i = 0; i < *count; i++) {
        AppendActorHistoryEntry(extra->child, ids[i]->param2, 0, values[i]);
    }
}

#endif
