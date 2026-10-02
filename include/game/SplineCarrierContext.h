#ifndef GAME_SPLINECARRIERCONTEXT_H
#define GAME_SPLINECARRIERCONTEXT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "musyx/musyx.h"

/* The state block of a gadget that carries an actor along a looping spline
 * (UpdateSplineCarrierState). Only the fields that handler touches are named. */
typedef struct SplineCarrierContext {
    u8 pad00[0x1C];
    Actor *rider;           /* 0x1C: the actor it carries */
    u8 state;               /* 0x20 */
    u8 pad21;
    u8 pointCount;          /* 0x22: control points of the spline */
    s8 segment;             /* 0x23: the segment the spline time is in, negative before it starts */
    u8 flags;               /* 0x24: bit 1 carrying */
    u8 lastSegment;         /* 0x25: the segment after which the ride is over */
    u8 pad26[6];
    Vec points[1];          /* 0x2C: the control points, `pointCount` of them */
    u8 pad38[0xB8 - 0x38];
    f32 knots[1];           /* 0xB8: the time each control point is reached, then the loop length */
    u8 padBC[0x1AC - 0xBC];
    f32 time;               /* 0x1AC: seconds along the spline */
    Vec prevPos;            /* 0x1B0: where the carrier was on the previous tick */
    u8 pad1BC[0x1D0 - 0x1BC];
    Mtx44 pointMtx;         /* 0x1D0: turns the owner's offset into the carrier's space */
    Vec home;               /* 0x210: where the carrier rests */
    u8 pad21C[0x220 - 0x21C];
    f32 eventTimer;         /* 0x220: seconds toward the next hazard event */
    u8 pad224[4];
    Actor *carrier;         /* 0x228: the gadget actor that moves along the spline */
    u8 pad22C[0x248 - 0x22C];
    SND_VOICEID voice;      /* 0x248 */
} SplineCarrierContext;

/* The attach point indices of the gadget's carrier (3 of them are used). */
extern u16 lbl_8029BC88[4];

#endif
