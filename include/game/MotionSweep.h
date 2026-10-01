#ifndef GAME_MOTIONSWEEP_H
#define GAME_MOTIONSWEEP_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"
#include "game/IndexedElementArray.h"
#include "game/SweepContact.h"

/* The record at extraData+0x110 of an actor that sweeps along a path
 * (fn_80022108 sets one up, fn_8003ED64 collects what it hits). Only the
 * fields those two touch are named. */
typedef struct MotionSweep {
    f32 speed;                 /* +0x00 */
    u8 pad04[8];
    f32 angle;                 /* +0x0C */
    u8 pad10[8];
    Vec origin;                /* +0x18: the actor's position when the sweep began */
    Vec anchor;                /* +0x24 */
    u8 pad30[0x54 - 0x30];
    u8 state[0x24];            /* +0x54: handed to fn_80040FEC */
    IndexedElementArray *path; /* +0x78: Vec points of the path */
    s16 kind;                  /* +0x7C */
    s16 unk7E;                 /* +0x7E */
    u16 pathCount;             /* +0x80: points in `path` */
    u8 pad82[0x8C - 0x82];
    f32 unk8C;                 /* +0x8C */
    CollisionNode *touchedNodes; /* +0x90: the nodes the path was found to touch, linked through resultNext */
    s32 contactCount;          /* +0x94 */
    SweepContact contacts[1];  /* +0x98 */
} MotionSweep;

/* The node flag a sweep sets on the nodes it touches or has contacts with, and clears before the next. */
#define SWEEP_NODE_FLAG_CONTACT 0x80000

#endif
