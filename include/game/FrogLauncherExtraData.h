#ifndef GAME_FROGLAUNCHEREXTRADATA_H
#define GAME_FROGLAUNCHEREXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

struct Actor;

/* FrogLauncherExtraData.phase: the aiming curve waits for a frog on the pad, shows the curve,
 * draws its trail out to the landing spot, pulls the frog along it, holds while the timed events
 * run, then turns the frog toward the aim point and throws it. */
typedef enum AimCurvePhase {
    AIM_CURVE_PHASE_WAIT = 0,             /* waits for the level's player to step on the pad */
    AIM_CURVE_PHASE_SHOW = 1,             /* the curve is shown; its trail waits for its first timing */
    AIM_CURVE_PHASE_DRAW_TRAIL = 2,       /* the trail eases out to the landing spot */
    AIM_CURVE_PHASE_PULL_FROG = 3,        /* the frog is eased along the curve to the landing spot */
    AIM_CURVE_PHASE_HOVER = 4,            /* FROG_LAUNCHER_EVENT_HOVER_1S/2S/3S at one, two and three seconds */
    AIM_CURVE_PHASE_PAUSE = 5,            /* a last short wait */
    AIM_CURVE_PHASE_LAUNCH = 6,           /* turns the frog toward the aim point and throws it */
    AIM_CURVE_PHASE_REBUILD_TRAIL = 7,    /* no player: rebuilds the idle trail from the aim arc buffer (also the phase after Init) */
    AIM_CURVE_PHASE_IDLE_TRAIL = 8        /* the idle trail plays while there is no player; when one appears, back to WAIT */
} AimCurvePhase;

/* The message a frog launcher passes its curve actor's event script (StartKeroEvent's last argument). */
typedef enum FrogLauncherEvent {
    FROG_LAUNCHER_EVENT_AIM_SHOWN = 1, /* the player stepped on the pad and the aim curve is shown */
    FROG_LAUNCHER_EVENT_PULL_FROG = 2, /* the trail has reached the landing spot; the frog is pulled along */
    FROG_LAUNCHER_EVENT_HOVER = 3,     /* the frog is at the landing spot */
    FROG_LAUNCHER_EVENT_THROWN = 4,    /* the frog is thrown */
    FROG_LAUNCHER_EVENT_DONE = 5,      /* the throw is over; the idle trail is rebuilt */
    FROG_LAUNCHER_EVENT_HOVER_1S = 6,  /* one second into the hover */
    FROG_LAUNCHER_EVENT_HOVER_2S = 7,  /* two seconds into the hover */
    FROG_LAUNCHER_EVENT_HOVER_3S = 8,  /* three seconds into the hover */
    FROG_LAUNCHER_EVENT_HOVER_END = 9  /* the hover is over (with the aim step sound) */
} FrogLauncherEvent;

/* Actor.extraData of the aiming curve (ACTOR_CODE_FROG_LAUNCHER, 0x60 bytes), built
 * by InitFrogLauncher and driven by TickFrogLauncher: the spline drawn in rainbow
 * colors from the frog to where it will land, ending in a target decal. */
typedef struct FrogLauncherExtraData {
    AnimBlendState anim;
/* FrogLauncherExtraData.flags */
#define FROG_LAUNCHER_FLAGS_EVENTS 0x1FE     /* every bit but RELEASED: the events' one-shot bits */
#define FROG_LAUNCHER_FLAG_RELEASED 1        /* the curve finished and the frog was released */
#define FROG_LAUNCHER_FLAG_EVENT_8_RAN 0x40 /* FROG_LAUNCHER_EVENT_HOVER_3S has run, three seconds in */
#define FROG_LAUNCHER_FLAG_EVENT_7_RAN 0x80 /* FROG_LAUNCHER_EVENT_HOVER_2S has run, two seconds in */
#define FROG_LAUNCHER_FLAG_EVENT_6_RAN 0x100 /* FROG_LAUNCHER_EVENT_HOVER_1S has run, one second in */

    struct Actor *target;    /* 0x1C: the frog it is carrying */
    u16 phase;               /* 0x20: an AimCurvePhase */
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
