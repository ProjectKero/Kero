#ifndef _GAME_GROUNDPROBE_H
#define _GAME_GROUNDPROBE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/**
 * The in/out block of the vertical ground probes in
 * src/game/GroundHeightProbes.c. The caller fills `pos` (and `node` for
 * the single-node probe); the probe fills in the surfaces it finds above
 * and below that point.
 */
/* What FindSurfacesAboveAndBelow and FindLiquidSurface return: which of the
 * probe's surfaces they found. ProbeNodeGroundHeight returns just one of
 * GROUND_PROBE_FLOOR or GROUND_PROBE_CEILING (0 for no hit). */
#define GROUND_PROBE_FLOOR 0x1    /* floorY, floorNode */
#define GROUND_PROBE_CEILING 0x2  /* ceilY, ceilNode */
#define GROUND_PROBE_LIQUID 0x4   /* liquidY, liquidNode */
#define GROUND_PROBE_FLOOR_AND_CEILING (GROUND_PROBE_FLOOR | GROUND_PROBE_CEILING)

typedef struct GroundProbe {
    Actor *node;         /* 0x00: the node the single-node probe tests */
    Vec pos;                     /* 0x04: the world-space query point */
    Vec local;                   /* 0x10: pos in node-local space (single-node probe) */
    f32 ceilY;                   /* 0x1C: lowest surface above pos */
    Actor *ceilNode;     /* 0x20 */
    f32 floorY;                  /* 0x24: highest surface at or below pos */
    Actor *floorNode;    /* 0x28 */
    f32 liquidY;                 /* 0x2C: nearest liquid (ACTOR_FLAG_LIQUID) surface */
    Actor *liquidNode;   /* 0x30 */
    Vec normal;                  /* 0x34: the plane normal of the last face hit */
    s32 faceIndex;               /* 0x40: the face hit (single-node probe) */
} GroundProbe;

#endif
