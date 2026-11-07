#ifndef GAME_DINOBIRDEXTRADATA_H
#define GAME_DINOBIRDEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "musyx/musyx.h"
#include "game/AnimBlendState.h"

/* A looping spline: control points and the time each one is reached, then the loop
 * length. */
typedef struct CarrierSpline {
    Vec points[11];         /* 0x00 */
    u8 pad84[8];
    f32 knots[13];          /* 0x8C */
} CarrierSpline;            /* size 0xC0 */

/* DinoBirdExtraData.flags */
#define DINO_BIRD_FLAG_LIFTED 2       /* the lift animation has passed its marker */
#define DINO_BIRD_FLAG_RIDE_STARTED 4 /* the ride has been set up */

/* DinoBirdExtraData.state: the bird catches a standing player, carries it along its looping spline
 * and brings it back. */
typedef enum DinoBirdState {
    DINO_BIRD_STATE_CATCH = 0,       /* waits for a player to catch (UpdateDinoBirdCatchState) */
    DINO_BIRD_STATE_HOOK = 1,        /* switches the carrier to DINO_BIRD_ANIM_AC */
    DINO_BIRD_STATE_WAIT = 2,        /* UpdateDinoBirdWaitState; falls through into RIDE when it ends */
    DINO_BIRD_STATE_RIDE = 3,        /* carries the rider along the spline (UpdateDinoBirdRideState) */
    DINO_BIRD_STATE_FINISH_ANIM = 5, /* the final animation plays (UpdateDinoBirdState) */
    DINO_BIRD_STATE_RETURN = 6       /* moves back along the spline, then lets go of the rider */
} DinoBirdState;

/* The message a dino bird passes its carrier's event script (StartKeroEvent's last argument). */
typedef enum DinoBirdEvent {
    DINO_BIRD_EVENT_CATCH = 1,    /* it catches the player */
    DINO_BIRD_EVENT_TAKE_OFF = 2, /* it lifts off with the player (with the take-off sound) */
    DINO_BIRD_EVENT_LET_GO = 9,   /* it lets go of the rider */
    DINO_BIRD_EVENT_RESET = 10,   /* back on its spline, waiting to catch again */
    DINO_BIRD_EVENT_RIDE = 11     /* it starts carrying the rider along the spline */
} DinoBirdEvent;

/* The state block of a gadget that carries an actor along a looping spline
 * (UpdateDinoBirdState and its siblings). Only the fields those handlers touch
 * are named. */
typedef struct DinoBirdExtraData {
    AnimBlendState anim;
    Actor *rider;           /* 0x1C: the actor it carries */
    u8 state;               /* 0x20: a DinoBirdState */
    u8 countB;              /* 0x21: control points of splineB */
    u8 countA;              /* 0x22: control points of splineA */
    s8 segment;             /* 0x23: the segment the spline time is in, negative before it starts */
    u8 flags;               /* 0x24: DINO_BIRD_FLAG_* */
    u8 lastSegment;         /* 0x25: the segment after which the ride is over */
    u8 partCount;           /* 0x26: how many of `parts` there are */
    u8 choiceCount;         /* 0x27: how many of `lastSegmentChoices` are set */
    u8 lastSegmentChoices[3]; /* 0x28: one of them becomes lastSegment */
    CarrierSpline splineA;  /* 0x2C */
    CarrierSpline splineB;  /* 0xEC */
    f32 time;               /* 0x1AC: seconds along the spline */
    Vec prevPos;            /* 0x1B0: where the carrier was on the previous tick */
    Vec dir;                /* 0x1BC: the direction it was caught moving */
    u8 pad1C8[8];
    Mtx44 pointMtx;         /* 0x1D0: turns an offset into the carrier's space */
    Vec home;               /* 0x210: where the carrier rests */
    f32 soundTimer;         /* 0x21C */
    f32 eventTimer;         /* 0x220: seconds toward the next hazard event */
    Actor *anchor;          /* 0x224: the actor a catch is measured from */
    Actor *carrier;         /* 0x228: the gadget actor that moves along the spline */
    Actor *parts[7];        /* 0x22C: the gadget's other actors that hit the rider on touch */
    SND_VOICEID voice;      /* 0x248 */
    u8 pad24C[4];
} DinoBirdExtraData;

/* The attach point indices of the gadget's carrier. */
extern u16 g_actorCode0DAttachPoints[3];

#endif
