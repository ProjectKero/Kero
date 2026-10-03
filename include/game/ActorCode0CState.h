#ifndef GAME_ACTORCODE0CSTATE_H
#define GAME_ACTORCODE0CSTATE_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* The state block at Actor.extraData+0x1C of ACTOR_CODE_0C. Only the fields
 * SpawnPieceBurst and TickPieceBurstWait touch are named. */
typedef struct ActorCode0CState {
    u8 state;         /* 0x00: the sub-state TickActorCode0C runs */
    u8 field01;       /* 0x01: TickActorCode0C does nothing while it is set */
    u8 field02;       /* 0x02: the CompareConfigStateWords result sub-state 5 waits on */
    u8 field03;       /* 0x03: set by the player's approach, cleared every tick */
    u8 counter;       /* 0x04 */
    u8 field05;       /* 0x05: the player is held, to be launched */
    u8 pad06[2];
    Actor *target;    /* 0x08: the actor the sub-states act on */
    Actor *sfxEmitter; /* 0x0C */
    s32 eventIndex;   /* 0x10: the event the sub-states start */
    s32 burstValue;   /* 0x14: handed to the burst it spawns */
    u8 pad18[0x20 - 0x18];
    f32 launchSpeed;  /* 0x20: ResetWalkerForLaunch's arguments for the release */
    f32 launchLift;   /* 0x24 */
    Vec home;         /* 0x28: where the target is put back */
    f32 timer;        /* 0x34: seconds left in sub-state 12 */
} ActorCode0CState;

typedef struct ActorCode0CExtraData {
    u8 pad00[0x1C];
    ActorCode0CState state; /* 0x1C */
} ActorCode0CExtraData;

#endif
