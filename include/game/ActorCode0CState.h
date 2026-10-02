#ifndef GAME_ACTORCODE0CSTATE_H
#define GAME_ACTORCODE0CSTATE_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* The state block at Actor.extraData+0x1C of ACTOR_CODE_0C. Only the fields
 * SpawnPieceBurst and TickPieceBurstWait touch are named. */
typedef struct ActorCode0CState {
    u8 state;         /* 0x00: the sub-state TickActorCode0C runs */
    u8 pad01[7];
    Actor *target;    /* 0x08: the actor the sub-states act on */
    u8 pad0C[4];
    s32 eventIndex;   /* 0x10: the event the sub-states start */
    s32 burstValue;   /* 0x14: handed to the burst it spawns */
    u8 pad18[0x34 - 0x18];
    f32 timer;        /* 0x34: seconds left in sub-state 12 */
} ActorCode0CState;

#endif
