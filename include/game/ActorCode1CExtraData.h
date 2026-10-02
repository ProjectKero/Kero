#ifndef GAME_ACTORCODE1CEXTRADATA_H
#define GAME_ACTORCODE1CEXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"

struct ActorCode1CBody;

/* One animated piece of a code 0x1C actor: a copy of the owner with a shape
 * record buffer child, whose callback (TickActorCode1C*) picks the next
 * shape index every frame. */
typedef struct ActorCode1CPart {
    struct ActorCode1CBody *body; /* 0x00 */
    Actor *copy;                  /* 0x04: the duplicate of the owner */
    Actor *child;                 /* 0x08: its AllocChildActorWithShapeRecordBuffer child */
    u16 shape;                    /* 0x0C: the shape index shown now */
    u16 step;                     /* 0x0E: where in the current animation it is */
} ActorCode1CPart;

/* The part of the extra data of code 0x1C (made by InitActorCode1C) from
 * +0x1C. Only the fields the code sets are named; offsets in the comments
 * are from the start of the body. */
typedef struct ActorCode1CBody {
    u8 unk00;               /* 0x00: cleared */
    u8 unk01;
    u8 unk02;
    u8 mode;                /* 0x03: which animation the parts play, 0-3; 3 ends by itself and drops back to 0 */
    u8 pad04;
    u8 pose;                /* 0x05: which of its four sizes the first funnel layer last showed (0-3) */
    u8 prevPose;            /* 0x06: the one before */
    u8 unk07;
    u8 pad08[0x70 - 0x08];
    ActorCode1CPart face;   /* 0x70 */
    ActorCode1CPart funnelB; /* 0x80 */
    ActorCode1CPart funnelA; /* 0x90 */
    s32 sfx;                /* 0xA0: the sound emitter's actor */
    u8 padA4[0xD0 - 0xA4];
    u16 shapes[19];         /* 0xD0: shape index of each of the 19 poses the script names */
    u8 padF6[2];
    s32 param;              /* 0xF8: the caller's third argument */
} ActorCode1CBody;

/* Slots (1-based g_actorTable indices) InitActorCode1C turns into body->shapes. */
typedef struct ActorCode1CSlots {
    s32 shapes[19];
} ActorCode1CSlots;

#endif
