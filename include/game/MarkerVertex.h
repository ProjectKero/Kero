#ifndef GAME_MARKERVERTEX_H
#define GAME_MARKERVERTEX_H

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/OctreeNode.h"
#include "game/PsVec.h"

/* Sends one clipped octree vertex of a ground decal (vertex format 7):
 * position, normal, and as its texture coordinate the offset from `center`
 * along `side` and `across`, mapped from [-scale, scale] to [1, 0] (`step`
 * is 0.5 / scale). Used by DrawActorMarkerGeometry and
 * DrawChampionTrailMarkerDecal. */
static inline void SendMarkerVertex(ClipVertex *v, Vec *center, Vec *side, Vec *across, f32 step) {
    Vec rel;
    f32 s;
    f32 t;

    GXPosition3f32(v->pos.x, v->pos.y, v->pos.z);
    GXNormal3s16(v->normal.x, v->normal.y, v->normal.z);
    SubVec(&rel, &v->pos, center);
    t = DotVec(&rel, across);
    s = DotVec(&rel, side);
    GXTexCoord2f32(step * -s + 0.5f, step * -t + 0.5f);
}

#endif
