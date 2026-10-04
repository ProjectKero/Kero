#ifndef GAME_ACTORCODE3EXTRADATA_H
#define GAME_ACTORCODE3EXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Actor.extraData of a fly (actor code 3), set up by InitFly and ticked by
 * TickFly: it hovers until the level's frog falls past within reach, holds the
 * frog for a second, then the frog jumps to it and eats it (EatFly). */
typedef struct FlyExtraData {
    u8 pad00[0x1C];
    Actor *frog;      /* 0x1C: the frog it is holding */
    u16 kind;         /* 0x20: 0-2, its variant: picks its sound and its sprite row */
    u8 mirrored;      /* 0x22: draws its sprite flipped */
    u8 settled;       /* 0x23: set once the frog jumps for it; stops the hovering */
    s16 frame;        /* 0x24: the wing-beat frame from g_flyFrameCycle */
    u8 state;         /* 0x26: 0 hovering, 1 holding the frog, 2 eaten (fading), 4 done */
    u8 pad27;
    f32 clock;        /* 0x28: seconds, starts at a random 0-3; drives the hover and wing beat */
    f32 holdTimer;    /* 0x2C: seconds the frog has been held */
    Vec home;         /* 0x30: where it hovers */
    u8 pad3C[4];
    Actor *emitter;   /* 0x40: its buzz, started when it catches the frog */
} FlyExtraData;

/* The 16 wing-beat frames, indexed by the fly's clock. */
extern u8 g_flyFrameCycle[16];

#endif
