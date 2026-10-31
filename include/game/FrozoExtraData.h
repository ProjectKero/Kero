#ifndef GAME_FROZOEXTRADATA_H
#define GAME_FROZOEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

struct Actor;

/* Actor.extraData of ACTOR_CODE_FROZO (SpawnFrozo, ticked by TickFrozo). */
typedef struct FrozoExtraData {
    AnimBlendState anim;
/* FrozoExtraData.swingEvents */
#define FROZO_SWING_EVENT_1000 1  /* the swing event at animTime 1000 has fired */
#define FROZO_SWING_EVENT_2000 2  /* ... at 2000 */
#define FROZO_SWING_EVENT_3000 4  /* ... at 3000 */

    struct Actor *target;   /* 0x1C: the frog it has grabbed, NULL once it is thrown */
    f32 timer;              /* 0x20: seconds in the current state */
    u8 state;               /* 0x24: TickFrozo's state, 0-5 */
    u16 swingEvents;        /* 0x26: bits 1/2/4 set once the swing's events at animTime
                             * 1000/2000/3000 have fired */
    struct Actor *bonusBubbles[10]; /* 0x28: hit when the swing lands (AddFrozoBonusBubble) */
    struct Actor *model;    /* 0x50: the actor whose model swings the club */
    Vec grabPoint;          /* 0x54: two units in front of the model; a frog walking within
                             * 7.5 of it is grabbed */
} FrozoExtraData; /* size 0x60 */

#endif
