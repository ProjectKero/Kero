#ifndef GAME_GADGETHANDOFFCONTEXT_H
#define GAME_GADGETHANDOFFCONTEXT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* The state block of a gadget that hands an actor on to the next gadget
 * (TickActorCode2E and the handoff states). Only the fields that handler touches are named. */
typedef struct GadgetHandoffContext {
    u8 pad00[0x1C];
    Actor *object;          /* 0x1C: the actor being handed on, or NULL */
    f32 timer;              /* 0x20: seconds in the current state */
    u8 flags;               /* 0x24: bit 1 the arrival event has run */
    u8 state;               /* 0x25 */
    u8 unk26;               /* 0x26 */
    u8 pad27[0x34 - 0x27];
    Vec from;               /* 0x34: where the object started */
    f32 launchSpeed;        /* 0x40: the base speed of the launch when the object is let go */
    Actor *dest;            /* 0x44: the gadget actor the object is carried to */
    Actor *partB;           /* 0x48: another actor of the gadget */
    Actor *next;            /* 0x4C: the actor whose extra data is the next handoff context */
    Actor *logA;           /* 0x50: the actor that records the first paired event log */
    Actor *logB;           /* 0x54: the actor that records the second */
    Actor *partC;           /* 0x58: a third actor of the gadget */
    Actor *effect;          /* 0x5C: the effect actor released when the object is let go, or NULL */
} GadgetHandoffContext;

#endif
