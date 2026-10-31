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

/* The state block of a gadget that carries an actor along a looping spline
 * (UpdateDinoBirdState and its siblings). Only the fields those handlers touch
 * are named. */
typedef struct DinoBirdExtraData {
    AnimBlendState anim;
    Actor *rider;           /* 0x1C: the actor it carries */
    u8 state;               /* 0x20 */
    u8 countB;              /* 0x21: control points of splineB */
    u8 countA;              /* 0x22: control points of splineA */
    s8 segment;             /* 0x23: the segment the spline time is in, negative before it starts */
    u8 flags;               /* 0x24: DINO_BIRD_FLAG_* */
    u8 lastSegment;         /* 0x25: the segment after which the ride is over */
    u8 partCount;           /* 0x26: how many of `parts` there are */
    u8 pad27;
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
