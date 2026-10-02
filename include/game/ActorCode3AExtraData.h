#ifndef GAME_ACTORCODE3AEXTRADATA_H
#define GAME_ACTORCODE3AEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* The extra data of a code 0x3A actor, a gadget that takes hold of the actor
 * that touches it. Only the fields HitActorCode3A uses are named. */
typedef struct ActorCode3AExtraData {
    u8 pad00[0x1C];
    Actor *held;            /* 0x1C: the actor it holds */
    f32 timer;              /* 0x20: seconds in the current state */
    f32 unk24;              /* 0x24 */
    u8 state;               /* 0x28: 0 idle, 1 holding */
    u8 pad29[0x3C - 0x29];
    Vec gadgetBasis[3];     /* 0x3C: the gadget's own basis when it took hold */
    u8 pad60[0x78 - 0x60];
    Vec offset;             /* 0x78: where the held actor is from the gadget */
    Vec heldBasis[3];       /* 0x84: the held actor's basis once turned level */
} ActorCode3AExtraData;

#endif
