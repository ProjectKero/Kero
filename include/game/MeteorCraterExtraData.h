#ifndef GAME_METEORCRATEREXTRADATA_H
#define GAME_METEORCRATEREXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/GrabberFlags.h"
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

/* A Meteor Crater (code 0x2D, Hypnotron): the eye-marked pad under a floating
 * meteor. A frog that lands within `radius` is held (the Super-Whack event),
 * drawn in and launched. Only the fields TickMeteorCrater uses are named. */
typedef struct MeteorCraterExtraData {
    AnimBlendState anim;
    Actor *held;             /* 0x1C: the player it has taken hold of */
    u8 state;                /* 0x20: 0 waiting, 1 pulling in, 2 holding, 3 and 4 reset */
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
