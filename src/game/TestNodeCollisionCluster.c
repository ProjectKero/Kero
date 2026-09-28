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

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 lbl_8029ED70; /* Y-band padding constant - see game/ResolveSweepVsCapsuleNode.c/game/ResolveSweepVsQuadFootprint.c */
extern const f32 lbl_8029ED78; /* likely -1.0f - real disasm uses it as a sign-flip multiplier making the bottom-cap plane test algebraically symmetric to the top-cap test (see this file's own comment); not independently confirmed */
extern const f32 kSegmentIntersectZero; /* 0.0f */
extern const f32 kSegmentIntersectOne;
extern const f32 kSegmentIntersectEpsilon;
extern u8 lbl_8029BDB8[8]; /* per-dominant-axis "other two axes" index table - see game/TestSweepVsFacePlaneAndPolygon.c's own comment */
/* lbl_8029ED5C is read as 2 different roles by 2 different callers in this
 * cluster: TestPointVsCollisionNode's own "large 'no hit yet' sentinel"
 * (see game/FindNearestSteppableNodeY.c) and fn_800B6FE0's own "no
 * candidate yet"/init sentinel (same value AccumulateSweepAgainstFaceRecordList.c
 * writes into its own record's +0xc field; unread by fn_800B6FE0's own body
 * but kept for parity with the shared "record" scratch layout this whole
 * cluster reuses) - same global, both real uses. */
extern const f32 lbl_8029ED74; /* half-width scale factor multiplied against `threshold` to pad the octree range query box on every axis - unconfirmed real value. */

/**
 * @note Address: 0x800B66E0
 * @note Size: 0x32C
 * @note Match: 45.52% (fuzzy)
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
 * NonMatching first pass, written as scalar C rather than retail's real
 * paired-single instruction selection (m2c can't decode it and this
 * function's own control flow/closed-form math needed working out from
 * disasm first) - control flow and the closed-form math for every branch
 * confirmed via full instruction cross-check against ground-truth disasm.
 * Found and fixed a real bug while landing this: game/TestPointVsCollisionNode.c's
 * own local `record` scratch buffer was undersized (0x1c bytes) for what
 * this function actually writes into it (posA/posB at +0xb8..+0xcf) -
 * widened there to fix a genuine stack-buffer overrun.
 *
 * Improved 34.3% -> 43.1% fuzzy (int register usage now byte-identical:
 * only r30/r31, matching retail exactly) via 2 confirmed register-tiebreak
 * levers: (1) `threshold`/`topBand` are read fresh AFTER the
 * BuildNodeWorldToLocalMtx/TransformPoints setup calls, not cached into
 * locals before them (retail reads them at that exact point too - caching
 * earlier forces extra callee-saved registers to survive the calls, which
 * retail's own compiled code never does); (2) `posA`/`posB` are addressed
 * directly as `record`-relative immediate offsets at every use site
 * instead of through separate pointer locals - confirmed via disasm that
 * retail never holds a persistent posA/posB pointer register anywhere in
 * the real compiled function. The remaining gap is the same paired-single-
 * vs-scalar structural difference noted above (target 812 bytes vs our
 * 552 - a real, not just register-order, size difference).
 */
s32 TestSegmentVsCapsuleNode(void *record, void *node) {
    CollisionNode *n = (CollisionNode *) node;
    u8 *rec = (u8 *) record;
    AlignedMtx44 mtx;
    f32 threshold;
    f32 topBand;
    f32 radiusPlusThresh;
    f32 segDelta[3];

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, rec + 0xb8, rec + 0x28, 2);

    /* threshold/topBand deliberately read fresh here, AFTER the 2 setup
     * calls above (not cached before them), and posA/posB deliberately
     * addressed directly off `rec` at every use rather than through a
     * separate pointer local - retail reads/addresses this way too
     * (confirmed via disasm: no persistent posA/posB pointer register
     * exists anywhere in the real compiled function, every access is a
     * `record`-relative immediate offset). A cached pointer/value local
     * here would force extra callee-saved registers to survive the 2
     * calls above, which retail's own compiled code doesn't do. */
    threshold = *(f32 *) (rec + 4);
    topBand = n->extentMax.y - lbl_8029ED70;

    if (((*(f32 *) (rec + 0xc8) - threshold) > topBand && (*(f32 *) (rec + 0xbc) - threshold) > topBand) ||
        ((*(f32 *) (rec + 0xc8) + threshold) < n->extentMin.y && (*(f32 *) (rec + 0xbc) + threshold) < n->extentMin.y)) {
        return 0;
    }

    {
        ShapeRecord *shape = g_scene->shapeTable->entries[n->shapeIndex].shape;
        radiusPlusThresh = shape->radius + threshold;
    }

    segDelta[0] = *(f32 *) (rec + 0xc4) - *(f32 *) (rec + 0xb8);
    segDelta[1] = *(f32 *) (rec + 0xc8) - *(f32 *) (rec + 0xbc);
    segDelta[2] = *(f32 *) (rec + 0xcc) - *(f32 *) (rec + 0xc0);

    if (!(segDelta[1] > kSegmentIntersectZero) &&
        !((segDelta[1] < kSegmentIntersectZero ? -segDelta[1] : segDelta[1]) < kSegmentIntersectEpsilon)) {
        f32 t = (n->extentMax.y - *(f32 *) (rec + 0xbc)) / segDelta[1];

        if (t > kSegmentIntersectZero && t < kSegmentIntersectOne) {
            f32 hitX = *(f32 *) (rec + 0xb8) + segDelta[0] * t;
            f32 hitZ = *(f32 *) (rec + 0xc0) + segDelta[2] * t;

            if ((hitX * hitX + hitZ * hitZ) < (radiusPlusThresh * radiusPlusThresh)) {
                return 1;
            }
        }
    }

    if (!(segDelta[1] < kSegmentIntersectZero) &&
        !((segDelta[1] < kSegmentIntersectZero ? -segDelta[1] : segDelta[1]) < kSegmentIntersectEpsilon)) {
        f32 t = (n->extentMin.y - *(f32 *) (rec + 0xbc)) / segDelta[1];

        if (t > kSegmentIntersectZero && t < kSegmentIntersectOne) {
            f32 hitX = *(f32 *) (rec + 0xb8) + segDelta[0] * t;
            f32 hitZ = *(f32 *) (rec + 0xc0) + segDelta[2] * t;

            if ((hitX * hitX + hitZ * hitZ) < (radiusPlusThresh * radiusPlusThresh)) {
                return 1;
            }
        }
    }

    {
        f32 posBx = *(f32 *) (rec + 0xc4);
        f32 posBy = *(f32 *) (rec + 0xc8);
        f32 posBz = *(f32 *) (rec + 0xcc);

        if ((posBx * posBx + posBy * posBy + posBz * posBz) < (radiusPlusThresh * radiusPlusThresh)) {
            if (posBy < n->extentMax.y && posBy > n->extentMin.y) {
                return 1;
            }
        }
    }

    return 0;
}

/* Sweep(a-vs-b)-plane clip test against `node`'s own 6-plane AABB, real
 * 3-arg signature (see game/ClipSegmentAgainstAabbPlanes.c's own doc comment) - m2c
 * mis-guesses 6 args at THIS call site since it can't decode the
 * caller's own paired-single delta computation feeding the call. */


/**
 * @note Address: 0x800B6A0C
 * @note Size: 0x388
 * @note Match: 51.61% (fuzzy)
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
 * NonMatching, improved 42.9% -> 51.6% fuzzy this pass (bonus target
 * beyond this session's original 3, picked because it unblocks
 * game/TestPointVsCollisionNode.c's own real byte-match). Written as
 * scalar C rather than retail's real paired-single instruction
 * selection (m2c can't decode it) - control flow, every field offset,
 * and the shared axis-select/cross-product idiom confirmed via full
 * instruction cross-check against ground-truth disasm. Two register-
 * tiebreak fixes applied: the per-axis normal-component abs (`ax`/`ay`/
 * `az`) is a fabsf (`ps_abs`), not a ternary; and `posA`/`posB` are
 * declared where first genuinely needed (right after
 * `BuildNodeWorldToLocalMtx`/`TransformPoints` respectively), not
 * hoisted to function top - retail computes both addresses fresh at
 * that point rather than caching them across the whole function.
 * Remaining gap is still substantial: retail's `posB - posA` delta and
 * the corner/face math further down are real paired-single
 * (`ps_sub`/`psq_l`/`psq_st`), not yet converted from this pass's scalar
 * per-component form - a genuine follow-up, same class of work flagged
 * on game/CollectAabbNodesAlongClippedSegment.c.
 */
s32 TestSegmentVsFaceNode(void *record, void *node, ShapeRecord *shape) {
    CollisionNode *n = (CollisionNode *) node;
    u8 *rec = (u8 *) record;
    AlignedMtx44 mtx;
    f32 threshold = *(f32 *) (rec + 4);
    Vec *vertices, *faceNormal;
    u16 *face;
    f32 *posA, *posB;
    u16 faceCount;
    s32 hit = 0;
    s32 i;

    if (shape == NULL) {
        shape = g_scene->shapeTable->entries[n->shapeIndex].shape;
    }

    BuildNodeWorldToLocalMtx(mtx.m, node);
    posA = (f32 *) (rec + 0xb8);
    TransformPoints(mtx.m, posA, rec + 0x28, 2);
    posB = (f32 *) (rec + 0xc4);
    *(f32 *) (rec + 0xa0) = posB[0] - posA[0];
    *(f32 *) (rec + 0xa4) = posB[1] - posA[1];
    *(f32 *) (rec + 0xa8) = posB[2] - posA[2];

    if (!ClipSegmentAgainstAabbPlanes(node, posA, posB)) {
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
        f32 dotA = (posA[0] - vtx0[0]) * normal[0] + (posA[1] - vtx0[1]) * normal[1] + (posA[2] - vtx0[2]) * normal[2];
        s32 faceHit = 0;

        if (dotA >= kSegmentIntersectZero) {
            f32 dotB = (posB[0] - vtx0[0]) * normal[0] + (posB[1] - vtx0[1]) * normal[1] + (posB[2] - vtx0[2]) * normal[2];

            if (dotB <= threshold) {
                f32 ax = fabsf(normal[0]);
                f32 ay = fabsf(normal[1]);
                f32 az = fabsf(normal[2]);
                s32 axis, axisA, axisB;
                f32 proj[3];
                f32 lastA, lastB;
                u16 lastIdx;
                f32 *lastVtx;
                s32 j;

                proj[0] = posB[0] - normal[0] * dotB;
                proj[1] = posB[1] - normal[1] * dotB;
                proj[2] = posB[2] - normal[2] * dotB;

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
                    f32 cross = edgeB * (proj[axisA] - lastA) - edgeA * (proj[axisB] - lastB);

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

    return hit;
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
 * @note Match: 27.30% (fuzzy)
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
 * NonMatching first pass, written as scalar C rather than retail's real
 * paired-single instruction selection for the delta/box-overlap math (same
 * class of gap already documented on game/TestSegmentVsFaceNode.c/
 * game/TestSegmentVsCapsuleNode.c in this exact cluster) - every field
 * offset, flag bit, and helper call argument confirmed via full
 * instruction cross-check against ground-truth disasm
 * (build/GKREB2/asm/auto_01_800B6FE0_text.s).
 */
CollisionNode *fn_800B6FE0(void *actor, Vec *pos, f32 threshold) {
    u8 *a = (u8 *) actor;
    f32 pad = lbl_8029ED74 * threshold;
    f32 boxMin[3];
    f32 boxMax[3];
    CollisionNode *node;
    CollisionNode *result = NULL;
    AlignedMtx44 mtx;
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
                    s32 shapeType = flags & COLLISION_NODE_FLAG_SHAPE_KIND_MASK;

                    if (shapeType == 2) {
                        ShapeRecord *shape = g_scene->shapeTable->entries[node->shapeIndex].shape;
                        f32 radius = shape->radius;
                        f32 paddedRadius = radius * node->scale.x + threshold;
                        f32 dx = node->pos.x - pos->x;
                        f32 dz = node->pos.z - pos->z;

                        hit = ((dx * dx + dz * dz) < (paddedRadius * paddedRadius)) ? 1 : 0;
                    } else if (shapeType == 3) {
                        hit = TestSegmentVsCapsuleNode(record, node);
                    } else {
                        BuildNodeWorldToLocalMtx(mtx.m, node);
                        TransformPoints(mtx.m, record + 0xb8, record + 0x28, 2);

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
