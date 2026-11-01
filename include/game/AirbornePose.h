#ifndef GAME_AIRBORNEPOSE_H
#define GAME_AIRBORNEPOSE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"

/* Whether `actor` is a live actor in one of the airborne poses 9 to 0x15. */
static inline s32 IsInAirbornePose(Actor *actor) {
    s32 result;

    if (actor != NULL) {
        RenderSlotExtraData *extra = actor->extraData;

        result = 0;
        if ((s32) extra->pose >= MOVEMENT_POSE_LAUNCH_LOCKED && (s32) extra->pose <= MOVEMENT_POSE_SWING_HOP_RISE) {
            result = 1;
        }
    } else {
        result = 0;
    }
    return result;
}

#endif
