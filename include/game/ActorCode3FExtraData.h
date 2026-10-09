#ifndef GAME_ACTORCODE3FEXTRADATA_H
#define GAME_ACTORCODE3FEXTRADATA_H

#include <dolphin/types.h>
#include "game/AnimBlendState.h"

struct Actor;

/* Actor.extraData of code 0x3F, an alpha follower (LinkAlphaFollower): drawn
 * with its owner's fade by ApplyOwnerAlphaToDrawList. */
typedef struct ActorCode3FExtraData {
    AnimBlendState anim;
    struct Actor *owner;   /* 0x1C */
} ActorCode3FExtraData;

#endif
