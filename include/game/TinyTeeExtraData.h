#ifndef GAME_TINYTEEEXTRADATA_H
#define GAME_TINYTEEEXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

/* TinyTeeBody.state: tees in a list hand the player on from one to the next and the last throws it. */
typedef enum TinyTeeState {
    TINY_TEE_STATE_WAITING = 0,    /* swells while the player is near; once armed, takes it */
    TINY_TEE_STATE_HOLDING = 1,    /* the player is eased toward the tee, or on to the next one */
    TINY_TEE_STATE_THROW = 2,      /* throws the player along the tee's direction with a random spread */
    TINY_TEE_STATE_REST = 3,       /* a one second rest after the throw */
    TINY_TEE_STATE_WAIT_LEAVE = 4  /* waits for the player to leave before it can take it again */
} TinyTeeState;

/* The message a tiny tee passes its event script (StartKeroFiberAt's last argument). */
typedef enum TinyTeeEvent {
    TINY_TEE_EVENT_STEP_ON = 1,   /* the player steps on it and is taken */
    TINY_TEE_EVENT_PASS_ON = 2,   /* the player reaches the next tee, which takes it */
    TINY_TEE_EVENT_THROWN = 3,    /* the player is thrown */
    TINY_TEE_EVENT_REST_OVER = 4, /* the rest after the throw is over */
    TINY_TEE_EVENT_TICK = 5       /* every second while it is the active tee */
} TinyTeeEvent;

/* The part of the extra data of an ACTOR_CODE_TINY_TEE actor (made by InitTinyTee)
 * from +0x1C. Offsets in the comments are from the start of the body. Only
 * the fields the code touches are named. */
typedef struct TinyTeeBody {
    Actor *next;                  /* 0x00: the next actor of the list these are kept in */
    Actor *prev;                  /* 0x04: the one before */
    u8 pad08[4];
    Actor *child;                 /* 0x0C: its AllocShapeFramesAnimation child */
    s32 event;                    /* 0x10: the event index the actor starts at each phase */
    u8 state;                     /* 0x14: a TinyTeeState */
    u8 unused15;                  /* 0x15: cleared by InitTinyTee, never read */
    u8 paused;                    /* 0x16: nonzero freezes the phases (Increment/ResumeTinyTee) */
    u8 armed;                     /* 0x17 */
    u8 used;                      /* 0x18 */
    f32 eventClock;               /* 0x1C: while it is the active tee, starts TINY_TEE_EVENT_TICK every second it counts */
    f32 restTimer;                /* 0x20: seconds of TINY_TEE_STATE_REST's rest after a throw */
    f32 swell;                    /* 0x24: 0-1, how far it has swollen with the player near (scale.y = 1 + swell^2) */
    f32 unused28;                 /* 0x28: set to a random 0-120 by InitTinyTee, never read */
    f32 dirX;                     /* 0x2C */
    f32 dirZ;                     /* 0x30 */
    f32 launchSpeed;              /* 0x34: LaunchFrog's speed for the throw */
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
