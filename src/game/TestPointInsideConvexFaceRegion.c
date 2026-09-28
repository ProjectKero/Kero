#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/TransformPoint.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/Scene.h"
#include "game/AlignedMtx44.h"

 /* was fn_801404E0, now landed - see game/TransformPoint.c */
extern const f32 kSegmentIntersectZero;

/**
 * @note Address: 0x800B76C8
 * @note Size: 0x148
 * @note Match: 70.71% (fuzzy)
 *
 * `b`'s own `+0x3c` field must fall strictly below `a->0x30 + a->0x3c`
 * and strictly below `a->0x24 + a->0x3c` (returns 0 immediately if
 * either bound is violated). Builds a matrix from `a` via BuildNodeWorldToLocalMtx,
 * transforms `b+0x38` through it via the confirmed 3-arg TransformPoint
 * into a local point. `a`'s shape is a collision face mesh (same
 * normal/face co-iteration idiom as
 * AccumulateSweepAgainstFaceRecordList.c/fn_800B3C44.c). For each face,
 * computes the delta between the transformed point and the face's first
 * vertex and dot-products it against the face normal - if the result
 * isn't strictly negative for even one face, returns 0 immediately.
 * Returns 1 only if every face passes - a convex-region point-
 * containment test (point must be on the "inside"/negative side of
 * every face's plane). NonMatching, 66/328 bytes: control
 * flow and every field offset confirmed correct via full instruction
 * diff (2 real bugs found and fixed - the first threshold check's field
 * loads were in the wrong order, and `mtx` needed 16-byte alignment to
 * get retail's dynamic stack-realignment prologue, same as
 * TestAabbAgainstFrustum.c). Remaining residual: retail's per-record delta+dot
 * uses plain scalar fsubs/fmuls/fmadds and a mtctr/bdnz counted loop;
 * this rewrite's structurally-identical scalar C still gets auto-
 * vectorized into paired-single ops by -O4 (tried removing every
 * alignment hint on the source array, no effect) and keeps a plain
 * cmpw/blt loop even with the trip count hoisted out - not chased
 * further given the logic is otherwise fully confirmed correct.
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
    f32 pt[3];
    AlignedMtx44 mtx;
    s32 i, count;

    if (val > hiThresh + base) {
        return 0;
    }
    if (!(val < a1->extentMin.y + base)) {
        return 0;
    }

    BuildNodeWorldToLocalMtx(mtx.m, a1);
    TransformPoint(pt, &b1->pos, mtx.m);

    vertices = shape->faceMesh.vertices;
    faceNormal = vertices + shape->faceMesh.vertexCount;
    face = (u16 *) (faceNormal + shape->faceMesh.normalCount);

    count = shape->faceMesh.faceCount;
    for (i = 0; i < count; i++) {
        u16 firstVertex = face[1];
        Vec *vertex = &vertices[firstVertex];
        f32 dy = pt[1] - vertex->y;
        f32 dx = pt[0] - vertex->x;
        f32 dz = pt[2] - vertex->z;
        f32 dot = dy * faceNormal->y + dx * faceNormal->x + dz * faceNormal->z;

        if (!(dot < kSegmentIntersectZero)) {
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
