#ifndef _GAME_ACTORGROUNDFRAME
#define _GAME_ACTORGROUNDFRAME

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/PsVec.h"
#include "game/Vec3NormalizeH.h"
#include "game/SharedConstants.h"


/* The movement states keep the actor's orientation basis in actor->rot:
 * rot[1] is the ground normal (up), rot[2] the facing direction, and
 * rot[0] = rot[1] x rot[2] the side axis. These two helpers re-seat that
 * basis on a new ground normal; each is retail's shared inlined sequence. */

/* The normal comes from a ground node's plane: the side axis is node x
 * facing (falling back to node x old normal when that degenerates), and
 * facing is rebuilt as side x node. */
static inline void SeatActorOnGroundNode(Actor *actor, Vec *normal) {
    CrossVec(normal, &actor->rot[2], &actor->rot[0]);
    if (NormalizeVec3(&actor->rot[0]) < lbl_8029CB08) {
        CrossVec(normal, &actor->rot[1], &actor->rot[0]);
        NormalizeVec3(&actor->rot[0]);
    }
    CrossVec(&actor->rot[0], normal, &actor->rot[2]);
    NormalizeVec3(&actor->rot[2]);
    actor->rot[1] = *normal;
}

/* The normal is copied from the cached ground record's own basis (its
 * rot[1]); the side axis is then rebuilt from the new normal (falling back
 * to normal x normal when that degenerates), and facing from side x normal. */
static inline void SeatActorOnCachedGround(Actor *actor, Actor *cached) {
    actor->rot[1] = cached->rot[1];
    CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
    if (NormalizeVec3(&actor->rot[0]) < lbl_8029CB08) {
        CrossVec(&actor->rot[1], &actor->rot[1], &actor->rot[0]);
        NormalizeVec3(&actor->rot[0]);
    }
    CrossVec(&actor->rot[0], &actor->rot[1], &actor->rot[2]);
    NormalizeVec3(&actor->rot[2]);
}

#endif
