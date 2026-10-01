#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Scene.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/ClipSegmentAgainstAabbPlanes.h"
#include "game/CollisionNode.h"
#include "game/GetShapeTableFaceMeshes.h"
#include "game/QueryCollisionTreeRange.h"
#include "game/TestSegmentVsCapsuleNode.h"
#include "game/TestSegmentVsFaceNode.h"
#include "game/TransformPoints.h"
#include "game/fn_800B6FE0.h"
#include "game/AlignedMtx44.h"
#include "game/SharedConstants.h"
#include "game/fabsf.h"
#include "game/PsVec.h"
#include "game/PlaneOutcode.h"
#include "game/FindNodeHitBySweep.h"
#include "game/RenderSlotExtraData.h"
#include "game/SweepQueryContext.h"
#include "game/TestSweepVsStaticMeshEntry.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 lbl_8029ED78; /* likely -1.0f - real disasm uses it as a sign-flip multiplier making the bottom-cap plane test algebraically symmetric to the top-cap test (see this file's own comment); not independently confirmed */
extern u8 lbl_8029BDB8[8]; /* per-dominant-axis "other two axes" index table - see game/TestSweepVsFacePlaneAndPolygon.c's own comment */
/* lbl_8029ED5C is read as 2 different roles by 2 different callers in this
 * cluster: TestPointVsCollisionNode's own "large 'no hit yet' sentinel"
 * (see game/FindNearestSteppableNodeY.c) and fn_800B6FE0's own "no
 * candidate yet"/init sentinel (same value AccumulateSweepAgainstFaceRecordList.c
 * writes into its own record's +0xc field; unread by fn_800B6FE0's own body
 * but kept for parity with the shared "record" scratch layout this whole
 * cluster reuses) - same global, both real uses. */
extern const f32 lbl_8029ED74; /* half-width scale factor multiplied against `threshold` to pad the octree range query box on every axis - unconfirmed real value. */

/* Where the segment `delta` from `start` crosses the horizontal plane
 * {0, ny, 0, d}, if it does so heading into the plane's front face. */
static inline s32 CrossesCapPlane(f32 ny, f32 d, Vec *delta, Vec *start, Vec *hit) {
    Plane plane;
    f32 denom;
    f32 t;

    plane.normal.x = kSegmentIntersectZero;
    plane.normal.y = ny;
    plane.normal.z = kSegmentIntersectZero;
    plane.d = d;
    denom = DotVec(delta, &plane.normal);
    if (fabsf(denom) < kSegmentIntersectEpsilon) {
        return 0;
    }
    if (denom > kSegmentIntersectZero) {
        return 0;
    }
    t = -(plane.d + DotVec(start, &plane.normal)) / denom;
    if (t <= kSegmentIntersectZero || t >= kSegmentIntersectOne) {
        return 0;
    }
    ScaleAddVec(hit, delta, t, start);
    return 1;
}

/**
 * @note Address: 0x800B66E0
 * @note Size: 0x32C
 * @note Match: 94.26% (fuzzy)
 *
 * Tests a segment (`record`'s own cached `self`/`other` positions,
 * `posA`/`posB` - see game/ResolveActorSweepCollision.c's own doc
 * comment for this shared `record`/`sweep` layout) against `node`'s own
 * capsule shape (a vertical cylinder with 2 flat disk caps at local
 * Y=`extentMax.y` (top) and Y=`extentMin.y` (bottom), radius from the
 * same `g_scene->0x4c` shape table lookup used throughout this
 * cluster). Dispatched from game/TestPointVsCollisionNode.c's own
 * type-3 (capsule) case.
 *
 * Builds `node`'s world-to-local matrix (BuildNodeWorldToLocalMtx) and transforms the
 * cached segment endpoints into `record+0xb8`/`record+0xc4` (posA/posB,
 * now in `node`-local space - X/Z distances below are relative to the
 * capsule's own central axis at local X=Z=0).
 *
 * Early-out: rejects immediately if both endpoints sit entirely above
 * the top cap's own padded Y-band (`extentMax.y - lbl_8029ED70`) or
 * entirely below the bottom cap (`extentMin.y`).
 *
 * Two near-identical ray-vs-plane tests follow (real disasm confirms
 * these are algebraically equivalent to a clean closed-form parametric
 * plane intersection, `t = (planeY - posA.y) / segDelta.y`, once
 * `lbl_8029ED78`'s role as a sign-flip constant is accounted for - the
 * paired-single form m2c can't decode was not chased byte-for-byte,
 * only its closed-form result):
 *   - top cap: only attempted if the segment moves downward
 *     (`segDelta.y <= 0`, i.e. can approach the top disk from above).
 *     Computes `t = (extentMax.y - posA.y) / segDelta.y`; if strictly
 *     inside (0,1), computes the hit point `posA + segDelta*t` and
 *     accepts if its local X/Z magnitude is within the capsule's own
 *     `radius + threshold`.
 *   - bottom cap: same idiom, only attempted if `segDelta.y >= 0`
 *     (moving upward), against `extentMin.y`.
 * If neither cap test commits, falls back to a direct "is `posB` itself
 * already inside the capsule" test: `posB`'s full 3D distance from the
 * local origin under `radius + threshold`, AND `posB.y` strictly inside
 * `(extentMin.y, extentMax.y)`.
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 * NonMatching: the cap-plane crossings go through CrossesCapPlane (the
 * same plane-as-4-floats form as game/TestVerticalProbeVsCollisionNode.c),
 * with SubVec/ScaleAddVec/DotVec for the delta, hit point and |posB|^2.
 * threshold/topBand are read after the setup calls and posA/posB are
 * addressed off `record` at every use, as retail does. The Y bounds of the
 * final containment test are inclusive. Remaining gap: stack frame layout
 * (retail overlaps the plane and hit temporaries) and instruction
 * scheduling around the early-out.
 *
 * Found and fixed a real bug while landing this: game/TestPointVsCollisionNode.c's
 * own local `record` scratch buffer was undersized (0x1c bytes) for what
 * this function actually writes into it (posA/posB at +0xb8..+0xcf).
 */
s32 TestSegmentVsCapsuleNode(void *record, void *node) {
    CollisionNode *n = (CollisionNode *) node;
    u8 *rec = (u8 *) record;
    AlignedMtx44 mtx;
    f32 threshold;
    f32 topBand;
    f32 radiusPlusThresh;
    f32 radiusSq;
    Vec delta;
    Vec hit;

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, rec + 0xb8, rec + 0x28, 2);

    /* threshold/topBand deliberately read fresh here, AFTER the 2 setup
     * calls above, and posA/posB addressed directly off `rec` at every
     * use rather than through pointer locals, as retail does. */
    threshold = *(f32 *) (rec + 4);
    topBand = n->extentMax.y - lbl_8029ED70;

    if (((*(f32 *) (rec + 0xc8) - threshold) > topBand && (*(f32 *) (rec + 0xbc) - threshold) > topBand) ||
        ((*(f32 *) (rec + 0xc8) + threshold) < n->extentMin.y && (*(f32 *) (rec + 0xbc) + threshold) < n->extentMin.y)) {
        return 0;
    }

    SubVec(&delta, (Vec *) (rec + 0xc4), (Vec *) (rec + 0xb8));
    radiusPlusThresh = g_scene->shapeTable->entries[n->shapeIndex].shape->radius + threshold;

    radiusSq = radiusPlusThresh * radiusPlusThresh;

    if (CrossesCapPlane(kSegmentIntersectOne, -n->extentMax.y, &delta, (Vec *) (rec + 0xb8), &hit) &&
        (hit.x * hit.x + hit.z * hit.z) < radiusSq) {
        return 1;
    }

    if (CrossesCapPlane(lbl_8029ED78, n->extentMin.y, &delta, (Vec *) (rec + 0xb8), &hit) &&
        (hit.x * hit.x + hit.z * hit.z) < radiusSq) {
        return 1;
    }

    if (DotVec((Vec *) (rec + 0xc4), (Vec *) (rec + 0xc4)) < radiusSq) {
        f32 posBy = *(f32 *) (rec + 0xc8);

        if (posBy <= n->extentMax.y && posBy >= n->extentMin.y) {
            return 1;
        }
    }

    return 0;
}

/**
 * @note Address: 0x800B6A0C
 * @note Size: 0x388
 * @note Match: 73.90% (fuzzy)
 *
 * Tests a segment (`record`'s cached `posA`/`posB`, see
 * game/ResolveActorSweepCollision.c's own doc comment for this shared
 * `record`/`sweep` layout) against a collision face mesh. Dispatched
 * from TestPointVsCollisionNode both for face-flagged nodes (`shape`
 * passed as NULL: uses `node`'s own shape) and for each mesh of a shape
 * table entry's face mesh chain (`shape` passed directly).
 *
 * Builds `node`'s world-to-local matrix (BuildNodeWorldToLocalMtx), transforms the
 * segment endpoints into `record+0xb8`/`record+0xc4` (posA/posB), caches
 * their delta at `record+0xa0..0xa8` (the same field
 * game/ResolveActorSweepCollision.c's own doc comment calls `faceDelta`),
 * then runs an early-out plane/AABB clip via the already-landed
 * game/ClipSegmentAgainstAabbPlanes.c.
 *
 * Walks every face of the mesh
 * (same normal/face co-iteration idiom as game/fn_800B3C44.c/
 * game/AccumulateSweepAgainstFaceRecordList.c). For each face:
 *   - rejects the face if `dot(posA - vtx0, normal) < 0` or
 *     `dot(posB - vtx0, normal) > threshold` (`record`'s own `+0x4`
 *     field) - `vtx0` is the face's own first listed vertex, same
 *     shared-`vtx0`-for-both-tests convention as
 *     game/TestSweepVsFacePlaneAndPolygonWithThreshold.c.
 *   - otherwise projects `posB` onto the face plane along its own
 *     normal (`posB + normal * -dotB`) and runs the SAME dominant-
 *     axis-drop point-in-polygon edge test as
 *     game/TestSweepVsFacePlaneAndPolygonWithThreshold.c (shared
 *     `lbl_8029BDB8` axis table, same cross-product-per-edge loop, same
 *     `kSegmentIntersectEpsilon` tolerance) against the PROJECTED point
 *     rather than a moving sweep.
 *   - on a full pass, sets `record->0x08 = node` (the same "winner node"
 *     field game/ResolveActorSweepCollision.c/game/TestPointVsCollisionNode.c
 *     both use) and marks a running hit flag - processing continues
 *     through every remaining face rather than returning early.
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 * NonMatching: the deltas, dots and the plane projection use the PsVec
 * helpers (SubVec/DotVec/ScaleAddVec) as retail's paired-single code does.
 * Remaining gap: retail keeps fewer saved GPRs (stw r29-r31, no stmw) and
 * spills the last-vertex coordinates through the stack inside the edge loop.
 */
s32 TestSegmentVsFaceNode(void *record, void *node, ShapeRecord *shape) {
    CollisionNode *n = (CollisionNode *) node;
    u8 *rec = (u8 *) record;
    AlignedMtx44 mtx;
    Vec *vertices, *faceNormal;
    u16 *face;
    u16 faceCount;
    s32 hit = 0;
    s32 i;

    if (shape == NULL) {
        shape = g_scene->shapeTable->entries[n->shapeIndex].shape;
    }

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, rec + 0xb8, rec + 0x28, 2);
    SubVec((Vec *) (rec + 0xa0), (Vec *) (rec + 0xc4), (Vec *) (rec + 0xb8));

    if (!ClipSegmentAgainstAabbPlanes(node, rec + 0xb8, rec + 0xc4)) {
        return 0;
    }

    vertices = shape->faceMesh.vertices;
    faceNormal = vertices + shape->faceMesh.vertexCount;
    face = (u16 *) (faceNormal + shape->faceMesh.normalCount);
    faceCount = shape->faceMesh.faceCount;

    for (i = 0; i < faceCount; i++) {
        u16 vtxCount = face[0];
        u16 *idxArr = face + 1;
        f32 *normal = &faceNormal->x;
        f32 *vtx0 = &vertices[idxArr[0]].x;
        Vec delta;
        f32 dotA;
        s32 faceHit = 0;

        SubVec(&delta, (Vec *) (rec + 0xb8), (Vec *) vtx0);
        dotA = DotVec(&delta, (Vec *) normal);

        if (!(dotA < kSegmentIntersectZero)) {
            f32 dotB;

            SubVec(&delta, (Vec *) (rec + 0xc4), (Vec *) vtx0);
            dotB = DotVec(&delta, (Vec *) normal);

            if (!(dotB > *(f32 *) (rec + 4))) {
                f32 ax = fabsf(normal[0]);
                f32 ay = fabsf(normal[1]);
                f32 az = fabsf(normal[2]);
                s32 axis, axisA, axisB;
                Vec proj;
                f32 lastA, lastB;
                u16 lastIdx;
                f32 *lastVtx;
                s32 j;

                ScaleAddVec(&proj, (Vec *) normal, -dotB, (Vec *) (rec + 0xc4));

                if (ax > ay) {
                    axis = (ax > az) ? 0 : 2;
                } else if (ay > az) {
                    axis = 1;
                } else {
                    axis = 2;
                }

                if (normal[axis] > kSegmentIntersectZero) {
                    axisB = lbl_8029BDB8[axis * 2 + 0];
                    axisA = lbl_8029BDB8[axis * 2 + 1];
                } else {
                    axisA = lbl_8029BDB8[axis * 2 + 0];
                    axisB = lbl_8029BDB8[axis * 2 + 1];
                }

                lastIdx = idxArr[vtxCount - 1];
                lastVtx = &vertices[lastIdx].x;
                lastB = lastVtx[axisB];
                lastA = lastVtx[axisA];

                faceHit = 1;
                for (j = 0; j < vtxCount; j++) {
                    f32 *vtx = &vertices[idxArr[j]].x;
                    f32 curB = vtx[axisB];
                    f32 curA = vtx[axisA];
                    f32 edgeB = curB - lastB;
                    f32 edgeA = curA - lastA;
                    f32 cross = edgeB * ((&proj.x)[axisA] - lastA) - edgeA * ((&proj.x)[axisB] - lastB);

                    if (cross > kSegmentIntersectEpsilon) {
                        faceHit = 0;
                        break;
                    }
                    lastB = curB;
                    lastA = curA;
                }
            }
        }

        if (faceHit) {
            *(void **) (rec + 8) = node;
            hit = 1;
        }

        faceNormal++;
        face += vtxCount + 1;
    }

    return hit != 0;
}

/**
 * @note Address: 0x800B6D94
 * @note Size: 0x24C
 *
 * Tests whether the point `pos`, padded by `threshold`, touches `node`.
 * Fills the shared segment record (self, threshold, the segment from
 * self's position at +0x38 to `pos`) that TestSegmentVsFaceNode and
 * TestSegmentVsCapsuleNode read, then:
 * - flag 0x80 (a face node): `TestSegmentVsFaceNode(record, node, NULL)`.
 * - a face mesh chain (`GetShapeTableFaceMeshes`): tests each
 *   mesh flagged 0x20 with `TestSegmentVsFaceNode(record, node, mesh)`,
 *   returning 1 on the first hit and 0 when none hits. Unlike
 *   fn_800B32D0, a failed walk never falls through to the type tests.
 * - otherwise, by the 2-bit type in `flags`:
 *   - 0/1 (box): transforms the segment into node space
 *     (BuildNodeWorldToLocalMtx + TransformPoints) and tests `pos`'s
 *     local position against the extents, padded by `threshold`.
 *   - 2 (sphere): `|node->pos - pos|^2 < (radius * node->scale.x +
 *     threshold)^2`, with `radius` the node's shape's.
 *   - 3 (capsule): `TestSegmentVsCapsuleNode(record, node)`.
 */
s32 TestPointVsCollisionNode(void *self, void *node, f32 *pos, f32 threshold) {
    CollisionNode *n = (CollisionNode *) node;
    /* The full 0x160-byte record ResolveActorSweepCollision uses; retail's
     * 0x1C0-byte frame only fits that size, though this function touches
     * no more than +0xCF of it. */
    u8 record[0x160] __attribute__((aligned(4)));
    ShapeRecord *mesh;

    *(void **) (record + 0x00) = self;
    *(f32 *) (record + 0x04) = threshold;
    /* The segment from self's position to `pos`, read by both segment
     * tests and by the box case's TransformPoints. */
    *(Vec *) (record + 0x28) = *(Vec *) ((u8 *) self + 0x38);
    *(Vec *) (record + 0x34) = *(Vec *) pos;
    *(s32 *) (record + 0x08) = 0;
    *(f32 *) (record + 0x0c) = lbl_8029ED5C;
    *(f32 *) (record + 0x10) = kSegmentIntersectZero;
    *(f32 *) (record + 0x14) = kSegmentIntersectZero;
    *(f32 *) (record + 0x18) = kSegmentIntersectZero;

    if (n->flags & 0x80) {
        return TestSegmentVsFaceNode(record, node, NULL);
    }

    mesh = GetShapeTableFaceMeshes(g_scene->shapeTable, n->shapeIndex);
    if (mesh != NULL) {
        do {
            if ((mesh->flags & 0x20) &&
                TestSegmentVsFaceNode(record, node, mesh) != 0) {
                return 1;
            }
            mesh = mesh->faceMesh.next;
        } while (mesh != NULL);
    } else {
        switch (n->flags & 3) {
        case 0:
        case 1: {
            u8 mtx[0x40];
            /* Transforms both segment endpoints into +0xB8/+0xC4; only
             * `pos`'s local position is tested. */
            Vec *localPos = (Vec *) (record + 0xc4);

            BuildNodeWorldToLocalMtx(mtx, node);
            TransformPoints(mtx, record + 0xb8, record + 0x28, 2);

            if ((localPos->x + *(f32 *) (record + 0x04)) < n->extentMin.x ||
                (localPos->x - *(f32 *) (record + 0x04)) > n->extentMax.x ||
                (localPos->y + *(f32 *) (record + 0x04)) < n->extentMin.y ||
                (localPos->y - *(f32 *) (record + 0x04)) > n->extentMax.y ||
                (localPos->z + *(f32 *) (record + 0x04)) < n->extentMin.z ||
                (localPos->z - *(f32 *) (record + 0x04)) > n->extentMax.z) {
                return 0;
            }
            return 1;
        }
        case 3:
            return TestSegmentVsCapsuleNode(record, node);
        case 2: {
            ShapeRecord *shape = g_scene->shapeTable->entries[n->shapeIndex].shape;
            f32 distSq = SquareDistVec(&n->pos, (Vec *) (record + 0x34));
            f32 radius = shape->radius * n->scale.x + *(f32 *) (record + 0x04);

            s32 hit;

            if (distSq < radius * radius) {
                hit = 1;
            } else {
                hit = 0;
            }
            return hit;
        }
        }
    }
    return 0;
}

 /* half-width scale factor multiplied against `threshold` to pad the octree range
                           * query box on every axis - unconfirmed real value. */

/**
 * @note Address: 0x800B6FE0
 * @note Size: 0x348
 * @note Match: 73.83% (fuzzy)
 *
 * NonMatching (unchanged by this file's own fusion): prologue shape
 * itself differs (retail uses a plain fixed `stwu` frame, this compile
 * uses a dynamic stack-realignment prologue - `clrlwi`/`subfic`/`stwux`),
 * cascading through the whole function - already far from a close match,
 * not chased further.
 *
 * Collects every `CollisionNode` within `threshold` of the segment from
 * `actor`'s own cached position (`actor+0x38`, the same AABB-shaped
 * record layout as `CollisionNode` itself - `extentMin`@0x20/`extentMax`@0x2c/
 * `pos`@0x38) to `*pos`, returning them spliced into a singly-linked
 * result list via each node's own `resultNext` field (same convention as
 * every other search in this cluster).
 *
 * Builds an axis-aligned query box from `actor`'s own `pos +/- extentMin/
 * extentMax`, padded by `threshold * lbl_8029ED74` on every axis, and
 * range-queries the world octree (`g_scene->poolNodeListHead`) via
 * the already-landed `QueryCollisionTreeRange` (mask `0x104`). Walks the
 * returned candidate chain (NOT the octree's own sibling `next` - the
 * `resultNext` field QueryCollisionTreeRange already spliced), skipping
 * `actor`'s own node (pointer-identity self-exclusion) and any node with
 * `COLLISION_NODE_FLAG_TABLE_ENTRY` set.
 *
 * Populates a shared "record" scratch (same layout as the sibling
 * `TestSegmentVsFaceNode`/`TestSegmentVsCapsuleNode` callees expect: +0
 * self, +4 threshold, +8 winner-node out slot, +0x28/+0x34 the raw
 * world-space point pair `actor->pos`/`*pos`) once up front, then per
 * candidate:
 *   - `COLLISION_NODE_FLAG_FACE` nodes: `TestSegmentVsFaceNode(record,
 *     node, NULL)` (uses `node`'s own shape).
 *   - otherwise, looks up `node`'s face mesh chain via
 *     `GetShapeTableFaceMeshes(g_scene->shapeTable, node->
 *     shapeIndex)`; if one exists, walks it (`faceMesh.next`),
 *     testing each mesh whose flags have bit `0x20` set via
 *     `TestSegmentVsFaceNode(record, node, mesh)`, stopping at the first
 *     hit.
 *   - otherwise dispatches on `node->flags & 3` (same box/quad(0-1),
 *     sphere(2), capsule(3) convention as `TestVerticalProbeVsCollisionNode`):
 *     types 0/1 build `node`'s world-to-local matrix and transform the
 *     stashed point pair into `record+0xb8`/`record+0xc4`, then test
 *     whether the local-space `*pos` point (posB, `record+0xc4`) falls
 *     within `node`'s own `extentMin/extentMax` padded by `threshold` on
 *     each axis (a simple point-vs-padded-AABB test, `posA`/`actor->pos`
 *     is transformed too but never read back); type 3 forwards straight
 *     to `TestSegmentVsCapsuleNode`; type 2 runs the same inline
 *     `radius*node->scale.x + threshold` XZ-distance sphere test as this
 *     cluster's other type-2 branches (`TestVerticalProbeVsCollisionNode`),
 *     using the node's own world `pos`/point B directly (no local-space
 *     transform needed for a sphere).
 *
 * On any hit, splices `node` onto the accumulating result list (via
 * `resultNext`) and continues to the next candidate (no early return -
 * every matching candidate in the queried box is collected).
 *
 * `node`/`actor` are now real `CollisionNode *`/offset-cast pointers per
 * this cluster's established conventions (see include/game/CollisionNode.h).
 * The record's +0x10 delta (`*pos - actor->pos`) is cached up front, as the
 * sibling tests expect. NonMatching: the shape-kind switch follows retail's
 * block order (box, capsule, sphere); the remaining gap is register
 * allocation and the order of the box-overlap compares.
 */
CollisionNode *fn_800B6FE0(void *actor, Vec *pos, f32 threshold) {
    u8 *a = (u8 *) actor;
    f32 pad = lbl_8029ED74 * threshold;
    f32 boxMax[3];
    f32 boxMin[3];
    CollisionNode *node;
    CollisionNode *result = NULL;
    Mtx44 mtx;
    u8 record[0xd0];

    boxMin[0] = *(f32 *) (a + 0x38) + *(f32 *) (a + 0x20) - pad;
    boxMin[1] = *(f32 *) (a + 0x3c) + *(f32 *) (a + 0x24) - pad;
    boxMin[2] = *(f32 *) (a + 0x40) + *(f32 *) (a + 0x28) - pad;
    boxMax[0] = *(f32 *) (a + 0x38) + *(f32 *) (a + 0x2c) + pad;
    boxMax[1] = *(f32 *) (a + 0x3c) + *(f32 *) (a + 0x30) + pad;
    boxMax[2] = *(f32 *) (a + 0x40) + *(f32 *) (a + 0x34) + pad;

    node = QueryCollisionTreeRange(
        g_scene->poolNodeListHead, boxMin, boxMax, 0x104);
    if (node == NULL) {
        return NULL;
    }

    *(void **) (record + 0x00) = actor;
    *(f32 *) (record + 0x04) = threshold;
    *(void **) (record + 0x08) = NULL;
    *(f32 *) (record + 0x0c) = lbl_8029ED5C;
    SubVec((Vec *) (record + 0x10), pos, (Vec *) (a + 0x38));
    *(Vec *) (record + 0x28) = *(Vec *) (a + 0x38);
    *(f32 *) (record + 0x34) = pos->x;
    *(f32 *) (record + 0x38) = pos->y;
    *(f32 *) (record + 0x3c) = pos->z;

    while (node != NULL) {
        CollisionNode *next = node->resultNext;
        s32 hit = 0;

        if ((void *) node != actor) {
            u32 flags = node->flags;

            if (flags & COLLISION_NODE_FLAG_TABLE_ENTRY) {
                /* excluded entirely */
            } else if (flags & COLLISION_NODE_FLAG_FACE) {
                hit = TestSegmentVsFaceNode(record, node, NULL);
            } else {
                ShapeRecord *mesh = GetShapeTableFaceMeshes(g_scene->shapeTable, node->shapeIndex);

                if (mesh != NULL) {
                    while (mesh != NULL) {
                        if (mesh->flags & 0x20) {
                            hit = TestSegmentVsFaceNode(record, node, mesh);
                        }
                        if (hit != 0) {
                            break;
                        }
                        mesh = mesh->faceMesh.next;
                    }
                } else {
                    switch (flags & COLLISION_NODE_FLAG_SHAPE_KIND_MASK) {
                    case 0:
                    case 1:
                        BuildNodeWorldToLocalMtx(mtx, node);
                        TransformPoints(mtx, record + 0xb8, record + 0x28, 2);

                        hit = 1;
                        if (*(f32 *) (record + 0xc4) + threshold < node->extentMin.x) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xc4) - threshold > node->extentMax.x) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xc8) + threshold < node->extentMin.y) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xc8) - threshold > node->extentMax.y) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xcc) + threshold < node->extentMin.z) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xcc) - threshold > node->extentMax.z) {
                            hit = 0;
                        }
                        break;
                    case 3:
                        hit = TestSegmentVsCapsuleNode(record, node);
                        break;
                    case 2: {
                        ShapeRecord *shape = g_scene->shapeTable->entries[node->shapeIndex].shape;
                        f32 radius = shape->radius;
                        f32 paddedRadius = radius * node->scale.x + threshold;

                        hit = (SquareDistVec(&node->pos, pos) < (paddedRadius * paddedRadius)) ? 1 : 0;
                        break;
                    }
                    }
                }
            }
        }

        if (hit) {
            node->resultNext = result;
            result = node;
        }
        node = next;
    }

    return result;
}

/**
 * @note Address: 0x800B7328
 * @note Size: 0x3A0
 * @note Match: 94.94% (fuzzy)
 *
 * Whether a sweep from `from` to `to`, `radius` thick, touches any node near
 * `self`. The nodes whose bounds overlap `self`'s own box (padded by
 * kCollisionQueryPad, mask 4) are walked, `self` skipped, and each tested by what
 * it is: a render slot with static mesh records against the mesh
 * (TestSweepVsStaticMeshEntry); a face node, or a node with face meshes
 * flagged 0x20, against its faces (TestSegmentVsFaceNode); otherwise by its
 * shape kind - a box (the points taken into its frame must be within
 * `radius` of its extents), a sphere (the node's distance from `to`
 * within its scaled shape radius plus `radius`) or a capsule
 * (TestSegmentVsCapsuleNode). The first node touched goes to `hitNode`.
 *
 * NonMatching: register numbering (retail keeps self, hitNode, from and to in
 * r25-r28 in that order).
 */
s32 FindNodeHitBySweep(CollisionNode *self, CollisionNode **hitNode, Vec *from, Vec *to, f32 radius) {
    SweepQueryContext sweep;
    Mtx44 mtx;
    f32 boxMax[3];
    f32 boxMin[3];
    CollisionNode *node;
    ShapeRecord *mesh;

    boxMin[0] = self->pos.x + self->extentMin.x - kCollisionQueryPad;
    boxMin[1] = self->pos.y + self->extentMin.y - kCollisionQueryPad;
    boxMin[2] = self->pos.z + self->extentMin.z - kCollisionQueryPad;
    boxMax[0] = self->pos.x + self->extentMax.x + kCollisionQueryPad;
    boxMax[1] = self->pos.y + self->extentMax.y + kCollisionQueryPad;
    boxMax[2] = self->pos.z + self->extentMax.z + kCollisionQueryPad;

    node = QueryCollisionTreeRange(g_scene->poolNodeListHead, boxMin, boxMax, 4);
    if (node == NULL) {
        return 0;
    }

    sweep.self = self;
    sweep.threshold = radius;
    sweep.srcPoints[0] = *from;
    sweep.srcPoints[1] = *to;
    sweep.winnerNode = NULL;
    sweep.bestFraction = lbl_8029ED5C;
    SubVec(&sweep.delta0, to, from);

    for (; node != NULL; node = node->resultNext) {
        if (node == self) {
            continue;
        }
        if (node->treeState == 4 && (((RenderSlotExtraData *) node->extraData)->link->flags & 1)) {
            if (TestSweepVsStaticMeshEntry(&sweep, node, ((RenderSlotExtraData *) node->extraData)->link)) {
                *hitNode = node;
                return 1;
            }
            continue;
        }
        if (node->flags & COLLISION_NODE_FLAG_TABLE_ENTRY) {
            continue;
        }
        if (node->flags & COLLISION_NODE_FLAG_FACE) {
            if (TestSegmentVsFaceNode(&sweep, node, NULL)) {
                *hitNode = node;
                return 1;
            }
            continue;
        }
        mesh = GetShapeTableFaceMeshes(g_scene->shapeTable, node->shapeIndex);
        if (mesh != NULL) {
            do {
                if ((mesh->flags & 0x20) && TestSegmentVsFaceNode(&sweep, node, mesh)) {
                    *hitNode = node;
                    return 1;
                }
                mesh = mesh->faceMesh.next;
            } while (mesh != NULL);
            continue;
        }
        switch (node->flags & COLLISION_NODE_FLAG_SHAPE_KIND_MASK) {
        case 0:
        case 1: {
            BOOL inside;

            BuildNodeWorldToLocalMtx(mtx, node);
            TransformPoints(mtx, sweep.transformedPoints, sweep.srcPoints, 2);
            if (sweep.transformedPoints[1].x + sweep.threshold < node->extentMin.x
                || sweep.transformedPoints[1].x - sweep.threshold > node->extentMax.x
                || sweep.transformedPoints[1].y + sweep.threshold < node->extentMin.y
                || sweep.transformedPoints[1].y - sweep.threshold > node->extentMax.y
                || sweep.transformedPoints[1].z + sweep.threshold < node->extentMin.z
                || sweep.transformedPoints[1].z - sweep.threshold > node->extentMax.z) {
                inside = FALSE;
            } else {
                inside = TRUE;
            }
            if (inside) {
                *hitNode = node;
                return 1;
            }
            break;
        }
        case 3:
            if (TestSegmentVsCapsuleNode(&sweep, node)) {
                *hitNode = node;
                return 1;
            }
            break;
        case 2: {
            f32 reach = g_scene->shapeTable->entries[node->shapeIndex].shape->radius * node->scale.x + sweep.threshold;

            if (SquareDistVec(&node->pos, &sweep.srcPoints[1]) < reach * reach) {
                *hitNode = node;
                return 1;
            }
            break;
        }
        }
    }
    return 0;
}
