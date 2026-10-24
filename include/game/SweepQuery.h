#ifndef GAME_SWEEPQUERY_H
#define GAME_SWEEPQUERY_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"

/* The scratch record of the collision-node sweep queries (g_sweepQuery):
 * CollectAabbNodesAlongClippedSegment fills `hits` with the nodes whose
 * bounds overlap the query box and the segment; the per-node contact code
 * then works in the query's own frame through `toLocal`, built on first use. */
typedef struct SweepQuery {
    Actor *hits; /* +0x00: the nodes found, linked through listNext */
    u8 pad04[4];
    s32 hasToLocal;      /* +0x08: nonzero once `toLocal` is built */
    u8 pad0C[4];
    Vec boxMin;          /* +0x10 */
    Vec boxMax;          /* +0x1C */
    Vec origin;          /* +0x28: the query frame's origin */
    f32 axes[3][3];      /* +0x34: the query frame's rows */
    Vec frameMin;        /* +0x58: the path's extent in the query frame (axes[0], axes[1], axes[2]) */
    Vec frameMax;        /* +0x64 */
    Vec frameCorners[8]; /* +0x70: a box in the query frame, as 8 corners (NodeTouchesSweepPath) */
    u8 padD0[0x140 - 0xD0];
    Mtx44 toLocal;       /* +0x140: world to query frame: the transpose of `axes`, moved by -origin */
    Mtx44 toWorld;       /* +0x180: query frame to world */
} SweepQuery;


/* Sets `frameCorners` to the eight corners of the box `frameMin`..`frameMax`
 * in the query frame, top face first. */
static inline void BuildSweepQueryCorners(SweepQuery *query) {
    query->frameCorners[0].x = query->frameMin.x;
    query->frameCorners[0].y = query->frameMax.y;
    query->frameCorners[0].z = query->frameMax.z;
    query->frameCorners[1].x = query->frameMax.x;
    query->frameCorners[1].y = query->frameMax.y;
    query->frameCorners[1].z = query->frameMax.z;
    query->frameCorners[2].x = query->frameMax.x;
    query->frameCorners[2].y = query->frameMax.y;
    query->frameCorners[2].z = query->frameMin.z;
    query->frameCorners[3].x = query->frameMin.x;
    query->frameCorners[3].y = query->frameMax.y;
    query->frameCorners[3].z = query->frameMin.z;
    query->frameCorners[4].x = query->frameMin.x;
    query->frameCorners[4].y = query->frameMin.y;
    query->frameCorners[4].z = query->frameMax.z;
    query->frameCorners[5].x = query->frameMax.x;
    query->frameCorners[5].y = query->frameMin.y;
    query->frameCorners[5].z = query->frameMax.z;
    query->frameCorners[6].x = query->frameMax.x;
    query->frameCorners[6].y = query->frameMin.y;
    query->frameCorners[6].z = query->frameMin.z;
    query->frameCorners[7].x = query->frameMin.x;
    query->frameCorners[7].y = query->frameMin.y;
    query->frameCorners[7].z = query->frameMin.z;
}

/* Builds the query's world-to-frame matrix on first use: the transpose of its
 * axes, moved by -origin. `zero` and `one` are the calling file's own pool
 * constants for 0.0 and 1.0. */
static inline void BuildSweepQueryToLocal(SweepQuery *query, const f32 zero, const f32 one) {
    if (query->hasToLocal == 0) {
        query->toLocal[0][0] = query->axes[0][0];
        query->toLocal[0][1] = query->axes[1][0];
        query->toLocal[0][2] = query->axes[2][0];
        query->toLocal[0][3] = zero;
        query->toLocal[1][0] = query->axes[0][1];
        query->toLocal[1][1] = query->axes[1][1];
        query->toLocal[1][2] = query->axes[2][1];
        query->toLocal[1][3] = zero;
        query->toLocal[2][0] = query->axes[0][2];
        query->toLocal[2][1] = query->axes[1][2];
        query->toLocal[2][2] = query->axes[2][2];
        query->toLocal[2][3] = zero;
        query->toLocal[3][0] = -DotVec(&query->origin, (Vec *) query->axes[0]);
        query->toLocal[3][1] = -DotVec(&query->origin, (Vec *) query->axes[1]);
        query->toLocal[3][2] = -DotVec(&query->origin, (Vec *) query->axes[2]);
        query->toLocal[3][3] = one;
        query->hasToLocal = 1;
    }
}

#endif
