#ifndef GAME_PROJECTEDDECAL_H
#define GAME_PROJECTEDDECAL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CourseMeshNode.h"
#include "game/PsVec.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXVert.h>

/* Sends one clipped course mesh vertex of a ground decal (vertex format 7):
 * position, normal, and as its texture coordinate the offset from `center`
 * along `side` and `across`, mapped from [-scale, scale] to [1, 0] (`step`
 * is 0.5 / scale). Used by DrawActorShadow and
 * DrawChampionTrailMarkerDecal, and per face by SendProjectedDecalFace. */
static inline void SendProjectedDecalVertex(ClipVertex *v, Vec *center, Vec *side, Vec *across, f32 step) {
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

/* Sends one `count`-vertex face of ClipVertex records as a `prim`
 * primitive with SendProjectedDecalVertex; returns the record after the face. */
static inline ClipVertex *SendProjectedDecalFace(ClipVertex *v, GXPrimitive prim, s32 count, Vec *center, Vec *side, Vec *across, f32 step) {
    s32 j;

    GXBegin(prim, GX_VTXFMT7, count);
    for (j = 0; j < count; j++) {
        SendProjectedDecalVertex(v, center, side, across, step);
        v++;
    }
    GXEnd();
    return v;
}

#endif
