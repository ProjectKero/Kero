#include <dolphin/types.h>
#include "game/PsVec.h"
#include "game/SweepQueryContext.h"
#include "game/Actor.h"
#include "game/TestSweepVsFacePlaneAndPolygon.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/AccumulateSweepAgainstFaceRecordList.h"


/**
 * @note Address: 0x800B2F74
 * @note Size: 0x12C
 * @note Match: 94.44% (fuzzy)
 *
 * Sweeps `actor` from its position to `target` against the faces of
 * `node`'s collision face mesh (ShapeFaceMesh: face normals follow the
 * vertices, and the length-prefixed face index lists follow the normals).
 * Every face TestSweepVsFacePlaneAndPolygon reports hit moves the end
 * point: `hitPosOut` becomes the end plus the face's push, and later faces
 * are tested against that. Returns 1 if any face was hit, else 0.
 */
s32 AccumulateSweepAgainstFaceRecordList(Actor *node, Actor *actor, Vec *target, Vec *hitPosOut, f32 threshold) {
    Scene *mgr = g_scene;
    SweepQueryContext record;
    s32 found = 0;
    s32 i;
    u16 idx, vertexCount, normalCount;
    ShapeRecord *shape;
    Vec *vertices, *normal;
    u16 *face;

    record.self = actor;
    record.threshold = threshold;
    record.srcPoints[0] = actor->pos;
    record.srcPoints[1] = *target;
    record.bestFraction = lbl_8029ED5C;

    idx = node->shapeIndex;
    shape = mgr->shapeTable->entries[idx].shape;
    vertices = shape->faceMesh.vertices;
    vertexCount = shape->faceMesh.vertexCount;
    normalCount = shape->faceMesh.normalCount;
    normal = vertices + vertexCount;
    face = (u16 *) (normal + normalCount);

    for (i = 0; i < shape->faceMesh.faceCount; i++) {
        if (TestSweepVsFacePlaneAndPolygon(&record, face, vertices, &normal->x) != 0) {
            found = 1;
            AddVec(hitPosOut, &record.srcPoints[1], &record.delta0);
            record.srcPoints[1] = *hitPosOut;
        }

        {
            u16 len = *face;
            normal++;
            face += len + 1;
        }
    }

    return found;
}
