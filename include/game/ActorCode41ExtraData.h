#ifndef GAME_ACTORCODE41EXTRADATA_H
#define GAME_ACTORCODE41EXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorEventRecord.h"

/* The extra data of a code 0x41 actor: a pad that takes hold of the player and
 * hands it to `catcher`. Only the fields this unit uses are named. */
typedef struct ActorCode41ExtraData {
    u8 pad00[0x1C];
    Actor *held;             /* 0x1C: the player it has taken hold of */
    u8 state;                /* 0x20: 0 waiting, 1 waiting for the event, 2 handing over, 3 waiting for the player to go, 4 reset */
    u8 param;                /* 0x21: InitActorCode41's `param`; the tick doesn't read it */
    u8 pad22[2];
    ActorEventRecord *event; /* 0x24: the record StartActorEvent bound */
    Actor *catcher;          /* 0x28: the actor the player is handed to, or NULL */
    f32 timer;               /* 0x2C: seconds in state 2 */
} ActorCode41ExtraData;

#endif
