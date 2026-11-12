#ifndef GAME_TRAMPOLINEEXTRADATA_H
#define GAME_TRAMPOLINEEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

struct Actor;

/* TrampolineExtraData.state of a spiderweb trampoline (Trampoline.c) */
typedef enum SpiderwebState {
    SPIDERWEB_IDLE = 0,
    SPIDERWEB_PRESSING = 1, /* the holder is sinking into the web */
    SPIDERWEB_REBOUND = 2,  /* the web springs back, launching the holder */
    SPIDERWEB_DONE = 3
} SpiderwebState;

/* The message a spiderweb trampoline passes its event script (StartKeroEvent's last argument). */
typedef enum SpiderwebEvent {
    SPIDERWEB_EVENT_LANDED = 1,   /* a frog lands on it and starts sinking in */
    SPIDERWEB_EVENT_REBOUND = 2,  /* the web springs back */
    SPIDERWEB_EVENT_LAUNCHED = 3, /* the frog has been launched */
    SPIDERWEB_EVENT_SETTLED = 4   /* six seconds later the web is at rest again */
} SpiderwebEvent;

/* TrampolineExtraData.state of a scripted web (ACTOR_CODE_TARGET_WEB, TickTargetWeb); Trampoline.c's webs use SPIDERWEB_* above. */
typedef enum TargetWebState {
    TARGET_WEB_STATE_IDLE = 0,
    TARGET_WEB_STATE_WAIT_LANDING = 1, /* a frog is held; waits for it to land on a spoke */
    TARGET_WEB_STATE_PRESS = 2,        /* presses the spoke down along a cosine for 0.8 seconds, then runs TARGET_WEB_EVENT_PRESSED */
    TARGET_WEB_STATE_LAUNCH = 3,       /* TickTargetWebLaunch */
    TARGET_WEB_STATE_RESET = 4         /* puts the web back to rest (also the state after Init) */
} TargetWebState;

/* The message a target web passes its event script (StartKeroEvent's last
 * argument). The catch messages are the TARGET_WEB_HIT_* side bits. */
typedef enum TargetWebEvent {
    TARGET_WEB_EVENT_CATCH_INNER = 1,                    /* a frog is caught within two thirds of the radius */
    TARGET_WEB_EVENT_CATCH_OUTER = 2,                    /* a frog is caught nearer the edge */
    TARGET_WEB_EVENT_PRESSED = 3,                        /* the spoke is pressed down; the launch starts */
    TARGET_WEB_EVENT_LAUNCH_INNER = 4,                   /* the frog is launched after an inner catch */
    TARGET_WEB_EVENT_LAUNCH_OUTER = 5,                   /* the frog is launched after an outer catch */
    TARGET_WEB_EVENT_SETTLED = 6                         /* the web's wobble has died down */
} TargetWebEvent;

/* Actor.extraData of a spiderweb trampoline: a flat ring of 25 points (a
 * centre and three rings of eight spokes, as CreateActorRingShapeRecord
 * builds them) that sinks under the frog and springs it back out. */
typedef struct TrampolineExtraData {
    AnimBlendState anim;
/* TrampolineExtraData.sides */
#define TARGET_WEB_HIT_INNER 1  /* hit within two thirds of the web's radius */
#define TARGET_WEB_HIT_OUTER 2  /* hit nearer the edge */

    struct Actor *holder; /* 0x1C: the actor sunk into the web, or NULL */
    f32 timer;            /* 0x20: seconds into the current state */
    f32 idleTimer;        /* 0x24: seconds the web has sat empty after its last bounce */
    f32 radius;           /* 0x28: scales the ring's points; the reach of FindNearestShapePoint */
    u16 sides;            /* 0x2C: which half of the web was hit (HitTargetWeb) */
    u16 hasSpider;        /* 0x2E: 1 once PlaceSpidersUnderRandomWebs has put a spider under it */
    f32 amplitude;        /* 0x30: how far the pressed spoke is moved at the deepest */
    f32 depth;            /* 0x34: where it sinks to (negative) */
    f32 normalY;          /* 0x38: the up component of the rebuilt vertex normals */
    f32 mass;             /* 0x3C: the holder's weight; sets the spring's period */
    f32 holderDistance;   /* 0x40: how far the holder was when it landed, times a constant */
    f32 launchPower;      /* 0x44 */
    Vec holderPos;        /* 0x48: where the holder was when it landed */
    u16 spoke;            /* 0x54: the ring point the holder sank into */
    u16 state;            /* 0x56: a SpiderwebState or, for a scripted web, a TargetWebState */
} TrampolineExtraData;

#endif
