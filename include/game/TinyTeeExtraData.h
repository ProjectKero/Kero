#ifndef GAME_TINYTEEEXTRADATA_H
#define GAME_TINYTEEEXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

/* The part of the extra data of a code 7 actor (made by InitTinyTee)
 * from +0x1C. Offsets in the comments are from the start of the body. Only
 * the fields the code touches are named. */
typedef struct ActorCode7Body {
    Actor *next;                  /* 0x00: the next actor of the list these are kept in */
    Actor *prev;                  /* 0x04: the one before */
    u8 pad08[4];
    Actor *child;                 /* 0x0C: its AllocChildActorWithShapeRecordBuffer child */
    s32 event;                    /* 0x10: the event index the actor starts at each phase */
    u8 state;                     /* 0x14: which phase TickTinyTee is in */
    u8 unk15;
    u8 paused;                    /* 0x16: nonzero freezes the phases (Increment/DecrementActorCounterByte0x32) */
    u8 armed;                     /* 0x17 */
    u8 used;                      /* 0x18 */
    u8 pad19[3];
    f32 unk1C;                    /* 0x1C */
    f32 unk20;                    /* 0x20: a countdown */
    f32 unk24;                    /* 0x24 */
    f32 unk28;                    /* 0x28 */
    f32 dirX;                     /* 0x2C */
    f32 dirZ;                     /* 0x30 */
    f32 launchSpeed;              /* 0x34: ResetWalkerForLaunch's speed for the throw */
    f32 launchAngle;              /* 0x38: and its angle */
    f32 aimSpread;                /* 0x3C: random spread of the throw direction, radians */
    f32 speedSpread;              /* 0x40 */
    f32 angleSpread;              /* 0x44: radians */
} ActorCode7Body;

typedef struct TinyTeeExtraData {
    AnimBlendState anim;
    ActorCode7Body body;          /* 0x1C */
} TinyTeeExtraData;

extern ActorCode7Body *g_actorCode07ActiveBody;

#endif
