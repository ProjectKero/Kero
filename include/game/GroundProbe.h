#ifndef _GAME_GROUNDPROBE_H
#define _GAME_GROUNDPROBE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"

/**
 * The in/out block of the vertical ground probes in
 * src/game/GroundHeightProbes.c. The caller fills `pos` (and `node` for
 * the single-node probe); the probe fills in the surfaces it finds above
 * and below that point.
 */
typedef struct GroundProbe {
    CollisionNode *node;         /* 0x00: the node the single-node probe tests */
    Vec pos;                     /* 0x04: the world-space query point */
    Vec local;                   /* 0x10: pos in node-local space (single-node probe) */
    f32 ceilY;                   /* 0x1C: lowest surface above pos */
    CollisionNode *ceilNode;     /* 0x20 */
    f32 floorY;                  /* 0x24: highest surface at or below pos */
    CollisionNode *floorNode;    /* 0x28 */
    f32 platformY;               /* 0x2C: nearest flag-0x800 surface */
    CollisionNode *platformNode; /* 0x30 */
    Vec normal;                  /* 0x34: the plane normal of the last face hit */
    s32 faceIndex;               /* 0x40: the face hit (single-node probe) */
} GroundProbe;

#endif
