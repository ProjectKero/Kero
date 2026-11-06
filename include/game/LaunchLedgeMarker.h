#ifndef _GAME_LAUNCHLEDGEMARKER
#define _GAME_LAUNCHLEDGEMARKER

#include <dolphin/types.h>
#include "game/ProjectileSweep.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/TryCollectMotionSweep.h"
#include "game/ModelExtraData.h"
#include "game/Actor.h"
#include "game/MotionSweep.h"

/* Launches the walker's motion sweep at `angle` over `radius`; nonzero when
 * the sweep found a landing. */
static inline s32 LaunchHopOutSweep(Actor *actor, ModelExtraData *obj, f32 radius, f32 angle) {
    MotionSweep *marker = obj->sweep;

    marker->angle = angle;
    marker->speed = CalcProjectileSpeed(radius, angle, obj->scale);
    marker->anchor = obj->moveDir;
    marker->origin = actor->pos;
    marker->sideAccel = 0.0f;
    return TryCollectMotionSweep(marker);
}

/* Launches the actor's trail marker along obj's direction (moveDir) from the
 * actor's position, its speed from a random factor in [base, base + spread)
 * and its lifetime `range`; returns whether the marker was accepted and the
 * event fired. */
static inline s32 LaunchLedgeMarker(Actor *actor, ModelExtraData *obj, f32 range, f32 spread, f32 base) {
    if (LaunchHopOutSweep(actor, obj, spread * MTRandomFloat() + base, range)) {
        SetMovementPose(actor, 0xA);
        return 1;
    }
    return 0;
}

#endif
