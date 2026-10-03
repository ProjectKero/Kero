#ifndef GAME_ACTORCODE1DEXTRADATA_H
#define GAME_ACTORCODE1DEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorEventRecord.h"

struct Actor;

/* Actor.extraData of a code 0x1D actor (InitActorCode1D): it takes hold of the
 * level's player when the player is close, swells and flashes, then lets it
 * go launched. */
typedef struct ActorCode1DExtraData {
    u8 pad00[0x1C];
    struct Actor *target;   /* 0x1C: the player it has hold of */
    u8 state;               /* 0x20: see TickActorCode1D */
    u8 tevColor;            /* 0x21: how much the actor's TEV color 0 is lit (SetActorExtraDataByteAsTevColor0) */
    u16 flags;              /* 0x22: bit 1 holding, bit 2 can take hold, 8, 0x10 and 0x20 the swell's events have run */
    f32 timer;              /* 0x24: seconds in the current state */
    struct Actor *linked;   /* 0x28: another actor that is shown and hidden with it, or NULL */
    ActorEventRecord *event; /* 0x2C: the event it is waiting for, or NULL */
    Vec baseScale;          /* 0x30: its scale at rest */
    u8 pad3C[2];
    u8 unk3E;               /* 0x3E: cleared every tick */
    u8 pad3F;
    f32 launchSpeed;        /* 0x40: the speed the player is let go at */
} ActorCode1DExtraData;

#endif
