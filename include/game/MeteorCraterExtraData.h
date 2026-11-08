#ifndef GAME_METEORCRATEREXTRADATA_H
#define GAME_METEORCRATEREXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/KeroVM.h"
#include "game/AnimBlendState.h"

/* MeteorCraterExtraData.flags */
#define METEOR_CRATER_FLAG_EVENT_1_RAN 4    /* the first event has run, one second in */
#define METEOR_CRATER_FLAG_EVENT_2_RAN 8    /* the second event has run */
#define METEOR_CRATER_FLAG_EVENT_3_RAN 0x10 /* the third event has run */
#define METEOR_CRATER_FLAG_LAUNCHING 0x2 /* the player is being launched */

/* MeteorCraterExtraData.flags */
#define METEOR_CRATER_FLAG_EVENT_1_RAN 4    /* the first event has run, one second in */
#define METEOR_CRATER_FLAG_EVENT_2_RAN 8    /* the second event has run */
#define METEOR_CRATER_FLAG_EVENT_3_RAN 0x10 /* the third event has run */

/* MeteorCraterExtraData.state: the crater takes hold of a frog that comes near, pulls the meteor
 * marker in and fires the frog out. */
typedef enum MeteorCraterState {
    METEOR_CRATER_STATE_WAITING = 0,   /* waits for the standing player to come within the radius */
    METEOR_CRATER_STATE_PULL_IN = 1,   /* the marker is pulled in; METEOR_CRATER_EVENT_PULL_IN_1S to _END */
    METEOR_CRATER_STATE_LAUNCH = 2,    /* shows the marker again, then launches the held player */
    METEOR_CRATER_STATE_EVENT_6 = 3,   /* runs METEOR_CRATER_EVENT_LAUNCHED */
    METEOR_CRATER_STATE_RESET = 4      /* back to WAITING (also the state after Init) */
} MeteorCraterState;

/* The message a meteor crater passes its event script (StartKeroEvent's last argument). */
typedef enum MeteorCraterEvent {
    METEOR_CRATER_EVENT_GRAB = 0,        /* it takes hold of the resting player */
    METEOR_CRATER_EVENT_PULL_IN_1S = 1,  /* one second into the pull-in */
    METEOR_CRATER_EVENT_PULL_IN_2S = 2,  /* two seconds in */
    METEOR_CRATER_EVENT_PULL_IN_3S = 3,  /* three seconds in */
    METEOR_CRATER_EVENT_PULL_IN_END = 4, /* four seconds: the pull-in is over (with the launch sound) */
    METEOR_CRATER_EVENT_LAUNCH = 5,      /* the hold flag is set: the marker hides and the launch starts */
    METEOR_CRATER_EVENT_LAUNCHED = 6     /* the player has been launched */
} MeteorCraterEvent;

/* A Meteor Crater (ACTOR_CODE_METEOR_CRATER, Hypnotron): the eye-marked pad under a floating
 * meteor. A frog that lands within `radius` is held (the Super-Whack event),
 * drawn in and launched. Only the fields TickMeteorCrater uses are named. */
typedef struct MeteorCraterExtraData {
    AnimBlendState anim;
    Actor *held;             /* 0x1C: the player it has taken hold of */
    u8 state;                /* 0x20: a MeteorCraterState */
    u16 flags;               /* 0x22: METEOR_CRATER_FLAG_* */
    Actor *marker;           /* 0x24: shown while the player is let go */
    Actor *meteor;           /* 0x28: the meteor above it (GetMeteorCraterMeteor) */
    f32 radius;              /* 0x2C */
    f32 timer;               /* 0x30: seconds in the current state */
    s16 launchAngle;         /* 0x34: degrees, -1 for straight on */
    f32 launchSpeed;         /* 0x38 */
    Vec from;                /* 0x3C: where the marker starts when it is drawn in */
    KeroFiber *event;        /* 0x48: the fiber running its event */
} MeteorCraterExtraData;

#endif
