#ifndef GAME_BLACKHOLEEXTRADATA_H
#define GAME_BLACKHOLEEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

/* BlackHoleExtraData.flags */
#define BLACK_HOLE_FLAG_PARTNER_STARTED 1 /* set by the linked hole when it starts this one */
#define BLACK_HOLE_FLAG_ARRIVAL_RAN 2     /* the arrival event has run */

/* The state block of a gadget that hands an actor on to the next gadget
 * (TickBlackHole and the handoff states). Only the fields that handler touches are named. */
typedef struct BlackHoleExtraData {
    AnimBlendState anim;
    Actor *object;          /* 0x1C: the actor being handed on, or NULL */
    f32 timer;              /* 0x20: seconds in the current state */
    u8 flags;               /* 0x24: BLACK_HOLE_FLAG_* */
    u8 state;               /* 0x25 */
    u8 resetValue;          /* 0x26: cleared with `state` when the handoff ends; nothing reads it */
    Vec axis;               /* 0x28: HitBlackHoleTag: normal of the plane through the dest, the object and where it came from */
    Vec from;               /* 0x34: where the object started */
    f32 launchSpeed;        /* 0x40: the base speed of the launch when the object is let go */
    Actor *dest;            /* 0x44: the gadget actor the object is carried to */
    Actor *partB;           /* 0x48: another actor of the gadget */
    Actor *next;            /* 0x4C: the actor whose extra data is the next handoff context */
    Actor *logA;           /* 0x50: the actor that records the first paired event log */
    Actor *logB;           /* 0x54: the actor that records the second */
    Actor *partC;           /* 0x58: a third actor of the gadget */
    Actor *effect;          /* 0x5C: the effect actor released when the object is let go, or NULL */
} BlackHoleExtraData;

/* Actor.extraData of ACTOR_CODE_BLACK_HOLE_TAG: the trigger of one side of a
 * black hole pair (InitBlackHolePair). */
typedef struct BlackHoleTagExtraData {
    AnimBlendState anim;
    Actor *hole;            /* 0x1C: the gadget it belongs to */
} BlackHoleTagExtraData;

#endif
