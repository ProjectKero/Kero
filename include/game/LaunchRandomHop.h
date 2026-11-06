#ifndef _GAME_LAUNCHRANDOMHOP
#define _GAME_LAUNCHRANDOMHOP

#include <dolphin/types.h>
#include "game/ProjectileSweep.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/TryCollectMotionSweep.h"
#include "game/ModelExtraData.h"
#include "game/Actor.h"
#include "game/MotionSweep.h"

/* Aims the frog's motion sweep from its position along moveDir at `angle`,
 * with the speed that carries it `radius` away; nonzero when the sweep found
 * a landing. */
static inline s32 LaunchSweepAlongMoveDir(Actor *actor, ModelExtraData *obj, f32 radius, f32 angle) {
    MotionSweep *marker = obj->sweep;

    marker->angle = angle;
    marker->speed = CalcProjectileSpeed(radius, angle, obj->scale);
    marker->anchor = obj->moveDir;
    marker->origin = actor->pos;
    marker->sideAccel = 0.0f;
    return TryCollectMotionSweep(marker);
}

/* Hops the frog along moveDir at `angle`, a random distance in
 * [base, base + spread) away, and switches to MOVEMENT_POSE_LAUNCH when the
 * hop finds a landing. Returns whether it did. */
static inline s32 LaunchRandomHop(Actor *actor, ModelExtraData *obj, f32 angle, f32 spread, f32 base) {
    if (LaunchSweepAlongMoveDir(actor, obj, spread * MTRandomFloat() + base, angle)) {
        SetMovementPose(actor, MOVEMENT_POSE_LAUNCH);
        return 1;
    }
    return 0;
}

#endif
