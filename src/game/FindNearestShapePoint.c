#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/PathActorExtraData.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/FindNearestShapePoint.h"

extern const f32 lbl_8029E5A0; /* the largest distance the search accepts */

/**
 * @note Address: 0x80085980
 * @note Size: 0x154
 * @note Match: 100% (fuzzy)
 *
 * Finds the point of the actor's shape (the shape table entry its param2
 * picks) nearest to `pos`, comparing on the ground plane after scaling
 * the points by the actor's extraData scale. Gives up with -1 when `pos`
 * is farther than that scale from the actor. Returns the point's index,
 * or -1 when none is close enough. The last 8 vertices are not searched.
 */
s32 FindNearestShapePoint(Actor *actor, Vec *pos) {
    ShapeRecord *shape = g_scene->shapeTable->entries[actor->param2].shape;
    s32 best = -1;
    ShapeVertex *points = shape->firstPrimitive.vertices;
    ShapeVertex *vertex;
    PathActorExtraData *extra = (PathActorExtraData *) actor->extraData;
    f32 bestDist = lbl_8029E5A0;
    Vec delta;
    Vec point;
    f32 dist;
    s32 i;

    SubVec(&delta, pos, &actor->pos);
    delta.y = lbl_8029E580;
    if (extra->scale < ComputeDistance3D(&delta.x)) {
        return -1;
    }
    vertex = points;
    for (i = 0; i < shape->firstPrimitive.vertexCount - 8; vertex++, i++) {
        point.x = vertex->pos.x;
        point.y = lbl_8029E580;
        point.z = vertex->pos.z;
        ScaleVec(&point, &point, extra->scale);
        dist = SquareDistVec(&point, &delta);
        if (bestDist > dist) {
            bestDist = dist;
            best = i;
        }
    }
    return best;
}
