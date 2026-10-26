#ifndef GAME_TINYTEEEXTRADATA_H
#define GAME_TINYTEEEXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

/* The part of the extra data of a code 7 actor (made by InitTinyTee)
 * from +0x1C. Offsets in the comments are from the start of the body. Only
 * the fields the code touches are named. */
typedef struct TinyTeeBody {
    Actor *next;                  /* 0x00: the next actor of the list these are kept in */
    Actor *prev;                  /* 0x04: the one before */
    u8 pad08[4];
    Actor *child;                 /* 0x0C: its AllocChildActorWithShapeRecordBuffer child */
    s32 event;                    /* 0x10: the event index the actor starts at each phase */
    u8 state;                     /* 0x14: which phase TickTinyTee is in */
    u8 unused15;                  /* 0x15: cleared by InitTinyTee, never read */
    u8 paused;                    /* 0x16: nonzero freezes the phases (Increment/ResumeTinyTee) */
    u8 armed;                     /* 0x17 */
    u8 used;                      /* 0x18 */
    u8 pad19[3];
    f32 eventClock;               /* 0x1C: while it is the active tee, starts event 5 every second it counts */
    f32 restTimer;                /* 0x20: seconds of state 3's rest after a throw */
    f32 swell;                    /* 0x24: 0-1, how far it has swollen with the player near (scale.y = 1 + swell^2) */
    f32 unused28;                 /* 0x28: set to a random 0-120 by InitTinyTee, never read */
    f32 dirX;                     /* 0x2C */
    f32 dirZ;                     /* 0x30 */
    f32 launchSpeed;              /* 0x34: ResetWalkerForLaunch's speed for the throw */
    f32 launchAngle;              /* 0x38: and its angle */
    f32 aimSpread;                /* 0x3C: random spread of the throw direction, radians */
    f32 speedSpread;              /* 0x40 */
    f32 angleSpread;              /* 0x44: radians */
} TinyTeeBody;

typedef struct TinyTeeExtraData {
    AnimBlendState anim;
    TinyTeeBody body;          /* 0x1C */
} TinyTeeExtraData;

extern TinyTeeBody *g_actorCode07ActiveBody;

#endif
