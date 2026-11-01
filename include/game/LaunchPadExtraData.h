#ifndef GAME_LAUNCHPADEXTRADATA_H
#define GAME_LAUNCHPADEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/KeroVM.h"
#include "game/AnimBlendState.h"

/* LaunchPadExtraData.flags */
#define LAUNCH_PAD_FLAG_EVENT_1_RAN 1 /* the first state 2 event has run */
#define LAUNCH_PAD_FLAG_EVENT_2_RAN 2 /* the second has run */
#define LAUNCH_PAD_FLAG_EVENT_3_RAN 4 /* the third has run */
#define LAUNCH_PAD_FLAG_AIM_DONE 8    /* the aim is done */

/* LaunchPadExtraData.state: the pad takes a frog, closes its bubbles over it, plays a sequence of
 * events, aims and fires it. */
typedef enum LaunchPadState {
    LAUNCH_PAD_STATE_WAITING = 0,      /* waits for the player (LaunchPadCatchPlayer) */
    LAUNCH_PAD_STATE_CLOSING = 1,      /* closes the bubbles one after another, 0.1 seconds apart */
    LAUNCH_PAD_STATE_SEQUENCE = 2,     /* events 1 to 3 at one, two and three seconds, then event 4 */
    LAUNCH_PAD_STATE_LOAD = 3,         /* runs event 5 and puts the held player on the pad */
    LAUNCH_PAD_STATE_AIM_AND_FIRE = 4, /* LaunchPadAimAndFire */
    LAUNCH_PAD_STATE_LET_GO = 5,       /* waits 0.3 seconds, then drops the player */
    LAUNCH_PAD_STATE_WAIT_PLAYER_GONE = 6,
    LAUNCH_PAD_STATE_RESET = 7         /* resets the pad and hides its bubbles (also the state after Init) */
} LaunchPadState;

/* The extra data of a Launch Pad (code 0x3B): it takes hold of the frog,
 * aims it and fires it. Only the fields TickLaunchPad and its helpers
 * use are named. */
typedef struct LaunchPadExtraData {
    AnimBlendState anim;
    Actor *held;            /* 0x1C: the actor it holds */
    Actor *bubbles[11];     /* 0x20: its bonus bubbles, `bubbleCount` of them */
    s16 bubbleValues[11];   /* 0x4C: copied to each bubble's points when the launch pad takes hold */
    u16 flags;              /* 0x62: LAUNCH_PAD_FLAG_* */
    s8 bubbleCount;         /* 0x64 */
    u8 state;               /* 0x65: a LaunchPadState */
    f32 timer;              /* 0x68: seconds in the current state */
    f32 radius;             /* 0x6C: how close the player must be to be taken */
    Vec aim;                /* 0x70: the direction it fires along */
    f32 range;              /* 0x7C: the distance the aim turn takes */
    f32 dist;               /* 0x80: the distance travelled so far */
    s16 yaw;                /* 0x84: degrees */
    s16 pitch;              /* 0x86: degrees */
    u8 bubbleIndex;         /* 0x88: the bubble the closing sequence has reached */
    KeroFiber *event; /* 0x8C: the event started on taking hold */
} LaunchPadExtraData;

#endif
