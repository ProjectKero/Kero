#ifndef GAME_LILYPADEXTRADATA_H
#define GAME_LILYPADEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

struct Actor;

/* LilyPadExtraData.state: a frog that lands on the pad is dipped and swung round, then flung. */
typedef enum LilyPadState {
    LILY_PAD_STATE_IDLE = 0,      /* waits for a frog to land on it */
    LILY_PAD_STATE_SWING_OUT = 1, /* swings the rider out (TickLilyPadSwingOut) */
    LILY_PAD_STATE_SWING_BACK = 2, /* swings the rider back the other way until the settle time is up */
    LILY_PAD_STATE_RELEASE = 3,   /* lets the rider go with a launch, then rocks with a fading oscillation */
    LILY_PAD_STATE_WOBBLE = 4,    /* the swing is done: wobbles (TickLilyPadWobble) */
    LILY_PAD_STATE_SETTLE = 5     /* turns back to the starting basis, runs LILY_PAD_EVENT_SETTLED, then IDLE */
} LilyPadState;

/* The message a lily pad passes its event script (StartKeroEvent's last argument). */
typedef enum LilyPadEvent {
    LILY_PAD_EVENT_LANDED = 1,     /* a frog landed on it; the swing starts */
    LILY_PAD_EVENT_SWING_TURN = 2, /* a swing (out or back) reached its end */
    LILY_PAD_EVENT_RELEASE = 3,    /* it lets the rider go with a launch */
    LILY_PAD_EVENT_SETTLED = 4     /* it is back at its starting basis and idle */
} LilyPadEvent;

/* Actor.extraData of a Lily Pad (ACTOR_CODE_LILY_PAD): it dips and swings under the
 * frog that lands on it and flings it (TickLilyPad; TickLilyPadSwingOut and
 * TickLilyPadWobble are its LILY_PAD_STATE_SWING_OUT and LILY_PAD_STATE_WOBBLE). Only the fields those touch are
 * named. */
typedef struct LilyPadExtraData {
    AnimBlendState anim;
/* LilyPadExtraData.flags */
#define LILY_PAD_FLAG_RIDER_ATTACHED 1 /* the rider is still attached */

    struct Actor *rider;   /* 0x1C: the mover it swings */
    f32 timer;             /* 0x20 */
    f32 turn;              /* 0x24: total turn about Y */
    Vec axis;              /* 0x28: the swing axis */
    u16 state;             /* 0x34: a LilyPadState */
    u16 flags;             /* 0x36: LILY_PAD_FLAG_* */
    f32 launchSpeed;       /* 0x38: the fling's LaunchFrog speed when the rider is let go (InitLilyPad's first float) */
    f32 duration;          /* 0x3C: seconds the swing lasts */
    f32 settleDuration;    /* 0x40: seconds the swing back lasts */
    f32 swingAngle;        /* 0x44: total turn about the axis */
    Vec baseRot[3];        /* 0x48: the actor's basis rows when the swing began */
    Vec riderStartRot[3];  /* 0x6C: and the rider's, as the swing turns them */
    Vec riderRot[3];       /* 0x90: the rider's basis rows to copy at the end */
    Vec riderOffset;       /* 0xB4: the rider's start offset from the actor */
} LilyPadExtraData;

#endif
