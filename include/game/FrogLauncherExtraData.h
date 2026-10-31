#ifndef GAME_FROGLAUNCHEREXTRADATA_H
#define GAME_FROGLAUNCHEREXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

struct Actor;

/* FrogLauncherExtraData.phase */
#define AIM_CURVE_WAIT 0

/* Actor.extraData of the aiming curve (ACTOR_CODE_FROG_LAUNCHER, 0x60 bytes), built
 * by InitFrogLauncher and driven by TickFrogLauncher: the spline drawn in rainbow
 * colors from the frog to where it will land, ending in a target decal. */
typedef struct FrogLauncherExtraData {
    AnimBlendState anim;
/* FrogLauncherExtraData.flags */
#define FROG_LAUNCHER_FLAGS_EVENTS 0x1FE     /* every bit but RELEASED: the events' one-shot bits */
#define FROG_LAUNCHER_FLAG_RELEASED 1        /* the curve finished and the frog was released */
#define FROG_LAUNCHER_FLAG_EVENT_8_RAN 0x40  /* event 8 has run, three seconds in */
#define FROG_LAUNCHER_FLAG_EVENT_7_RAN 0x80  /* event 7 has run, two seconds in */
#define FROG_LAUNCHER_FLAG_EVENT_6_RAN 0x100 /* event 6 has run, one second in */

    struct Actor *target;    /* 0x1C: the frog it is carrying */
    u16 phase;               /* 0x20 */
    f32 timer;               /* 0x24: seconds into the phase */
    Vec toLanding;           /* 0x28: from the landing spot to the frog */
    f32 flightTime;          /* 0x34: that distance over the buffer's distance scale */
    struct Actor *trailA;    /* 0x38: the history carriers for the curve... */
    struct Actor *trailB;    /* 0x3C: ...and for the landing */
    u16 flags;               /* 0x40: FROG_LAUNCHER_FLAG_* */
    struct Actor *curve;     /* 0x44: the curve's own actor */
    struct Actor *landing;   /* 0x48: the actor at the landing spot */
    struct Actor *rainbow;   /* 0x4C: the decal that cycles the curve through rainbow colors */
    struct Actor *targetDecal; /* 0x50: the target decal drawn where the frog will land */
    Vec aimPoint;            /* 0x54 */
} FrogLauncherExtraData;

#endif
