#ifndef GAME_ACTORCODE3DEXTRADATA_H
#define GAME_ACTORCODE3DEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Actor.h"

/* Actor.extraData of code 0x3D: a coloured glow that fades in, holds and
 * fades out round the child of the actor it follows. Only the fields
 * TickActorCode3D uses are named. */
typedef struct ActorCode3DExtraData {
    u8 pad00[0x1C];
    f32 spinA;      /* 0x1C: radians, turns at 30 degrees a second */
    f32 spinB;      /* 0x20: radians, turns at 45 degrees a second */
    u8 state;       /* 0x24: 0 fades in, 1 holds, 2 fades out, 3 is over */
    u8 unk25;       /* 0x25: cleared every tick */
    u8 pad26[2];
    struct ActorSwitchExtraData *owner; /* 0x28: the switch; the glow sits on its partA */
    u8 pad2C[3];
    u8 maxAlpha;    /* 0x2F: the alpha at full strength */
    GXColor colorA; /* 0x30 */
    GXColor colorB; /* 0x34 */
    f32 timer;      /* 0x38: seconds in the current state */
} ActorCode3DExtraData;

#endif
