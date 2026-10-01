#ifndef GAME_MOTIONSWEEP_H
#define GAME_MOTIONSWEEP_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"
#include "game/IndexedElementArray.h"
#include "game/SweepContact.h"

/* The record at extraData+0x110 of an actor that sweeps along a path, and
 * the shot record at ctx+0x300 of the golf-style modes (0x160 bytes): a
 * launch (speed, elevation, heading, from `origin`), the arc it makes
 * (`path`, `landing`) and what that touches (`touchedNodes`, `contacts`).
 * fn_80022108 sets one up, fn_8003ED64 collects what it hits. Only the
 * fields those touch are named. */
typedef struct MotionSweep {
    f32 speed;                 /* +0x00 */
    f32 maxSpeed;              /* +0x04: the aim inputs keep `speed` within it */
    u8 pad08[4];
    f32 angle;                 /* +0x0C: launch elevation, radians */
    f32 gravityScale;          /* +0x10: scales the pull that bends the arc down */
    f32 unk14;                 /* +0x14 */
    Vec origin;                /* +0x18: the actor's position when the sweep began */
    Vec anchor;                /* +0x24: the heading (unit vector) the arc is launched along */
    Vec extraAccel;            /* +0x30: an acceleration added (scaled by gravityScale * unk14) when SimulateProjectileLanding is asked to */
    u8 pad3C[0x54 - 0x3C];
    Vec landing;               /* +0x54: where the arc came down */
    Vec landingNormal;         /* +0x60: the ground's normal there */
    u8 pad6C[0x78 - 0x6C];
    IndexedElementArray *path; /* +0x78: Vec points of the path */
    s16 apexStep;              /* +0x7C: the step at which the arc started to fall; -1 until it does */
    s16 unk7E;                 /* +0x7E */
    u16 pathCount;             /* +0x80: points in `path` */
    u8 landed : 1;             /* +0x82: the arc reached the ground */
    u8 pad82 : 7;
    u8 pad83[0x8C - 0x83];
    f32 sideAccel;             /* +0x8C: sideways acceleration (perpendicular to the heading) */
    CollisionNode *touchedNodes; /* +0x90: the nodes the path was found to touch, linked through resultNext */
    s32 contactCount;          /* +0x94 */
    SweepContact contacts[10]; /* +0x98 */
} MotionSweep;

extern const f32 kSweepFltMax;         /* FLT_MAX */
extern const f32 kSweepNegFltMax;      /* -FLT_MAX */
extern const f32 kArcGravity;          /* -9.81f: the pull that bends an arc down, per second per second */
extern const f32 kArcStepFine;         /* 1/120 s */
extern const f32 kArcTerminalVelocity; /* -40.0f: the fastest an arc falls */
extern const f32 kArcStep;             /* 1/30 s: the time between the points of an arc */

/* The node flag a sweep sets on the nodes it touches or has contacts with, and clears before the next. */
#define SWEEP_NODE_FLAG_CONTACT 0x80000

#endif
