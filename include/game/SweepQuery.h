#ifndef GAME_SWEEPQUERY_H
#define GAME_SWEEPQUERY_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"

/* The scratch record of the collision-node sweep queries (g_sweepQuery):
 * CollectAabbNodesAlongClippedSegment fills `hits` with the nodes whose
 * bounds overlap the query box and the segment; the per-node contact code
 * then works in the query's own frame through `toLocal`, built on first use. */
typedef struct SweepQuery {
    CollisionNode *hits; /* +0x00: the nodes found, linked through resultNext */
    u8 pad04[4];
    s32 hasToLocal;      /* +0x08: nonzero once `toLocal` is built */
    u8 pad0C[4];
    Vec boxMin;          /* +0x10 */
    Vec boxMax;          /* +0x1C */
    Vec origin;          /* +0x28: the query frame's origin */
    f32 axes[3][3];      /* +0x34: the query frame's rows */
    u8 pad58[0x140 - 0x58];
    Mtx44 toLocal;       /* +0x140: world to query frame: the transpose of `axes`, moved by -origin */
    u8 pad180[0x1C0 - 0x180];
} SweepQuery;

extern SweepQuery g_sweepQuery;

#endif
