#ifndef GAME_AIRBORNEPOSE_H
#define GAME_AIRBORNEPOSE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ModelExtraData.h"

/* Whether `actor` is a live actor in one of the airborne poses MOVEMENT_POSE_LAUNCH_LOCKED to MOVEMENT_POSE_HOP_OUT_RISE. */
static inline s32 IsInAirbornePose(Actor *actor) {
    s32 result;

    if (actor != NULL) {
        ModelExtraData *extra = actor->extraData;

        result = 0;
        if ((s32) extra->pose >= MOVEMENT_POSE_LAUNCH_LOCKED && (s32) extra->pose <= MOVEMENT_POSE_HOP_OUT_RISE) {
            result = 1;
        }
    } else {
        result = 0;
    }
    return result;
}

#endif
