#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/TransformPoint.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/Scene.h"
#include "game/AlignedMtx44.h"
#include "game/PsVec.h"

 /* was fn_801404E0, now landed - see game/TransformPoint.c */
extern const f32 kSegmentIntersectZero;

/**
 * @note Address: 0x800B76C8
 * @note Size: 0x148
 * @note Match: 83.45% (fuzzy)
 *
 * `b`'s own `+0x3c` field (Y) must lie within `a`'s Y band,
 * `[a->0x24 + a->0x3c, a->0x30 + a->0x3c]` (returns 0 immediately if it is
 * above the top or below the bottom). Builds a matrix from `a` via
 * BuildNodeWorldToLocalMtx and transforms `b+0x38` through it via the
 * 3-arg TransformPoint into a local point. `a`'s shape is a collision face
 * mesh (same normal/face co-iteration idiom as
 * AccumulateSweepAgainstFaceRecordList.c/fn_800B3C44.c). For each face,
 * dot-products the delta from the face's first vertex to the point against
 * the face normal (SubVec/DotVec) - if the result is negative for even one
 * face, returns 0 immediately. Returns 1 only if every face's dot is
 * non-negative.
 *
 * NonMatching: control flow and field offsets match; the remaining gap is
 * register allocation and the counted loop retail uses for the face walk.
 */
s32 TestPointInsideConvexFaceRegion(void *a, void *b) {
    CollisionNode *a1 = (CollisionNode *) a;
    CollisionNode *b1 = (CollisionNode *) b;
    ShapeTable *table = g_scene->shapeTable;
    u16 idx = a1->shapeIndex;
    ShapeRecord *shape = table->entries[idx].shape;
    f32 hiThresh = a1->extentMax.y;
    f32 base = a1->pos.y;
    f32 val = b1->pos.y;
    Vec *vertices, *faceNormal;
    u16 *face;
    Vec pt;
    AlignedMtx44 mtx;
    s32 i, count;

    if (val > hiThresh + base) {
        return 0;
    }
    if (val < a1->extentMin.y + base) {
        return 0;
    }

    BuildNodeWorldToLocalMtx(mtx.m, a1);
    TransformPoint(&pt, &b1->pos, mtx.m);

    vertices = shape->faceMesh.vertices;
    faceNormal = vertices + shape->faceMesh.vertexCount;
    face = (u16 *) (faceNormal + shape->faceMesh.normalCount);

    count = shape->faceMesh.faceCount;
    for (i = 0; i < count; i++) {
        Vec delta;

        SubVec(&delta, &pt, &vertices[face[1]]);
        if (DotVec(&delta, faceNormal) < kSegmentIntersectZero) {
            return 0;
        }

        {
            u16 len = *face;
            faceNormal++;
            face += len + 1;
        }
    }

    return 1;
}
