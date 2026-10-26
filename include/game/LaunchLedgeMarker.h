#ifndef _GAME_LAUNCHLEDGEMARKER
#define _GAME_LAUNCHLEDGEMARKER

#include <dolphin/types.h>
#include "game/ProjectileSweep.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/SharedConstants.h"
#include "game/TryCollectMotionSweep.h"
#include "game/ActorMovement.h"
#include "game/RenderSlotExtraData.h"
#include "game/Actor.h"

/* Launches the actor's trail marker along obj's direction (moveDir) from the
 * actor's position, its speed from a random factor in [base, base + spread)
 * and its lifetime `range`; returns whether the marker was accepted and the
 * event fired. */
static inline s32 LaunchLedgeMarker(Actor *actor, RenderSlotExtraData *obj, f32 range, f32 spread, f32 base) {
    MotionSweep *marker;
    f32 speed = spread * MTRandomFloat() + base;

    marker = obj->sweep;
    marker->angle = range;
    marker->speed = CalcProjectileSpeed(speed, range, obj->scale);
    marker->anchor = obj->moveDir;
    marker->origin = actor->pos;
    marker->sideAccel = 0.0f;

    if (TryCollectMotionSweep(marker)) {
        SetMovementPose(actor, 0xA);
        return 1;
    }
    return 0;
}

#endif
