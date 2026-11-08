#ifndef GAME_FLYEXTRADATA_H
#define GAME_FLYEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

/* FlyExtraData.state */
typedef enum FlyState {
    FLY_STATE_HOVER = 0,     /* hovers until the frog comes within reach */
    FLY_STATE_HOLD_FROG = 1, /* holds the frog for a second, then it jumps for the fly */
    FLY_STATE_EATEN = 2,     /* the frog ate it: fades, then runs FLY_EVENT_GONE */
    FLY_STATE_DONE = 4       /* settled: the frog is jumping for it, or it has been eaten */
} FlyState;

/* The message a fly passes its event script (StartKeroEvent's last argument). */
typedef enum FlyEvent {
    FLY_EVENT_GRAB = 1,  /* it grabs the frog */
    FLY_EVENT_EATEN = 2, /* a frog eats it */
    FLY_EVENT_GONE = 3   /* it has faded out */
} FlyEvent;

/* Actor.extraData of a fly (ACTOR_CODE_FLY), set up by InitFly and ticked by
 * TickFly: it hovers until the level's frog falls past within reach, holds the
 * frog for a second, then the frog jumps to it and eats it (EatFly). */
typedef struct FlyExtraData {
    AnimBlendState anim;
    Actor *frog;      /* 0x1C: the frog it is holding */
    u16 kind;         /* 0x20: 0-2, its variant: picks its sound and its sprite row */
    u8 mirrored;      /* 0x22: draws its sprite flipped */
    u8 settled;       /* 0x23: set once the frog jumps for it; stops the hovering */
    u16 frame;        /* 0x24: the wing-beat frame from g_flyFrameCycle */
    u8 state;         /* 0x26: a FlyState */
    f32 clock;        /* 0x28: seconds, starts at a random 0-3; drives the hover and wing beat */
    f32 holdTimer;    /* 0x2C: seconds the frog has been held */
    Vec home;         /* 0x30: where it hovers */
    u8 pad3C[4];
    Actor *emitter;   /* 0x40: its buzz, started when it catches the frog */
} FlyExtraData;

#endif
