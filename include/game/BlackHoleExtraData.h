#ifndef GAME_BLACKHOLEEXTRADATA_H
#define GAME_BLACKHOLEEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

/* BlackHoleExtraData.flags */
#define BLACK_HOLE_FLAG_PARTNER_STARTED 1 /* set by the linked hole when it starts this one */
#define BLACK_HOLE_FLAG_ARRIVAL_RAN 2     /* the arrival event has run */

/* BlackHoleExtraData.state: one gadget takes the player's ball in and hands it on to its partner
 * (`next`), which releases it. */
typedef enum BlackHoleState {
    BLACK_HOLE_STATE_IDLE = 0,        /* waits for a ball to touch it */
    BLACK_HOLE_STATE_ENTER = 1,       /* the ball is in: runs the entry event, starts the transfer */
    BLACK_HOLE_STATE_TRANSFER = 2,    /* the ball is carried to the partner over five seconds */
    BLACK_HOLE_STATE_SENT_WAIT = 3,   /* handed over: waits for the player to be gone */
    BLACK_HOLE_STATE_RECEIVE = 4,     /* the partner's side: opens up and starts its sound */
    BLACK_HOLE_STATE_RELEASE = 5,     /* spins for three seconds, then launches the ball */
    BLACK_HOLE_STATE_CLOSING = 6,     /* the opening winds down for a second */
    BLACK_HOLE_STATE_CLOSED_WAIT = 7, /* waits for the player to be gone */
    BLACK_HOLE_STATE_RESET = 8        /* restores the event logs and parts, back to IDLE (also the state after Init) */
} BlackHoleState;

/* The message a black hole passes its `dest` actor's event script (StartKeroEvent's last argument). */
typedef enum BlackHoleEvent {
    BLACK_HOLE_EVENT_TOUCHED = 0, /* a ball touches it (with the enter sound) */
    BLACK_HOLE_EVENT_ENTER = 1,   /* the ball is in: the transfer starts */
    BLACK_HOLE_EVENT_RECEIVE = 2, /* the partner receives the ball after five seconds */
    BLACK_HOLE_EVENT_LAUNCH = 3,  /* the partner launches the ball (sent with BURST) */
    BLACK_HOLE_EVENT_CLOSED = 4,  /* the opening has wound down */
    BLACK_HOLE_EVENT_BURST = 5    /* the scripts play a particle burst at the hole: when the ball comes within 1.5 units, and again at the launch */
} BlackHoleEvent;

/* The state block of a gadget that hands an actor on to the next gadget
 * (TickBlackHole and the handoff states). Only the fields that handler touches are named. */
typedef struct BlackHoleExtraData {
    AnimBlendState anim;
    Actor *object;          /* 0x1C: the actor being handed on, or NULL */
    f32 timer;              /* 0x20: seconds in the current state */
    u8 flags;               /* 0x24: BLACK_HOLE_FLAG_* */
    u8 state;               /* 0x25: a BlackHoleState */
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
