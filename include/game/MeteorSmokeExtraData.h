#ifndef GAME_METEORSMOKEEXTRADATA_H
#define GAME_METEORSMOKEEXTRADATA_H

#include "game/AnimBlendState.h"

struct Actor;

/* Actor.extraData of the Meteor Smoke (ACTOR_CODE_METEOR_SMOKE), the grey smoke shell of a
 * Meteor Crater explosion: LinkAlphaFollower ties it to the explosion, and
 * ApplyOwnerAlphaToDrawList draws it with the explosion's fade. */
typedef struct MeteorSmokeExtraData {
    AnimBlendState anim;
    struct Actor *owner;   /* 0x1C */
} MeteorSmokeExtraData;

#endif
