#ifndef GAME_METEORSMOKEEXTRADATA_H
#define GAME_METEORSMOKEEXTRADATA_H

#include <dolphin/types.h>
#include "game/AnimBlendState.h"

struct Actor;

/* Actor.extraData of the Meteor Smoke (code 0x3F), the grey smoke shell of a
 * Meteor Crater explosion: LinkAlphaFollower ties it to the explosion, and
 * ApplyOwnerAlphaToDrawList draws it with the explosion's fade. */
typedef struct MeteorSmokeExtraData {
    AnimBlendState anim;
    struct Actor *owner;   /* 0x1C */
} MeteorSmokeExtraData;

#endif
