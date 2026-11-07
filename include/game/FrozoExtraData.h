#ifndef GAME_FROZOEXTRADATA_H
#define GAME_FROZOEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

struct Actor;

/* FrozoExtraData.state: Frozo plays idle animations until a frog stands within reach, grabs it,
 * swings it and lets it go. */
typedef enum FrozoState {
    FROZO_STATE_IDLE = 0,             /* waits for a standing frog; with no player, starts an idle animation after 8 seconds */
    FROZO_STATE_RESET = 1,            /* back to FROZO_ANIM_STAND with the model solid, then IDLE */
    FROZO_STATE_GRAB_ANIM = 2,        /* the grab animation plays; at its end FROZO_EVENT_SWING */
    FROZO_STATE_SWING = 3,            /* TickFrozoSwing */
    FROZO_STATE_WAIT_PLAYER_GONE = 4, /* then RESET */
    FROZO_STATE_IDLE_ANIM = 5         /* a randomly picked idle animation plays; at its end back to IDLE */
} FrozoState;

/* The message a frozo passes its model's event script (StartKeroEvent's last argument). */
typedef enum FrozoEvent {
    FROZO_EVENT_GRAB = 1,       /* it grabs the standing frog */
    FROZO_EVENT_SWING = 2,      /* the grab animation is over: the swing starts */
    FROZO_EVENT_SWING_1000 = 3, /* swing animation frame 1000 */
    FROZO_EVENT_SWING_2000 = 4, /* swing animation frame 2000 */
    FROZO_EVENT_SWING_3000 = 5, /* swing animation frame 3000: the frog is let go (with the release sound) */
    FROZO_EVENT_THROWN = 7      /* the frog has been thrown */
} FrozoEvent;

/* Actor.extraData of ACTOR_CODE_FROZO (SpawnFrozo, ticked by TickFrozo). */
typedef struct FrozoExtraData {
    AnimBlendState anim;
/* FrozoExtraData.swingEvents */
#define FROZO_SWING_EVENT_1000 1  /* the swing event at animTime 1000 has fired */
#define FROZO_SWING_EVENT_2000 2  /* ... at 2000 */
#define FROZO_SWING_EVENT_3000 4  /* ... at 3000 */

    struct Actor *target;   /* 0x1C: the frog it has grabbed, NULL once it is thrown */
    f32 timer;              /* 0x20: seconds in the current state */
    u8 state;               /* 0x24: a FrozoState */
    u16 swingEvents;        /* 0x26: bits 1/2/4 set once the swing's events at animTime
                             * 1000/2000/3000 have fired */
    struct Actor *bonusBubbles[10]; /* 0x28: unused feature: bubbles that the
                                     * swing pops at animTime 3000. Only AddFrozoBonusBubble fills
                                     * it and no course script calls that, so it is empty in the
                                     * shipped game; Frozo scores by timing grade instead */
    struct Actor *model;    /* 0x50: the actor whose model swings the club */
    Vec grabPoint;          /* 0x54: two units in front of the model; a frog walking within
                             * 7.5 of it is grabbed */
} FrozoExtraData; /* size 0x60 */

#endif
