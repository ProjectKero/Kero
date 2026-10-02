#ifndef GAME_ACTORCODE2DEXTRADATA_H
#define GAME_ACTORCODE2DEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorEventRecord.h"

/* The extra data of a code 0x2D actor: waits for the player to come within
 * `radius` of `center`, takes hold of it, draws `marker` to `from` and lets
 * the player go with a launch. Only the fields TickActorCode2D uses are named. */
typedef struct ActorCode2DExtraData {
    u8 pad00[0x1C];
    Actor *held;             /* 0x1C: the player it has taken hold of */
    u8 state;                /* 0x20: 0 waiting, 1 pulling in, 2 holding, 3 and 4 reset */
    u8 pad21;
    u16 flags;               /* 0x22: bit 0 holding, bit 1 launching, bits 2-4 the events already run */
    Actor *marker;           /* 0x24: shown while the player is let go */
    Actor *center;           /* 0x28: the actor the player has to come to */
    f32 radius;              /* 0x2C */
    f32 timer;               /* 0x30: seconds in the current state */
    s16 launchAngle;         /* 0x34: degrees, -1 for straight on */
    u8 pad36[2];
    f32 launchSpeed;         /* 0x38 */
    Vec from;                /* 0x3C: where the marker starts when it is drawn in */
    ActorEventRecord *event; /* 0x48: the record StartActorEvent bound */
} ActorCode2DExtraData;

#endif
