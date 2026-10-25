#include <dolphin/types.h>
#include <stddef.h>

#include "game/BoxPlane.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/SkinnedMeshEntry.h"

/* The sweep and collision tests' float constants. */
static const f32 kCollisionNegFltMax = -3.4028235e38f;
static const f32 kCollisionFltMax = 3.4028235e38f;
static const f32 kSegmentIntersectEpsilon = 1e-7f;
static const f32 kSegmentIntersectZero = 0.0f;
static const f32 kSweepBehindFaceEpsilon = -1e-7f; /* an end point further behind a face than this misses it */
static const f32 kSegmentIntersectOne = 1.0f;
static const f32 kCapBandSlack = 0.0001f;
static const f32 kSweepTwo = 2.0f;
static const f32 kBottomCapNormalY = -1.0f;
static const f32 kSweepCandidateOffsetScale = 1.53f;
static const f32 kSweepMaxStepUp = 0.4f; /* the highest ledge a sweep steps up onto */
static const f32 kSteppableQueryPadY = 100.0f; /* extra Y padding of the steppable-node query */
static const f32 kCollisionQueryPad = 1.5f;

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include <dolphin/mtx.h>

#include "game/TransformPoints.h"
#include "game/SweepCollision.h"
#include "game/BlendVertexSkinningWeights.h"
#include "game/ShapeSkinning.h"
#include "game/ModelNodeDraw.h"
#include "game/SweepQueryContext.h"
#include "game/AlignedMtx44.h"
#include "game/Vec3Math.h"
#include "game/fabsf.h"
#include "game/PsVec.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/FastSqrt.h"
#include "game/GetShapeTableFaceMeshes.h"
#include "game/RenderSlotExtraData.h"
#include "game/RotatePoint.h"
#include "game/CapPlane.h"
#include "game/PlaneOutcode.h"
#include "game/SceneCamera.h"
#include "game/UnitAxes.h"
#include "game/BuildNodeWorldAabbCorners.h"
#include "game/ClassifyAabbCorners.h"
#include "game/AccumulateCornerExtents.h"
#include "game/SweepQuery.h"
#include "game/ShapeRecord.h"
#include "game/PSMathAsm.h" // IWYU pragma: keep
#include "game/ActorShape.h"

/* The skinned vertices BlendVertexSkinningWeights writes. */
Vec g_skinnedVertices[0x100];

/* Per dominant axis of a face normal, the other two axes: [axis][0] and
 * [axis][1] are the axes a face test projects onto once `axis` is dropped. */
u8 g_planeAxisPairs[6] = {2, 1, 0, 2, 1, 0};

/* A face vertex projected onto the two axes a face test keeps once the
 * normal's dominant axis is dropped: `b` is the first of the pair, `a` the
 * second (see g_planeAxisPairs). */
typedef struct AxisPair {
    f32 b;
    f32 a;
} AxisPair;

/* the 12 edges of a cube, indexing the 8 transformed corners below */
typedef struct {
    u8 v0, v1;
} EdgeIdx;

/* the 6 quad faces of a cube, same vertex-index convention as g_boxEdgePairs */
typedef struct {
    u8 v0, v1, v2, v3;
} FaceIdx;

BoxPlane g_nodeInsidePlanes[6] = {
    {{1.0f, 0.0f, 0.0f}, 0.0f},
    {{0.0f, 0.0f, -1.0f}, 0.0f},
    {{-1.0f, 0.0f, 0.0f}, 0.0f},
    {{0.0f, 0.0f, 1.0f}, 0.0f},
    {{0.0f, -1.0f, 0.0f}, 0.0f},
    {{0.0f, 1.0f, 0.0f}, 0.0f},
};

EdgeIdx g_boxEdgePairs[12] = {
    { 0x00, 0x01 }, { 0x01, 0x02 }, { 0x02, 0x03 }, { 0x03, 0x00 }, { 0x04, 0x05 }, { 0x05, 0x06 }, { 0x06, 0x07 }, { 0x07, 0x04 },
    { 0x00, 0x04 }, { 0x01, 0x05 }, { 0x02, 0x06 }, { 0x03, 0x07 },
};

FaceIdx g_boxFaceTriangles[6] = {
    { 0x03, 0x02, 0x01, 0x00 }, { 0x04, 0x05, 0x06, 0x07 }, { 0x00, 0x01, 0x05, 0x04 }, { 0x01, 0x02, 0x06, 0x05 },
    { 0x02, 0x03, 0x07, 0x06 }, { 0x03, 0x00, 0x04, 0x07 },
};

/* The four side planes of the clip box (x, y, z normal and distance, filled in per box). */
Plane g_clipPlaneNormals[4] = {
    {{0.0f, 0.0f, -1.0f}, 0.0f},
    {{-1.0f, 0.0f, 0.0f}, 0.0f},
    {{0.0f, 0.0f, 1.0f}, 0.0f},
    {{1.0f, 0.0f, 0.0f}, 0.0f},
};

BoxPlane g_nodeOutsidePlanes[6] = {
    {{-1.0f, 0.0f, 0.0f}, 0.0f},
    {{0.0f, 0.0f, 1.0f}, 0.0f},
    {{1.0f, 0.0f, 0.0f}, 0.0f},
    {{0.0f, 0.0f, -1.0f}, 0.0f},
    {{0.0f, 1.0f, 0.0f}, 0.0f},
    {{0.0f, -1.0f, 0.0f}, 0.0f},
};

/* An {x, z} point of the top face */
typedef struct PairXZ {
    f32 x;
    f32 z;
} PairXZ;

static void ComputeDeltaXZ(register f32 *dst, register void *a, register void *b);
static void ApplyPushXZ(register void *point, register void *delta, register f32 scale, register void *candXZ);

/* Whether `point`, projected onto axes `axisA`/`axisB`, lies inside the
 * convex face whose vertices are `vertices[idxArr[0..count)]`: it must not
 * be more than kSegmentIntersectEpsilon outside any edge. */
static inline s32 PointInsideFace(Vec *vertices, u16 *idxArr, s32 count, s32 axisA, s32 axisB, Vec *point) {
    f32 pointB = (&point->x)[axisB];
    f32 pointA = (&point->x)[axisA];
    AxisPair prev;
    AxisPair cur;
    f32 *last = &vertices[idxArr[count - 1]].x;
    s32 i;

    cur.b = last[axisB];
    cur.a = last[axisA];
    for (i = 0; i < count; i++) {
        f32 *vtx;

        prev = cur;
        vtx = &vertices[idxArr[i]].x;
        cur.b = vtx[axisB];
        cur.a = vtx[axisA];
        if ((cur.b - prev.b) * (pointA - prev.a) - (cur.a - prev.a) * (pointB - prev.b) > kSegmentIntersectEpsilon) {
            return 0;
        }
    }
    return 1;
}

/* Computes a
 * face normal (cross product) from 3 vertex pointers into `outNormal`. */

/* The axis (0 x, 1 y, 2 z) along which `n` has its largest component. */
static inline s32 DominantAxis(Vec *n) {
    f32 ax = fabsf(n->x);
    f32 ay = fabsf(n->y);
    f32 az = fabsf(n->z);

    if (ax > ay) {
        return (ax > az) ? 0 : 2;
    } else if (ay > az) {
        return 1;
    }
    return 2;
}

/* The box kind of node: takes the sweep's points into the node's frame and
 * sets `ctx->delta` to the push out of the box's face nearest the second
 * point, unless that point is more than `GetSweepThreshold(ctx)` away from a face. */
static inline BOOL PushPointOutOfBox(SweepQueryContext *ctx, Actor *node) {
    AlignedMtx44 worldToLocal;
    f32 best;
    s32 i;
    BoxPlane *plane;
    s32 nearest;

    BuildNodeWorldToLocalMtx(worldToLocal.m, node);
    TransformPoints(worldToLocal.m, ctx->transformedPoints, ctx->srcPoints, 2);
    plane = g_nodeOutsidePlanes;
    plane[0].dist = node->extentMin.x;
    plane[1].dist = -node->extentMax.z;
    plane[2].dist = -node->extentMax.x;
    plane[3].dist = node->extentMin.z;
    plane[4].dist = -node->extentMax.y;
    plane[5].dist = node->extentMin.y;
    best = kCollisionFltMax;
    nearest = -1;
    for (i = 0; i < 6; i++, plane++) {
        f32 depth = plane->dist + DotVec(&plane->normal, &ctx->transformedPoints[1]);

        if (depth > ctx->threshold) {
            return FALSE;
        }
        if (fabsf(best) > fabsf(depth)) {
            best = depth;
            nearest = i;
        }
    }
    ScaleVec(&ctx->delta, &g_nodeOutsidePlanes[nearest].normal, ctx->threshold - best);
    return TRUE;
}

/* x * x + z * z. */
static inline f32 LengthSqXZ(f32 x, f32 z) {
    f32 sum = x * x;

    return z * z + sum;
}

/* Whether the probe segment (`start` to `start + delta`, in the node's local
 * space) crosses `node`'s top plane (at extentMax.y) going down; on a hit
 * stores the crossing point in `out`. `plane` is filled with the top plane
 * in place, as retail's cap planes are everywhere: a helper taking the
 * height as an argument negates it too early. */
static inline s32 CrossesTopPlane(Plane *plane, Actor *node, Vec *delta, Vec *start, Vec *out) {
    f32 denom;
    f32 t;

    plane->normal.x = kSegmentIntersectZero;
    plane->normal.y = kSegmentIntersectOne;
    plane->normal.z = kSegmentIntersectZero;
    plane->d = -node->extentMax.y;
    denom = DotVec(delta, &plane->normal);
    if (fabsf(denom) < kSegmentIntersectEpsilon) {
        return 0;
    }
    if (denom > kSegmentIntersectZero) {
        return 0;
    }
    t = -(plane->d + DotVec(start, &plane->normal)) / denom;
    if (t <= kSegmentIntersectZero || t >= kSegmentIntersectOne) {
        return 0;
    }
    if (out != NULL) {
        ScaleAddVec(out, delta, t, start);
    }
    return 1;
}

/* Whether `p`, a point on the box's top plane, lies inside its top face:
 * walks the face's four corners and fails on the first edge `p` is not to
 * the left of. */
static inline s32 TopFaceContains(Actor *node, Vec *p) {
    Vec corners[4];
    PairXZ point;
    PairXZ prev;
    PairXZ cur;
    f32 edge[2];
    f32 toPoint[2];
    s32 k;

    corners[0].x = node->extentMin.x;
    corners[0].y = node->extentMax.y;
    corners[0].z = node->extentMax.z;
    corners[1].x = node->extentMax.x;
    corners[1].y = node->extentMax.y;
    corners[1].z = node->extentMax.z;
    corners[2].x = node->extentMax.x;
    corners[2].y = node->extentMax.y;
    corners[2].z = node->extentMin.z;
    corners[3].x = node->extentMin.x;
    corners[3].y = node->extentMax.y;
    corners[3].z = node->extentMin.z;
    point.x = p->x;
    point.z = p->z;
    cur.x = corners[3].x;
    cur.z = corners[3].z;
    for (k = 0; k < 4; k++) {
        prev = cur;
        cur.x = corners[k].x;
        cur.z = corners[k].z;
        SubFloat2(toPoint, &point.x, &prev.x);
        SubFloat2(edge, &cur.x, &prev.x);
        if (CrossFloat2(edge, toPoint) >= kSegmentIntersectZero) {
            break;
        }
    }
    return k >= 4;
}

/* Where the probe segment first enters the node's sphere (its AABB's centre
 * plus its shape radius), if it does so before its far end: writes the
 * entry point to `out`. `centre` is scratch for the sphere's centre. */
static inline s32 ProbeHitsSphere(Actor *node, Vec *start, Vec *delta, Vec *centre, Vec *out) {
    Vec toCentre;
    ShapeRecord *shape;
    f32 radius, lenSq, dot, distSq, t;

    shape = GetActorShape(node);
    MidpointVec(centre, &node->extentMin, &node->extentMax);
    AddVecInPlace(centre, &node->pos);
    SubVec(&toCentre, centre, start);
    radius = shape->radius;
    lenSq = DotVec(delta, delta);
    dot = DotVec(&toCentre, delta);
    distSq = DotVec(&toCentre, &toCentre);
    t = lenSq * (radius * radius) - (lenSq * distSq - dot * dot);
    if (t >= kSegmentIntersectZero) {
        t = (dot - FastSqrt(t)) / lenSq;
        if (t < kSegmentIntersectOne) {
            ScaleAddVec(out, delta, t, start);
            return 1;
        }
    }
    return 0;
}

/* TestAabbAgainstFrustum for the bounds `min`..`max` of a face mesh of `node`
 * instead of the node's own. */
static inline s32 TestCornersAgainstBounds(Actor *node, Vec *corners, Vec *min, Vec *max) {
    AlignedMtx44 mtx;
    f32 pts[8][3];
    s32 i;
    s32 mask;

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, pts, corners, 8);

    g_nodeInsidePlanes[0].dist = -min->x;
    g_nodeInsidePlanes[1].dist = max->z;
    g_nodeInsidePlanes[2].dist = max->x;
    g_nodeInsidePlanes[3].dist = -min->z;
    g_nodeInsidePlanes[4].dist = max->y;
    g_nodeInsidePlanes[5].dist = -min->y;

    mask = 0x3f;
    for (i = 0; i < 8; i++) {
        mask &= ComputePointPlaneOutcode(pts[i], 6, (Plane *) g_nodeInsidePlanes);
    }

    return mask == 0;
}

/* kCollisionFltMax is read as 2 different roles by 2 different callers in this
 * cluster: TestPointVsActor's own "large 'no hit yet' sentinel"
 * (see FindNearestSteppableNodeY) and CollectActorsAlongSweep's own "no
 * candidate yet"/init sentinel (same value AccumulateSweepAgainstFaceRecordList
 * writes into its own record's +0xc field; unread by CollectActorsAlongSweep's own body
 * but kept for parity with the shared "record" scratch layout this whole
 * cluster reuses) - same global, both real uses. */

/* Whether the segment from rec->transformedPoints[0] to [1] ends within
 * rec->threshold in front of the face (first vertex `face[1]`, plane
 * `normal`) and its end, dropped onto the plane, lies inside the face. */
static inline s32 SegmentHitsFace(SweepQueryContext *rec, Vec *vertices, u16 *face, Vec *normal) {
    s32 count = *face++;
    Vec proj;
    Vec delta;
    f32 dotA, dotB;
    s32 axis, axisA, axisB;

    SubVec(&delta, &rec->transformedPoints[0], &vertices[face[0]]);
    dotA = DotVec(&delta, normal);
    if (dotA < kSegmentIntersectZero) {
        return 0;
    }

    SubVec(&delta, &rec->transformedPoints[1], &vertices[face[0]]);
    dotB = DotVec(&delta, normal);
    if (dotB > rec->threshold) {
        return 0;
    }

    ScaleAddVec(&proj, normal, -dotB, &rec->transformedPoints[1]);

    axis = DominantAxis(normal);

    if ((&normal->x)[axis] > kSegmentIntersectZero) {
        axisB = g_planeAxisPairs[axis * 2 + 0];
        axisA = g_planeAxisPairs[axis * 2 + 1];
    } else {
        axisB = g_planeAxisPairs[axis * 2 + 1];
        axisA = g_planeAxisPairs[axis * 2 + 0];
    }

    if (PointInsideFace(vertices, face, count, axisA, axisB, &proj)) {
        return 1;
    }
    return 0;
}

 /* half-width scale factor multiplied against `threshold` to pad the octree range
                           * query box on every axis - unconfirmed value. */

/* Whether the sweep's end (rec->transformedPoints[1], in `node`'s local
 * space) lies within rec->threshold of `node`'s box. */
static inline s32 SweepEndWithinBox(Actor *node, SweepQueryContext *rec) {
    Vec *p = &rec->transformedPoints[1];

    if (p->x + rec->threshold < node->extentMin.x || p->x - rec->threshold > node->extentMax.x ||
        p->y + rec->threshold < node->extentMin.y || p->y - rec->threshold > node->extentMax.y ||
        p->z + rec->threshold < node->extentMin.z || p->z - rec->threshold > node->extentMax.z) {
        return 0;
    }
    return 1;
}

/**
 * @note Address: 0x800B7B4C
 * @note Size: 0xC8
 * @note Match: 100%
 *
 * Whether `node`'s bounds, as resolved by ResolveNodeAabb, overlap the box
 * [boxMin, boxMax].
 */
BOOL TestActorAabbOverlap(Actor *node, f32 *boxMin, f32 *boxMax) {
    f32 minSeed = kCollisionFltMax;
    f32 maxSeed = kCollisionNegFltMax;
    Vec min;
    Vec max;

    min.z = min.y = min.x = minSeed;
    max.z = max.y = max.x = maxSeed;
    ResolveNodeAabb(node, &min, &max);
    return !(boxMax[0] < min.x || boxMin[0] > max.x || boxMax[1] < min.y || boxMin[1] > max.y ||
             boxMax[2] < min.z || boxMin[2] > max.z);
}

/**
 * @note Address: 0x800B7B3C
 * @note Size: 0x10
 * @note Match: 100%
 */
BOOL IsActorCollisionEnabled(Actor *node) {
    return (node->flags & ACTOR_FLAG_DISABLED) == 0;
}

/**
 * @note Address: 0x800B7810
 * @note Size: 0x32C
 * @note Match: 100%
 *
 * Collects every enabled node at or below the sibling chain `node` whose
 * flags share a bit with `mask` (0 = any) and whose bounds overlap the box.
 * Branches (tree state 2) contribute their matching descendants, leaves
 * themselves (with ACTOR_FLAG_HIT_MARK cleared). Returns the result
 * list, linked through listNext.
 */
Actor *QueryCollisionTreeRange(Actor *node, f32 *boxMin, f32 *boxMax, s32 mask) {
    Actor *result = NULL;

    while (node != NULL) {
        if (IsActorCollisionEnabled(node) && (!mask || (node->flags & mask)) &&
            TestActorAabbOverlap(node, boxMin, boxMax)) {
            if (node->type == ACTOR_TYPE_BRANCH) {
                Actor *sub = QueryCollisionTreeRange(node->child, boxMin, boxMax, mask);
                Actor *head;
                Actor *tail;

                /* Permuter-found: the head/tail copies only steer register
                 * allocation (retail keeps the head in its own register and
                 * walks the tail in another); no confirmed basis in source. */
                tail = head = sub;
                if (sub != NULL) {
                    Actor *last = tail;

                    while (last->listNext != NULL) {
                        last = last->listNext;
                    }
                    last->listNext = result;
                    result = head;
                }
            } else {
                node->listNext = result;
                result = node;
                node->flags &= ~ACTOR_FLAG_HIT_MARK;
            }
        }
        node = node->next;
    }
    return result;
}

 /* was fn_801404E0, now landed - see TransformPoint */

/**
 * @note Address: 0x800B76C8
 * @note Size: 0x148
 * @note Match: 100%
 *
 * Whether `other`'s position is inside `region`'s collision face mesh: its height
 * must be within `region`'s vertical extent, and in `region`'s frame it must lie on
 * the inner side of every face (not behind any face's plane through its
 * first vertex).
 */
s32 TestPointInsideConvexFaceRegion(Actor *region, Actor *other) {
    ShapeRecord *shape = GetActorShape(region);
    Vec *faceNormal;
    u16 *face;
    Vec *vertices;
    Vec pt;
    AlignedMtx44 mtx;
    s32 i;

    if (other->pos.y > region->extentMax.y + region->pos.y || other->pos.y < region->extentMin.y + region->pos.y) {
        return 0;
    }

    BuildNodeWorldToLocalMtx(mtx.m, region);
    TransformPoint(&pt, &other->pos, mtx.m);

    vertices = shape->faceMesh.vertices;
    faceNormal = vertices + shape->faceMesh.vertexCount;
    face = (u16 *) (vertices + shape->faceMesh.vertexCount + shape->faceMesh.normalCount);

    for (i = 0; i < shape->faceMesh.faceCount; i++) {
        Vec delta;

        SubVec(&delta, &pt, &vertices[face[1]]);
        if (DotVec(&delta, faceNormal) < kSegmentIntersectZero) {
            return 0;
        }

        face += *face + 1;
        faceNormal++;
    }

    return 1;
}

/**
 * @note Address: 0x800B7328
 * @note Size: 0x3A0
 * @note Match: 100%
 *
 * Whether a sweep from `from` to `to`, `radius` thick, touches any node near
 * `actor`. The nodes whose bounds overlap `actor`'s own box (padded by
 * kCollisionQueryPad, mask 4) are walked, `actor` skipped, and each tested by what
 * it is: a render slot with static mesh records against the mesh
 * (TestSweepVsStaticMeshEntry); a face node, or a node with face meshes
 * flagged 0x20, against its faces (TestSegmentVsFaceNode); otherwise by its
 * shape kind - a box (the points taken into its frame must be within
 * `radius` of its extents), a sphere (the node's distance from `to`
 * within its scaled shape radius plus `radius`) or a capsule
 * (TestSegmentVsCapsuleNode). The first node touched goes to `hitNode`.
 */
s32 FindNodeHitBySweep(Actor *actor, Actor **hitNode, Vec *from, Vec *to, f32 radius) {
    SweepQueryContext sweep;
    Mtx44 mtx;
    f32 box[2][3];
    Actor *node;
    ShapeRecord *mesh;

    box[0][0] = actor->pos.x + actor->extentMin.x - kCollisionQueryPad;
    box[0][1] = actor->pos.y + actor->extentMin.y - kCollisionQueryPad;
    box[0][2] = actor->pos.z + actor->extentMin.z - kCollisionQueryPad;
    box[1][0] = actor->pos.x + actor->extentMax.x + kCollisionQueryPad;
    box[1][1] = actor->pos.y + actor->extentMax.y + kCollisionQueryPad;
    box[1][2] = actor->pos.z + actor->extentMax.z + kCollisionQueryPad;

    node = QueryCollisionTreeRange(g_scene->poolNodeListHead, box[0], box[1], 4);
    if (node == NULL) {
        return 0;
    }

    sweep.self = actor;
    sweep.threshold = radius;
    sweep.srcPoints[0] = *from;
    sweep.srcPoints[1] = *to;
    sweep.winnerNode = NULL;
    sweep.bestFraction = kCollisionFltMax;
    SubVec(&sweep.delta0, to, from);

    for (; node != NULL; node = node->listNext) {
        if (node == actor) {
            continue;
        }
        if (node->type == ACTOR_TYPE_RENDER_SLOT && (((RenderSlotExtraData *) node->extraData)->link->flags & 1)) {
            if (TestSweepVsStaticMeshEntry(&sweep, node, ((RenderSlotExtraData *) node->extraData)->link)) {
                *hitNode = node;
                return 1;
            }
            continue;
        }
        if (node->flags & ACTOR_FLAG_TABLE_ENTRY) {
            continue;
        }
        if (node->flags & ACTOR_FLAG_FACE) {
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
        switch (node->flags & ACTOR_FLAG_SHAPE_KIND_MASK) {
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
            /* Inline copy of GetActorShape: calling it changes this function's code. */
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

/**
 * @note Address: 0x800B6FE0
 * @note Size: 0x348
 * @note Match: 100%
 *
 * Collects every `Actor` within `threshold` of the segment from
 * `actor`'s own cached position (`actor+0x38`, the same AABB-shaped
 * record layout as `Actor` itself - `extentMin`@0x20/`extentMax`@0x2c/
 * `pos`@0x38) to `*pos`, returning them spliced into a singly-linked
 * result list via each node's own `listNext` field (same convention as
 * every other search in this cluster).
 *
 * Builds an axis-aligned query box from `actor`'s own `pos +/- extentMin/
 * extentMax`, padded by `threshold * kSweepTwo` on every axis, and
 * range-queries the world octree (`g_scene->poolNodeListHead`) via
 * the `QueryCollisionTreeRange` (mask `0x104`). Walks the
 * returned candidate chain (NOT the octree's own sibling `next` - the
 * `listNext` field QueryCollisionTreeRange already spliced), skipping
 * `actor`'s own node (pointer-identity self-exclusion) and any node with
 * `ACTOR_FLAG_TABLE_ENTRY` set.
 *
 * Fills a SweepQueryContext (the whole 0x160-byte record the segment
 * tests take; an earlier cut reserved only 0xD0 bytes) once up front,
 * then per candidate:
 *   - `ACTOR_FLAG_FACE` nodes: `TestSegmentVsFaceNode(record,
 *     node, NULL)` (uses `node`'s own shape).
 *   - otherwise, looks up `node`'s face mesh chain via
 *     `GetShapeTableFaceMeshes(g_scene->shapeTable, node->
 *     shapeIndex)`; if one exists, walks it (`faceMesh.next`),
 *     testing each mesh whose flags have bit `0x20` set via
 *     `TestSegmentVsFaceNode(record, node, mesh)`, stopping at the first
 *     hit.
 *   - otherwise dispatches on `node->flags & 3` (same box/quad(0-1),
 *     sphere(2), capsule(3) convention as `TestVerticalProbeVsActor`):
 *     types 0/1 build `node`'s world-to-local matrix and transform the
 *     stashed point pair into `record+0xb8`/`record+0xc4`, then test
 *     whether the local-space `*pos` point (posB, `record+0xc4`) falls
 *     within `node`'s own `extentMin/extentMax` padded by `threshold` on
 *     each axis (a simple point-vs-padded-AABB test, `posA`/`actor->pos`
 *     is transformed too but never read back); type 3 forwards straight
 *     to `TestSegmentVsCapsuleNode`; type 2 runs the same inline
 *     `radius*node->scale.x + threshold` XZ-distance sphere test as this
 *     cluster's other type-2 branches (`TestVerticalProbeVsActor`),
 *     using the node's own world `pos`/point B directly (no local-space
 *     transform needed for a sphere).
 *
 * On any hit, splices `node` onto the accumulating result list (via
 * `listNext`) and continues to the next candidate (no early return -
 * every matching candidate in the queried box is collected).
 *
 * The pad is written out in each bound, and added before the position on
 * the max side; a shared `pad` local or `+ pad` last moves kSweepTwo and the
 * sums into other registers.
 */
Actor *CollectActorsAlongSweep(Actor *actor, Vec *pos, f32 threshold) {
    f32 box[2][3];
    Actor *node;
    Actor *result;
    Mtx44 mtx;
    SweepQueryContext record;

    box[0][0] = actor->pos.x + actor->extentMin.x - kSweepTwo * threshold;
    box[0][1] = actor->pos.y + actor->extentMin.y - kSweepTwo * threshold;
    box[0][2] = actor->pos.z + actor->extentMin.z - kSweepTwo * threshold;
    box[1][0] = kSweepTwo * threshold + (actor->pos.x + actor->extentMax.x);
    box[1][1] = kSweepTwo * threshold + (actor->pos.y + actor->extentMax.y);
    box[1][2] = kSweepTwo * threshold + (actor->pos.z + actor->extentMax.z);

    node = QueryCollisionTreeRange(g_scene->poolNodeListHead, box[0], box[1], 0x104);
    if (node == NULL) {
        return NULL;
    }

    result = NULL;
    record.self = actor;
    record.threshold = threshold;
    record.srcPoints[0] = actor->pos;
    record.srcPoints[1] = *pos;
    record.winnerNode = NULL;
    record.bestFraction = kCollisionFltMax;
    SubVec(&record.delta0, pos, &actor->pos);

    while (node != NULL) {
        Actor *next = node->listNext;
        s32 hit = 0;

        if (node != actor) {
            if (node->flags & ACTOR_FLAG_TABLE_ENTRY) {
                /* excluded entirely */
            } else if (node->flags & ACTOR_FLAG_FACE) {
                hit = TestSegmentVsFaceNode(&record, node, NULL);
            } else {
                ShapeRecord *mesh = GetShapeTableFaceMeshes(g_scene->shapeTable, node->shapeIndex);

                if (mesh != NULL) {
                    do {
                        if (mesh->flags & 0x20) {
                            hit = TestSegmentVsFaceNode(&record, node, mesh);
                        }
                        mesh = mesh->faceMesh.next;
                    } while (hit == 0 && mesh != NULL);
                } else {
                    switch (node->flags & ACTOR_FLAG_SHAPE_KIND_MASK) {
                    case 0:
                    case 1:
                        BuildNodeWorldToLocalMtx(mtx, node);
                        TransformPoints(mtx, record.transformedPoints, record.srcPoints, 2);
                        hit = SweepEndWithinBox(node, &record);
                        break;
                    case 3:
                        hit = TestSegmentVsCapsuleNode(&record, node);
                        break;
                    case 2: {
                        ShapeRecord *shape = GetActorShape(node);
                        f32 paddedRadius = shape->radius * node->scale.x + record.threshold;

                        hit = (SquareDistVec(&node->pos, &record.srcPoints[1]) < paddedRadius * paddedRadius) ? 1 : 0;
                        break;
                    }
                    }
                }
            }
            if (hit) {
                node->listNext = result;
                result = node;
            }
        }
        node = next;
    }

    return result;
}

/**
 * @note Address: 0x800B6D94
 * @note Size: 0x24C
 * @note Match: 100%
 *
 * Tests whether the point `pos`, padded by `threshold`, touches `node`.
 * Fills the shared segment record (self, threshold, the segment from
 * self's position at +0x38 to `pos`) that TestSegmentVsFaceNode and
 * TestSegmentVsCapsuleNode read, then:
 * - flag 0x80 (a face node): `TestSegmentVsFaceNode((SweepQueryContext *) record, node, NULL)`.
 * - a face mesh chain (`GetShapeTableFaceMeshes`): tests each
 *   mesh flagged 0x20 with `TestSegmentVsFaceNode((SweepQueryContext *) record, node, mesh)`,
 *   returning 1 on the first hit and 0 when none hits. Unlike
 *   PushSweepEndOutOfNode, a failed walk never falls through to the type tests.
 * - otherwise, by the 2-bit type in `flags`:
 *   - 0/1 (box): transforms the segment into node space
 *     (BuildNodeWorldToLocalMtx + TransformPoints) and tests `pos`'s
 *     local position against the extents, padded by `threshold`.
 *   - 2 (sphere): `|node->pos - pos|^2 < (radius * node->scale.x +
 *     threshold)^2`, with `radius` the node's shape's.
 *   - 3 (capsule): `TestSegmentVsCapsuleNode((SweepQueryContext *) record, node)`.
 */
s32 TestPointVsActor(Actor *actor, Actor *node, Vec *pos, f32 threshold) {
    /* The full 0x160-byte record ResolveActorSweepCollision uses; retail's
     * 0x1C0-byte frame only fits that size, though this function touches
     * no more than +0xCF of it. Filled through a byte view: as a
     * SweepQueryContext the threshold store schedules earlier than retail's. */
    u8 record[0x160] __attribute__((aligned(4)));
    ShapeRecord *mesh;

    *(void **) (record + 0x00) = actor;
    *(f32 *) (record + 0x04) = threshold;
    /* The segment from the actor's position to `pos`, read by both segment
     * tests and by the box case's TransformPoints. */
    *(Vec *) (record + 0x28) = actor->pos;
    *(Vec *) (record + 0x34) = *pos;
    *(s32 *) (record + 0x08) = 0;
    *(f32 *) (record + 0x0c) = kCollisionFltMax;
    *(f32 *) (record + 0x10) = kSegmentIntersectZero;
    *(f32 *) (record + 0x14) = kSegmentIntersectZero;
    *(f32 *) (record + 0x18) = kSegmentIntersectZero;

    if (node->flags & 0x80) {
        return TestSegmentVsFaceNode((SweepQueryContext *) record, node, NULL);
    }

    mesh = GetShapeTableFaceMeshes(g_scene->shapeTable, node->shapeIndex);
    if (mesh != NULL) {
        do {
            if ((mesh->flags & 0x20) &&
                TestSegmentVsFaceNode((SweepQueryContext *) record, node, mesh) != 0) {
                return 1;
            }
            mesh = mesh->faceMesh.next;
        } while (mesh != NULL);
    } else {
        switch (node->flags & 3) {
        case 0:
        case 1: {
            Mtx44 mtx;
            /* Transforms both segment endpoints into +0xB8/+0xC4; only
             * `pos`'s local position is tested. */
            Vec *localPos = (Vec *) (record + 0xc4);

            BuildNodeWorldToLocalMtx(mtx, node);
            TransformPoints(mtx, record + 0xb8, record + 0x28, 2);

            if ((localPos->x + *(f32 *) (record + 0x04)) < node->extentMin.x ||
                (localPos->x - *(f32 *) (record + 0x04)) > node->extentMax.x ||
                (localPos->y + *(f32 *) (record + 0x04)) < node->extentMin.y ||
                (localPos->y - *(f32 *) (record + 0x04)) > node->extentMax.y ||
                (localPos->z + *(f32 *) (record + 0x04)) < node->extentMin.z ||
                (localPos->z - *(f32 *) (record + 0x04)) > node->extentMax.z) {
                return 0;
            }
            return 1;
        }
        case 3:
            return TestSegmentVsCapsuleNode((SweepQueryContext *) record, node);
        case 2: {
            ShapeRecord *shape = GetActorShape(node);
            f32 distSq = SquareDistVec(&node->pos, (Vec *) (record + 0x34));
            f32 radius = shape->radius * node->scale.x + *(f32 *) (record + 0x04);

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

/**
 * @note Address: 0x800B6A0C
 * @note Size: 0x388
 * @note Match: 99.91% (fuzzy) 4 (objcmp) 4 (rawdiff) equivalent
 *
 * Tests the segment in `rec` (transformedPoints, in `node`'s local space)
 * against a collision face mesh: `node`'s own shape, or `shape` when it is
 * one of a shape table entry's face meshes. Every face is tested
 * (SegmentHitsFace); a hit makes `node` the record's winner. Returns
 * whether any face was hit.
 *
 * NonMatching: float register numbering only. Initializing `hit` in the
 * loop header after `i` is what gives retail's integer registers.
 */
s32 TestSegmentVsFaceNode(SweepQueryContext *rec, Actor *node, ShapeRecord *shape) {
    AlignedMtx44 mtx;
    Vec *vertices;
    Vec *faceNormal;
    u16 *face;
    s32 i;
    s32 hit;

    if (shape == NULL) {
        shape = GetActorShape(node);
    }

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, rec->transformedPoints, rec->srcPoints, 2);
    SubVec(&rec->delta, &rec->transformedPoints[1], &rec->transformedPoints[0]);

    if (!ClipSegmentAgainstAabbPlanes(node, rec->transformedPoints, &rec->transformedPoints[1])) {
        return 0;
    }

    vertices = shape->faceMesh.vertices;
    faceNormal = vertices + shape->faceMesh.vertexCount;
    face = (u16 *) (faceNormal + shape->faceMesh.normalCount);

    for (i = 0, hit = 0; i < shape->faceMesh.faceCount; i++) {
        if (SegmentHitsFace(rec, vertices, face, faceNormal)) {
            rec->winnerNode = node;
            hit = 1;
        }

        face += face[0] + 1;
        faceNormal++;
    }

    return hit != 0;
}

/**
 * @note Address: 0x800B66E0
 * @note Size: 0x32C
 * @note Match: 99.51% (fuzzy) 10 (objcmp) 10 (rawdiff) equivalent
 *
 * Tests a segment (`rec->transformedPoints`, see ResolveActorSweepCollision's
 * doc comment for this shared layout) against `node`'s own
 * capsule shape (a vertical cylinder with 2 flat disk caps at local
 * Y=`extentMax.y` (top) and Y=`extentMin.y` (bottom), radius from the
 * same `g_scene->0x4c` shape table lookup used throughout this
 * cluster). Dispatched from TestPointVsActor's own
 * type-3 (capsule) case.
 *
 * Builds `node`'s world-to-local matrix (BuildNodeWorldToLocalMtx) and transforms the
 * cached segment endpoints into `record+0xb8`/`record+0xc4` (posA/posB,
 * now in `node`-local space - X/Z distances below are relative to the
 * capsule's own central axis at local X=Z=0).
 *
 * Early-out: rejects immediately if both endpoints sit entirely above
 * the top cap's own padded Y-band (`extentMax.y - kCapBandSlack`) or
 * entirely below the bottom cap (`extentMin.y`).
 *
 * Two near-identical ray-vs-plane tests follow (algebraically
 * equivalent to a closed-form parametric plane intersection,
 * `t = (planeY - posA.y) / segDelta.y`, once `kBottomCapNormalY`'s role as a
 * sign-flip constant is accounted for):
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
 * The Y bounds of the final containment test are inclusive.
 *
 * Each cap plane is filled in place, x, y, z, d, before CrossesPlane; a
 * shared helper taking the height as an argument negates it too early.
 *
 * NonMatching, equivalent to retail: register numbering only.
 */
s32 TestSegmentVsCapsuleNode(SweepQueryContext *rec, void *node) {
    Actor *n = (Actor *) node;
    AlignedMtx44 mtx;
    f32 threshold;
    f32 radiusPlusThresh;
    f32 radiusSq;
    Vec hit;
    Vec delta;
    Plane plane;
    f32 endY;

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, rec->transformedPoints, rec->srcPoints, 2);

    endY = rec->transformedPoints[1].y;
    threshold = rec->threshold;
    if (((endY - threshold) > n->extentMax.y - kCapBandSlack && (rec->transformedPoints[0].y - threshold) > n->extentMax.y - kCapBandSlack) ||
        ((endY + threshold) < n->extentMin.y && (rec->transformedPoints[0].y + threshold) < n->extentMin.y)) {
        return 0;
    }

    SubVec(&delta, &rec->transformedPoints[1], &rec->transformedPoints[0]);
    /* Inline copy of GetActorShape: calling it changes this function's code. */
    radiusPlusThresh = g_scene->shapeTable->entries[n->shapeIndex].shape->radius + threshold;

    radiusSq = radiusPlusThresh * radiusPlusThresh;

    plane.normal.x = kSegmentIntersectZero;
    plane.normal.y = kSegmentIntersectOne;
    plane.normal.z = kSegmentIntersectZero;
    plane.d = -n->extentMax.y;
    if (CrossesPlane(&plane, &delta, &rec->transformedPoints[0], &hit) &&
        LengthSqXZ(hit.x, hit.z) < radiusSq) {
        return 1;
    }

    plane.normal.x = kSegmentIntersectZero;
    plane.normal.y = kBottomCapNormalY;
    plane.normal.z = kSegmentIntersectZero;
    plane.d = n->extentMin.y;
    if (CrossesPlane(&plane, &delta, &rec->transformedPoints[0], &hit) &&
        LengthSqXZ(hit.x, hit.z) < radiusSq) {
        return 1;
    }

    if (DotVec(&rec->transformedPoints[1], &rec->transformedPoints[1]) < radiusSq) {
        f32 posBy = rec->transformedPoints[1].y;

        if (posBy <= n->extentMax.y && posBy >= n->extentMin.y) {
            return 1;
        }
    }

    return 0;
}

/**
 * @note Address: 0x800B60C8
 * @note Size: 0x618
 * @note Match: 100%
 *
 * Fills `query->hits` with the nodes of the scene that touch the query's
 * oriented box (the extent `frameMin`..`frameMax` in the frame of `axes` at
 * `origin`), linked through listNext, and returns whether there are any.
 * The candidates are the nodes whose bounds overlap `boxMin`..`boxMax`; the
 * box is turned into its eight world-space corners (`frameCorners`) and each
 * candidate is tested by what it is: a face node or a node with face meshes
 * flagged 0x20 against its box or the mesh's, a box node
 * (TestAabbAgainstFrustum, and the mesh version), a capsule against the
 * corners (TestSphereVsOrientedBoxNode), a sphere by the distance from its
 * position in the query frame to the box (TestPointWithinScaledRadiusOfAabb).
 */
s32 CollectSweepQueryNodes(SweepQuery *query) {
    Actor *node;
    Actor *hit;
    ShapeRecord *mesh;
    f32 (*toWorld)[4] = query->toWorld;
    f32 (*axes)[3] = query->axes;

    query->hits = NULL;
    node = QueryCollisionTreeRange(g_scene->poolNodeListHead, &query->boxMin.x, &query->boxMax.x, 4);
    if (node == NULL) {
        return 0;
    }
    toWorld[0][0] = axes[0][0];
    toWorld[0][1] = axes[0][1];
    toWorld[0][2] = axes[0][2];
    toWorld[0][3] = kSegmentIntersectZero;
    toWorld[1][0] = axes[1][0];
    toWorld[1][1] = axes[1][1];
    toWorld[1][2] = axes[1][2];
    toWorld[1][3] = kSegmentIntersectZero;
    toWorld[2][0] = axes[2][0];
    toWorld[2][1] = axes[2][1];
    toWorld[2][2] = axes[2][2];
    toWorld[2][3] = kSegmentIntersectZero;
    toWorld[3][0] = query->origin.x;
    toWorld[3][1] = query->origin.y;
    toWorld[3][2] = query->origin.z;
    toWorld[3][3] = kSegmentIntersectOne;
    BuildSweepQueryCorners(query);
    TransformPoints(query->toWorld, query->frameCorners, query->frameCorners, 8);

    while (node != NULL) {
        hit = NULL;
        if (!(node->flags & ACTOR_FLAG_TABLE_ENTRY)) {
            if (node->flags & ACTOR_FLAG_FACE) {
                if (TestAabbAgainstFrustum(node, query->frameCorners)) {
                    hit = node;
                }
            } else {
                mesh = GetShapeTableFaceMeshes(g_scene->shapeTable, node->shapeIndex);
                if (mesh != NULL) {
                    do {
                        if ((mesh->flags & 0x20) && TestCornersAgainstBounds(node, query->frameCorners, &mesh->min, &mesh->max)) {
                            hit = node;
                            break;
                        }
                        mesh = mesh->faceMesh.next;
                    } while (mesh != NULL);
                } else {
                    switch (node->flags & ACTOR_FLAG_SHAPE_KIND_MASK) {
                    case 0:
                    case 1:
                        if (TestAabbAgainstFrustum(node, query->frameCorners)) {
                            hit = node;
                        }
                        break;
                    case 3:
                        if (TestSphereVsOrientedBoxNode(node, query->frameCorners)) {
                            hit = node;
                        }
                        break;
                    case 2:
                        BuildSweepQueryToLocal(query, (f32 *) query->toLocal, kSegmentIntersectZero, kSegmentIntersectOne);
                        if (TestPointWithinScaledRadiusOfAabb(node, &query->frameMin, query->toLocal)) {
                            hit = node;
                        }
                        break;
                    }
                }
            }
        }
        node = node->listNext;
        if (hit != NULL) {
            hit->listNext = query->hits;
            query->hits = hit;
        }
    }
    return query->hits != NULL;
}

/**
 * @note Address: 0x800B5FF0
 * @note Size: 0xD8
 * @note Match: 100%
 *
 * `node`'s own AABB (extentMin at +0x20, extentMax at +0x2c - confirmed by
 * cross-referencing this function's 6 plane-distance patches against
 * g_nodeInsidePlanes's real fixed normal directions) defines 6 half-space culling
 * planes. Builds a matrix from `node` via BuildNodeWorldToLocalMtx,
 * transforms 8 points read from `corners` through it via TransformPoints, then
 * tests each transformed point against all 6 planes
 * (ComputePointPlaneOutcode) and AND-reduces the per-point "outside" bitmasks
 * together - the classic "AABB entirely outside a single plane" frustum-cull
 * test. Returns 1 (potentially visible) if no single plane rejected every
 * point, 0 (culled) otherwise. Sibling of
 * BuildAabbCorners/TestSphereVsOrientedBoxNode in the same
 * previously-unclaimed 33-function cluster - `corners` is presumably an
 * already-built 8-corner point array (0x60 bytes) like BuildAabbCorners
 * produces.
 */
s32 TestAabbAgainstFrustum(Actor *node, Vec *corners) {
    AlignedMtx44 mtx;
    f32 pts[8][3];
    s32 i;
    s32 mask;

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, pts, corners, 8);

    g_nodeInsidePlanes[0].dist = -node->extentMin.x;
    g_nodeInsidePlanes[1].dist = node->extentMax.z;
    g_nodeInsidePlanes[2].dist = node->extentMax.x;
    g_nodeInsidePlanes[3].dist = -node->extentMin.z;
    g_nodeInsidePlanes[4].dist = node->extentMax.y;
    g_nodeInsidePlanes[5].dist = -node->extentMin.y;

    mask = 0x3f;
    for (i = 0; i < 8; i++) {
        mask &= ComputePointPlaneOutcode(pts[i], 6, (Plane *) g_nodeInsidePlanes);
    }

    return mask == 0;
}

/* Whether the edge from `a` to `b` (in a capsule's frame) comes within
 * `radiusSq` (squared) of the capsule's axis in XZ. An edge wholly below
 * `bottom` or wholly above `top` never does. */
static inline BOOL EdgeNearAxisXZ(Vec *a, Vec *b, f32 bottom, f32 top, f32 radiusSq) {
    Vec delta;
    f32 lenSq;
    f32 t;
    f32 distSq;

    if (a->y < bottom && b->y < bottom) {
        return FALSE;
    }
    if (a->y > top && b->y > top) {
        return FALSE;
    }
    SubVecXZ(&delta, b, a);
    lenSq = LengthSqXZ(delta.x, delta.z);
    if (lenSq < kSegmentIntersectEpsilon) {
        distSq = LengthSqXZ(a->x, a->z);
    } else {
        /* Artificial: the volatile read makes delta.x a reload, as retail's is. */
        t = *(volatile f32 *) &delta.x * a->x;
        t = delta.z * a->z + t;
        t = -t;
        if (t <= kSegmentIntersectZero) {
            distSq = LengthSqXZ(a->x, a->z);
        } else if (t >= lenSq) {
            distSq = LengthSqXZ(b->x, b->z);
        } else {
            f32 inverseLength = ComputeXZInverseDistance(&delta.x);
            f32 cross = -delta.z * a->x + delta.x * a->z;

            distSq = cross * inverseLength;
            distSq = distSq * distSq;
        }
    }
    return (distSq > radiusSq) ? FALSE : TRUE;
}

/* The side of the XZ origin relative to the edge from `a` to `b`: negative
 * when the origin is to its left. */
static inline f32 OriginSideOfEdgeXZ(Vec *a, Vec *b) {
    f32 dx = b->x - a->x;
    f32 dz = b->z - a->z;

    return a->x * dz + -a->z * dx;
}

/**
 * @note Address: 0x800B5C60
 * @note Size: 0x390
 * @note Match: 98.86% (fuzzy) 25 (objcmp) 25 (rawdiff) equivalent
 *
 * Whether the capsule node `node` touches the box with the eight world-space
 * corners `corners`. The corners are moved into the node's frame; the box
 * touches when one of its 12 edges (g_boxEdgePairs) passes within the
 * capsule's radius of its axis between the node's bottom and top, or when
 * the axis passes through one of its 6 faces (g_boxFaceTriangles) between
 * the bottom and top.
 *
 * The edge projection reads delta.x through a volatile pointer (Artificial):
 * retail reloads it there, and nothing else found does that alone.
 *
 * Equivalent: the floating-point registers are numbered differently.
 * delta lives on the stack (SubVecXZ's asm stores it,
 * ComputeXZInverseDistance takes its address). delta.x, at offset 0, is read
 * as the variable itself: MWCC substitutes that read for LengthSqXZ's x and
 * CSE reuses it in `t`. delta.z is a load through an address held in
 * LengthSqXZ's z parameter, and retail keeps it too. A call or pointer store
 * before `t` reloads both; `delta.x = delta.x;` reloads only x but leaves a
 * store. Tried without effect: LengthSqXZ bodies (in place, `return` forms,
 * swapped or extra parameters), the length written out or through pointer
 * helpers (loses the fmadds; a `Vec *` LengthSqXZ for the a/b distances
 * renumbers better but loses it too), projection operand/term orders and helpers
 * taking &delta, every order of the four locals, the assignment inside the
 * condition, and restructured branches.
 */
s32 TestSphereVsOrientedBoxNode(Actor *node, Vec *corners) {
    ShapeRecord *shape = GetActorShape(node);
    f32 radiusSq = shape->radius * shape->radius;
    AlignedMtx44 mtx;
    Vec pts[8];
    Plane plane;
    s32 i;

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, pts, corners, 8);
    for (i = 0; i < 12; i++) {
        if (EdgeNearAxisXZ(&pts[g_boxEdgePairs[i].v0], &pts[g_boxEdgePairs[i].v1], node->extentMin.y, node->extentMax.y, radiusSq)) {
            return 1;
        }
    }
    for (i = 0; i < 6; i++) {
        Vec *v0 = &pts[g_boxFaceTriangles[i].v0];
        Vec *v1 = &pts[g_boxFaceTriangles[i].v1];
        Vec *v2 = &pts[g_boxFaceTriangles[i].v2];
        Vec *v3 = &pts[g_boxFaceTriangles[i].v3];
        f32 denom;
        f32 t;

        ComputeTriangleNormal(&plane.normal, v0, v1, v2);
        plane.d = -DotVec(v0, &plane.normal);
        denom = plane.normal.y * (node->extentMax.y - node->extentMin.y);
        if (fabsf(denom) < kSegmentIntersectEpsilon) {
            continue;
        }
        t = -(plane.normal.y * node->extentMin.y + plane.d) / denom;
        if (t <= kSegmentIntersectZero || t >= kSegmentIntersectOne) {
            continue;
        }
        if (OriginSideOfEdgeXZ(v0, v1) < kSegmentIntersectZero && OriginSideOfEdgeXZ(v1, v2) < kSegmentIntersectZero
            && OriginSideOfEdgeXZ(v2, v3) < kSegmentIntersectZero && OriginSideOfEdgeXZ(v3, v0) < kSegmentIntersectZero) {
            return 1;
        }
    }
    return 0;
}

/* One retail unit (fused from TestPointWithinScaledRadiusOfAabb, TestSphereVsOrientedBoxNode and
 * TestAabbAgainstFrustum, which CollectSweepQueryNodes inlines or calls). */

/**
 * @note Address: 0x800B5B54
 * @note Size: 0x10C
 * @note Match: 100%
 *
 * `actor`'s shape's radius, scaled by `actor->scale.x`, is the test radius.
 * Computes a world position via `TransformPoint(&pos, &actor->pos, mtx)` (`mtx` forwarded
 * straight through - dead here otherwise, per DrawItemListSetup.c/
 * RenderSlotItems.c's confirmed 3-arg TransformPoint signature), then for
 * each of pos.x/y/z clamps against `aabb`'s min corner (+0x0/+0x4/+0x8) and
 * max corner (+0xc/+0x10/+0x14) - classic point-to-AABB clamped squared
 * distance - and returns whether the accumulated squared distance is
 * within radius^2. 0.0f is both the axis-clamp threshold and the sum's
 * initial value.
 */
s32 TestPointWithinScaledRadiusOfAabb(Actor *actor, Vec *aabb, Mtx44 mtx) {
    f32 *box = &aabb->x;
    ShapeTable *table = g_scene->shapeTable;
    u16 idx = actor->shapeIndex;
    ShapeRecord *shape = table->entries[idx].shape;
    f32 radius = shape->radius;
    f32 pos[3];
    f32 sum;
    f32 d;

    radius *= actor->scale.x;
    TransformPoint(pos, &actor->pos, mtx);

    sum = kSegmentIntersectZero;

    d = pos[0] - box[0];
    if (d < kSegmentIntersectZero || (d = pos[0] - box[3], d > kSegmentIntersectZero)) {
        sum = d * d + sum;
    }

    d = pos[1] - box[1];
    if (d < kSegmentIntersectZero || (d = pos[1] - box[4], d > kSegmentIntersectZero)) {
        sum = d * d + sum;
    }

    d = pos[2] - box[2];
    if (d < kSegmentIntersectZero || (d = pos[2] - box[5], d > kSegmentIntersectZero)) {
        sum = d * d + sum;
    }

    if (sum >= radius * radius) {
        return 0;
    }
    return 1;
}

/**
 * @note Address: 0x800B5A94
 * @note Size: 0xC0
 * @note Match: 100%
 *
 * Whether the segment from `start` by `delta` crosses `plane` from its front:
 * `delta` must head into the plane (its dot with the normal is negative and
 * not within the epsilon of zero) and reach it before its end. The crossing
 * point goes to `hit` when that is not NULL. Each threshold is assigned in
 * C to the asm block's register just before the block that compares with
 * it, so MWCC loads it from the shared literal pool as retail does (taking
 * the constant's address instead emits a second copy of it).
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
s32 SegmentHitsPlane(register Plane *plane, register Vec *start, register Vec *delta, register Vec *hit) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7;
    register s32 result;

    {
        ps_0 = kSegmentIntersectEpsilon;
        /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_4, 0(delta), 0, 0
            psq_l    ps_3, 0(plane), 0, 0
            psq_l    ps_1, 8(delta), 1, 0
            ps_mul   ps_4, ps_4, ps_3
            psq_l    ps_2, 8(plane), 1, 0
            PS_DOT_MADD_SUM0(ps_4, ps_1, ps_4, ps_1, ps_2)
            ps_abs   ps_1, ps_4
            fcmpo    cr0, ps_1, ps_0
            bge      pass_lower_bound
            li       r3, 0
            mr       result, r3
            b        done
        pass_lower_bound:
        }
#endif // clang-format on
    }

    {
        ps_1 = kSegmentIntersectZero;
        /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
        ASM {
            fcmpo    cr0, ps_4, ps_1
            ble      pass_upper_bound
            li       r3, 0
            mr       result, r3
            b        done
        pass_upper_bound:
            psq_l    ps_6, 0(start), 0, 0
            psq_l    ps_5, 8(start), 1, 0
            ps_mul   ps_6, ps_6, ps_3
            lfs      ps_0, 0xc(plane)
            PS_DOT_MADD_SUM0(ps_6, ps_5, ps_6, ps_5, ps_2)
            fadds    ps_0, ps_0, ps_6
            fneg     ps_0, ps_0
            fdivs    ps_7, ps_0, ps_4
            fcmpo    cr0, ps_7, ps_1
            cror     2, 0, 2
            beq      no_intersection
        }
#endif // clang-format on
    }

    {
        ps_0 = kSegmentIntersectOne;
        /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
        ASM {
            fcmpo    cr0, ps_7, ps_0
            cror     2, 1, 2
            bne      have_ratio
        no_intersection:
            li       r3, 0
            mr       result, r3
            b        done
        have_ratio:
            cmplwi   hit, 0
            beq      no_output
            psq_l    ps_3, 0(delta), 0, 0
            psq_l    ps_1, 0(start), 0, 0
            psq_l    ps_2, 8(delta), 1, 0
            psq_l    ps_0, 8(start), 1, 0
            ps_madds0 ps_3, ps_3, ps_7, ps_1
            ps_madds0 ps_2, ps_2, ps_7, ps_0
            psq_st   ps_3, 0(hit), 0, 0
            psq_st   ps_2, 8(hit), 1, 0
        no_output:
            li       r3, 1
            mr       result, r3
        }
#endif // clang-format on
    }

done:
    return result;
}

/**
 * @note Address: 0x800B5674
 * @note Size: 0x420
 * @note Match: 97.58% (fuzzy) 48 (objcmp) 48 (rawdiff) equivalent
 *
 * Right after ResolveActorSweepCollision's own driver. Walks a singly-linked list
 * of shape nodes (`listHead`, each via its own `+4` "next" field), and for
 * every node whose world AABB overlaps `outList`'s own query box
 * (`outList->0x10/0x14/0x18` min, `outList->0x1c/0x20/0x24` max) AND
 * whose segment `(segA, segB)` survives a 4-pass Cyrus-Beck-style
 * plane clip, prepends the node onto `outList` (via the node's own,
 * separate `+0x1c` "output next" field - a different field than the
 * `+4` field used to walk the input list). Returns whether `outList`
 * ended up with anything in it.
 *
 * 1. Per node: re-derives its transform (`BuildNodeLocalToWorldMtx`). If flag bit
 *    `0x08000000` is set, builds its 8 world-space AABB corners via
 *    `BuildAabbCorners(node->0x20, node->0x2c, mtx)` (rotation-aware).
 *    Otherwise builds the same 8 corners directly from
 *    `node->0x20.../0x2c...` (min/max) offset by `node->0x38/0x3c/0x40`
 *    (position) with no rotation - confirmed identical corner-ordering
 *    math to BuildAabbCorners, just inlined without the matrix.
 * 2. Reduces the 8 corners to a min/max box (AccumulateCornerExtents, the
 *    paired-single ps_sel running min/max shared with ResolveNodeAabb), seeded
 *    from `kCollisionFltMax`/`kCollisionNegFltMax`. Skips the node outright if this
 *    box doesn't overlap `outList`'s own query box (3-axis AABB overlap).
 * 3. On overlap, copies `segA`/`segB` into local working points and
 *    stashes the box's max-Z/max-X/min-Z/min-X into `g_clipPlaneNormals`'s 4
 *    rows (`+0xc/+0x1c/+0x2c/+0x3c`), then runs up to 4 passes of a
 *    plane-vs-segment clip. Retail's pass reads only row 0's normal and
 *    reuses the live max-Z value as the plane's `d` term every pass (the
 *    other three stashed values are not read here); this is preserved as
 *    observed. Each pass classifies each working point as inside/outside
 *    the plane (`d + dot(normal, point) >= 0`). Both outside -> the whole
 *    segment is rejected, exiting without counting this pass. Both inside
 *    -> counts the pass. Split -> solves the clip fraction
 *    `t = sideA / (dotA - dotB)`, replaces whichever point was outside
 *    with the lerp toward the other (x and z only), then counts the pass.
 *    Accepted only if all 4 passes were counted.
 *
 * NonMatching: AccumulateCornerExtents's min and max pairs land in f5/f6
 * where retail has f6/f5, and the clip loop's floating-point registers are
 * numbered differently.
 */
s32 CollectAabbNodesAlongClippedSegment(SweepQuery *outList, Actor *listHead, f32 *segA, f32 *segB) {
    SweepQuery *out = outList;
    Actor *node;
    f32 corners[8][3];
    AlignedMtx44 mtx;
    Vec boxMin;
    Vec boxMax;

    out->hits = NULL;

    for (node = listHead; node != NULL; node = node->next) {
        BuildNodeLocalToWorldMtx(mtx.m, node);

        if (node->flags & ACTOR_FLAG_ROTATED) {
            BuildAabbCorners(corners, (f32 *) &node->extentMin, (f32 *) &node->extentMax, mtx.m);
        } else {
            AddVec(&boxMin, &node->extentMin, &node->pos);
            AddVec(&boxMax, &node->extentMax, &node->pos);

            corners[0][0] = boxMin.x; corners[0][1] = boxMax.y; corners[0][2] = boxMax.z;
            corners[1][0] = boxMax.x; corners[1][1] = boxMax.y; corners[1][2] = boxMax.z;
            corners[2][0] = boxMax.x; corners[2][1] = boxMax.y; corners[2][2] = boxMin.z;
            corners[3][0] = boxMin.x; corners[3][1] = boxMax.y; corners[3][2] = boxMin.z;
            corners[4][0] = boxMin.x; corners[4][1] = boxMin.y; corners[4][2] = boxMax.z;
            corners[5][0] = boxMax.x; corners[5][1] = boxMin.y; corners[5][2] = boxMax.z;
            corners[6][0] = boxMax.x; corners[6][1] = boxMin.y; corners[6][2] = boxMin.z;
            corners[7][0] = boxMin.x; corners[7][1] = boxMin.y; corners[7][2] = boxMin.z;
        }

        boxMin.y = boxMin.x = boxMin.z = kCollisionFltMax;
        boxMax.y = boxMax.x = boxMax.z = kCollisionNegFltMax;
        AccumulateCornerExtents(&corners[0][0], &boxMin.x, &boxMax.x);

        if (!(out->boxMax.x < boxMin.x) && !(out->boxMin.x > boxMax.x) &&
            !(out->boxMax.y < boxMin.y) && !(out->boxMin.y > boxMax.y) &&
            !(out->boxMax.z < boxMin.z) && !(out->boxMin.z > boxMax.z)) {
            Vec pointA;
            Vec pointB;
            Plane *plane;
            s32 count = 0;
            s32 pass;

            pointA = *(Vec *) segA;
            pointB = *(Vec *) segB;

            g_clipPlaneNormals[0].d = boxMax.z;
            g_clipPlaneNormals[1].d = boxMax.x;
            g_clipPlaneNormals[2].d = boxMin.z;
            g_clipPlaneNormals[3].d = boxMin.x;

            plane = g_clipPlaneNormals;
            for (pass = 0; pass < 4; pass++) {
                f32 dotA = DotVec(&plane->normal, &pointA);
                s32 insideA = plane->d + dotA >= kSegmentIntersectZero;
                f32 dotB = DotVec(&plane->normal, &pointB);
                s32 insideB = plane->d + dotB >= kSegmentIntersectZero;

                if (!insideA && !insideB) {
                    break;
                }
                if (insideA != insideB) {
                    f32 t = (plane->d + dotA) / (dotA - dotB);

                    if (!insideA) {
                        pointA.z = pointA.z + t * (pointB.z - pointA.z);
                        pointA.x = pointA.x + t * (pointB.x - pointA.x);
                    } else {
                        pointB.z = pointA.z + t * (pointB.z - pointA.z);
                        pointB.x = pointA.x + t * (pointB.x - pointA.x);
                    }
                }
                count++;
            }

            if (count >= 4) {
                node->listNext = out->hits;
                out->hits = node;
            }
        }
    }

    return out->hits != NULL;
}

/* This cluster's real paired-single delta idiom (same family as
 * OpQueryShot's own ComputeVec4Delta): the x/y pair uses a real
 * W=0 paired psq_l/psq_st (both lanes are real, live data), while the z lane
 * uses W=1 (a single-element load/store, leaving the lane after z untouched
 * rather than reading/writing real memory there). Deliberately NOT factored
 * into one shared helper function here - retail disasm shows this file's 3
 * real occurrences each get a DIFFERENT instruction schedule (load/op order,
 * and interleaving with a neighboring call's own argument setup at the 3rd
 * site) even though the operation itself is identical, so each is transcribed
 * directly inline at its own call site instead (see
 * [[dont_macro_single_call_site]] - a shared function forces one fixed
 * instruction order at every call site, which would only match one of the 3
 * real occurrences). */

/* BuildNodeWorldAabbCorners(out, node, scratch) - fills `out` with `node`'s
 * own 8 world-space AABB corners (see game/BuildNodeWorldAabbCorners.c's
 * own doc comment). Called here once up front with the actor - the output
 * isn't otherwise read by this driver, an apparent dead/vestigial call at
 * this particular site (see that file's own comment). */

static inline Actor *ListNodeActor(void *node) {
    return (Actor *) node;
}

/**
 * @note Address: 0x800B5268
 * @note Size: 0x40C
 * @note Match: 98.53% (fuzzy) 68 (objcmp) 68 (rawdiff) equivalent
 *
 * The per-actor collision-resolution driver: queries QueryCollisionTreeRange's
 * octree ONCE for every node overlapping `actor`'s own AABB (`actor`'s position
 * @0x38/0x3c/0x40 expanded by its own per-axis extents @0x20/0x24/0x28
 * (min) and @0x2c/0x30/0x34 (max), padded outward by `kCollisionQueryPad`,
 * mask 4), then walks the returned node list against a single shared "sweep"
 * record (local, referenced below by offset from its own base) REPEATEDLY -
 * confirmed via retail disasm to be a real do/while retry loop around the
 * whole list walk, not a single pass: whenever any node updates the record's
 * `+0x08` "winner" field during a pass, the driver re-walks the SAME cached
 * node list again (re-reading `*other`'s now-possibly-moved position to
 * reseed `+0x34.../+0x10...`), and only returns once a full pass touches zero
 * nodes. The one-time-only setup (octree query, dead
 * `BuildNodeWorldAabbCorners` scratch call, `actor`'s own position cache) sits
 * outside this retry loop; only the "other" position/delta reseed and the
 * `+0x08`/`+0x0c` reset are per-retry:
 *   - `+0x00` = `actor` (set once)
 *   - `+0x08` = winner candidate node (NULL until a hit improves) - also
 *     the exact field ResolveSweepVsCapsuleNode writes as its own `sweep->8`
 *     "hit node" output when passed this same record as its `sweep` arg;
 *     ALSO doubles as this driver's own retry condition (reset to NULL
 *     each pass, retry while non-NULL after a pass)
 *   - `+0x0c` = running best time-of-impact fraction (seeded from
 *     `kCollisionFltMax`, the sentinel FindNearestSteppableNodeY also uses) - same
 *     dual role, doubling as ResolveSweepVsCapsuleNode's own `sweep->0xc`
 *   - `+0x10/0x14/0x18` = cached `other - self` delta, matching
 *     ResolveSweepVsCapsuleNode's `sweep->0x10/0x14/0x18` direction field -
 *     re-derived from `*other`'s CURRENT position at the top of every retry
 *   - `+0x28/0x2c/0x30` = `actor`'s cached position, set ONCE (self never
 *     moves mid-resolve) / `+0x34/0x38/0x3c` = `dest`'s cached position,
 *     RE-READ every retry pass (it can move between passes via the commit
 *     below) - matching ResolveSweepVsCapsuleNode's `sweep->0x28.../
 *     0x34...` prevPos/curPos fields
 *   - `+0xb8/0xc4` = posA/posB, the exact fields TestSweepVsFacePlaneAndPolygonWithThreshold and
 *     TestSweepVsFaceMesh read/write
 *   - `+0x154/0x158/0x15c` = final contact-point output, copied to
 *     `*other` on commit (feeding the NEXT retry's `+0x34...` reseed)
 *
 * Nodes with EITHER flag bit 0x8 or 0x400000 set are skipped outright
 * (`and.`+`bne` branches to the loop's advance-to-next-node tail on a
 * nonzero AND result; 0x400000 marks "already won an earlier retry pass", so a
 * node is excluded from being re-tested on a later pass). Remaining nodes are dispatched 3 ways by
 * their own flags (matching this cluster's other flag/type conventions):
 *   - bit 0x80 set: a face/polygon candidate. Resolves its face-list via
 *     the same `g_scene->0x4c[node->0x14+1]` table-entry trick as
 *     TestSweepVsFaceMesh, builds `node`'s orientation matrix
 *     (BuildNodeWorldToLocalMtx) and transforms `actor`'s cached position through it
 *     (TransformPoints) into the record's posA field, then calls
 *     TestSweepVsFacePlaneAndPolygonWithThreshold once per face record (same variable-length
 *     iteration idiom as TestSweepVsFaceMesh/AccumulateSweepAgainstFaceRecordList.c) - it manages the
 *     shared `+0xc`/`+0x08` fields itself. Any face hit immediately
 *     re-derives `node`'s transform (BuildNodeLocalToWorldMtx), nudges posB by the
 *     just-computed remaining-sweep delta, and writes the new contact
 *     point via TransformPoint.
 *   - the node's low 2 flag bits (a 2-bit type field, same convention as
 *     RecomputePoolBounds) equal 3: a capsule candidate, dispatched to
 *     ResolveSweepVsCapsuleNode (passed the whole record as its `sweep` arg, so
 *     it self-manages `+0x08`/`+0x0c`/`+0x154...` on success). Written
 *     as a switch on the 2-bit type, with the quad/box cases first, as
 *     retail's block order has them.
 *   - otherwise (type 0/1/2): a quad/box candidate, dispatched to
 *     ResolveSweepVsQuadFootprint with throwaway per-call locals (it has no
 *     `sweep`-shaped param to self-manage the shared fields through), so
 *     this driver applies `node`'s own step-up escape (mirroring
 *     ResolveSweepVsCapsuleNode's internal one: if `canStepUp` and `node`'s flag bit
 *     0x100 is set and `dest`'s Y is close enough under `node`'s top,
 *     nudge `dest`'s cached Y up and re-cache the delta instead of
 *     committing a hit) and, absent that, commits the result into the
 *     shared record itself when it improves `+0x0c`.
 * After each full pass, if the accumulator improved past its sentinel,
 * the winning node's flags gain bit 0x400000, `*other` is set to the
 * accumulated contact point, and the function's own return value is
 * latched to 1 (sticky across retries - once any pass commits a hit, the
 * final return is 1 even if a later retry pass finds nothing further).
 *
 * Only registers differ from retail: it gives the parameters, `head` and
 * the list cursor r27-r31 and the face branch's locals r17-r25, where ours
 * swaps the two groups. The face loop steps `faceNormal` last and clears
 * `anyFaceHit` in its header, after `i`: the peephole pass sinks an
 * increment with nothing after it to the end of its block, so this puts
 * the pointer step before the counter's, and the two clears in retail's
 * order. The `sweep` field addresses are loop invariants MWCC hoists
 * itself; caching them in named pointer locals adds an instruction and
 * scrambles the allocation (235 raw diffs).
 */
s32 ResolveActorSweepCollision(Actor *actor, Vec *dest, s32 canStepUp, f32 threshold, f32 yPad) {
    f32 sentinel;
    f32 box[2][3];
    SweepQueryContext sweep;
    void *head;
    AlignedMtx44 initScratch;
    Mtx44 mtx;
    s32 result;

    box[0][0] = actor->pos.x + actor->extentMin.x - kCollisionQueryPad;
    box[0][1] = actor->pos.y + actor->extentMin.y - kCollisionQueryPad;
    box[0][2] = actor->pos.z + actor->extentMin.z - kCollisionQueryPad;
    box[1][0] = actor->pos.x + actor->extentMax.x + kCollisionQueryPad;
    box[1][1] = actor->pos.y + actor->extentMax.y + kCollisionQueryPad;
    box[1][2] = actor->pos.z + actor->extentMax.z + kCollisionQueryPad;

    head = QueryCollisionTreeRange(g_scene->poolNodeListHead, box[0], box[1], 4);
    if (head == NULL) {
        return 0;
    }

    /* dead/vestigial at this call site - retail passes a slice of the
     * shared `sweep` buffer itself (sweep+0x40) as this dead `out` output,
     * not a separately-allocated local - reproduced here the same way so the
     * stack layout matches. `initScratch` is the function's one 16-byte
     * aligned local (the realigning prologue); `mtx` at 0x38 is not. See
     * game/BuildNodeWorldAabbCorners.c's own doc comment for why both
     * outputs are dead at this particular call site. */
    BuildNodeWorldAabbCorners(sweep.unk40, actor, initScratch.m);

    /* Read once: f29 holds it for both the reseed and the commit test. */
    sentinel = kCollisionFltMax;

    sweep.self = actor;
    sweep.srcPoints[0] = actor->pos;
    result = 0;

    do {
    void *list = head;

    sweep.srcPoints[1] = *dest;
    sweep.winnerNode = NULL;
    sweep.bestFraction = sentinel;
    /* retail computes this delta straight from `dest`/`actor->pos`
     * (the ORIGINAL pointers), not from the sweep+0x34.../0x28... cache
     * words just stored above - same value either way, just a different
     * real source address. */
    SubVec(&sweep.delta0, dest, &actor->pos);

    for (; list != NULL; list = ((Actor *) list)->listNext) {
        Actor *node = ListNodeActor(list);
        u32 flags = node->flags;

        /* `and.`+`bne` branches to the loop's advance-to-next-node tail when
         * the AND result is nonzero, so a node is skipped when either bit is
         * set. 0x400000 is the "already won a previous retry pass" mark this
         * function sets on commit, so a node that won pass N is skipped on
         * pass N+1 rather than re-tested against the (now moved) `dest`
         * position. */
        if (flags & 0x400008) {
            continue;
        }

        if (flags & 0x80) {
            /* face/polygon candidate */
            /* Inline copy of GetActorShape: calling it changes this function's code. */
            ShapeRecord *shape = g_scene->shapeTable->entries[node->shapeIndex].shape;
            Vec *vertices;
            Vec *faceNormal;
            u16 *face;
            s32 anyFaceHit;
            s32 i;

            BuildNodeWorldToLocalMtx(mtx, node);
            /* count=0xa here vs TestSweepVsFaceMesh's count=2 for the same call
             * shape - real meaning of a non-2 count for this callee is
             * unconfirmed. */
            TransformPoints(mtx, sweep.transformedPoints, sweep.srcPoints, 0xa);

            vertices = shape->faceMesh.vertices;
            faceNormal = vertices + shape->faceMesh.vertexCount;
            face = (u16 *) (faceNormal + shape->faceMesh.normalCount);

            /* retail re-reads `faceMesh.faceCount` fresh from memory
             * every iteration of this loop condition rather than caching
             * it into a local before the loop. */
            for (i = 0, anyFaceHit = 0; i < shape->faceMesh.faceCount; i++) {
                u16 len;

                if (TestSweepVsFacePlaneAndPolygonWithThreshold(&sweep, vertices, face, faceNormal, threshold) != 0) {
                    anyFaceHit = 1;
                    sweep.winnerNode = node;
                }

                len = *face;
                face += len + 1;
                faceNormal++;
            }

            if (anyFaceHit) {
                /* sweep.delta is the face tests' remaining-sweep output. */
                BuildNodeLocalToWorldMtx(mtx, node);
                AddVecInPlace(&sweep.transformedPoints[1], &sweep.delta);
                TransformPoint(&sweep.contactPoint, &sweep.transformedPoints[1], mtx);
            }

            continue;
        }

        switch (flags & 3) {
        case 0:
        case 1:
        case 2: {
            /* quad/box candidate (types 0/1/2) */
            Vec localPos;
            f32 localT;

            localPos = sweep.srcPoints[1];

            if (ResolveSweepVsQuadFootprint(node, actor, &localPos, &localT, threshold, yPad) != 0) {
                if (canStepUp != 0 && (node->flags & ACTOR_FLAG_STEPPABLE)) {
                    f32 overlap = (node->pos.y + node->extentMax.y) -
                                  sweep.srcPoints[1].y;

                    if (overlap < kSweepMaxStepUp) {
                        sweep.srcPoints[1].y += overlap;
                        /* same "other's cache + self's real pos" operand
                         * shape as the top-of-retry delta above, but retail
                         * schedules the z lane FIRST here (a different
                         * instruction order than the top-of-retry site,
                         * confirmed via disasm - not a shared helper). */
                        SubVec(&sweep.delta0, &sweep.srcPoints[1], &actor->pos);
                        continue;
                    }
                }

                if (localT < sweep.bestFraction) {
                    sweep.bestFraction = localT;
                    sweep.contactPoint = localPos;
                    sweep.winnerNode = node;
                }
            }
            break;
        }
        case 3:
            /* capsule candidate - self-manages +0x08/+0x0c/+0x154... */
            ResolveSweepVsCapsuleNode(node, &sweep, canStepUp, threshold, yPad);
            break;
        }
    }

    if (sweep.bestFraction < sentinel) {
        Actor *winner = (Actor *) sweep.winnerNode;

        result = 1;
        winner->flags |= ACTOR_FLAG_HIT_MARK;
        *dest = sweep.contactPoint;
    }
    } while (sweep.winnerNode != NULL);

    return result;
}

/**
 * @note Address: 0x800B504C
 * @note Size: 0x21C
 * @note Match: 100%
 *
 * Finds the steppable node whose top is nearest `pos`'s height. Queries
 * QueryCollisionTreeRange (type mask 0x104) from `g_scene`'s pool node list
 * with a `radius` box around `pos`, padded by kSteppableQueryPadY on Y, and
 * walks the hits whose flags have ACTOR_FLAG_STEPPABLE (0x100). Each node's
 * top height is `node->pos.y + node->extentMax.y`; its distance to `pos[1]`
 * is `| |pos[1]| - |top| |` when both have the same sign (tested on the raw
 * float bits) and `| |pos[1]| + |top| |` otherwise. On success writes the
 * nearest top to `*outValue`, the node to `*outNode` and returns 1, else 0.
 *
 * `actor` is unused: the caller (SettleYOnGround) passes its own first
 * argument through.
 */
s32 FindNearestSteppableNodeY(Actor *actor, Vec *pos, f32 *outValue, void **outNode, f32 radius) {
    f32 box[2][3];
    void *list;
    f32 best;
    f32 bestValue;

    box[0][0] = pos->x - radius;
    box[0][1] = (pos->y - radius) - kSteppableQueryPadY;
    box[0][2] = pos->z - radius;
    box[1][0] = pos->x + radius;
    box[1][1] = kSteppableQueryPadY + (pos->y + radius);
    box[1][2] = pos->z + radius;

    list = QueryCollisionTreeRange(g_scene->poolNodeListHead, box[0], box[1], 0x104);
    if (list == NULL) {
        return 0;
    }

    *outNode = NULL;
    best = kCollisionFltMax;

    for (; list != NULL; list = (void *) ((Actor *) list)->listNext) {
        Actor *node = (Actor *) list;
        s32 flags = node->flags;
        s32 valid;
        f32 value;

        if (!(flags & 0x100)) {
            continue;
        }

        valid = 0;
        switch (flags & 3) {
        case 0:
        case 1:
        case 2:
        case 3:
            valid = 1;
            value = node->extentMax.y + node->pos.y;
            break;
        }

        if (valid) {
            f32 d;

            /* Retail tests each float's sign via a raw bit-pattern integer
             * compare (`lwz`+`cmpwi`), not a floating-point `>= 0.0f`
             * (`fcmpo`) - reinterpret each value's stack/memory word as
             * `s32` directly, matching the real cheaper-than-FPU idiom. */
            if ((*(s32 *) &value < 0 && *(s32 *) &pos->y < 0) ||
                (*(s32 *) &value >= 0 && *(s32 *) &pos->y >= 0)) {
                d = fabsf(fabsf(pos->y) - fabsf(value));
            } else {
                d = fabsf(fabsf(pos->y) + fabsf(value));
            }

            if (d < best) {
                best = d;
                *outNode = node;
                bestValue = value;
            }
        }
    }

    if (*outNode != NULL) {
        *outValue = bestValue;
        return 1;
    }

    return 0;
}

/**
 * @note Address: 0x800B4D38
 * @note Size: 0x314
 * @note Match: 97.84% (fuzzy) 44 (objcmp) 44 (rawdiff) equivalent
 *
 * Pushes the circle of `radius` at `pos` (in XZ) out of the box node
 * `node`'s footprint, seen from `ref`'s position. Nothing happens unless
 * `pos`'s height (padded below by kCapBandSlack and above by `yPad`)
 * overlaps the box. Each of the four edges of the box's top face that
 * `ref` is in front of is tested in turn: when the nearest point of the
 * edge to `pos` is inside the edge, against the edge's line, otherwise
 * against the nearer end. The first one closer than `radius` pushes `pos`
 * out to `radius`, sets `*outT` to the fraction of the way from `ref` to
 * `pos` at which the circle met the edge's line and returns 1; returns 0
 * when none is.
 *
 * Equivalent: float register numbering only. The shared corner block is
 * reached by a goto from the far-end case; without it (a fall-through
 * corner block after the edge case, or a `for (;;)` that `continue`s into
 * the corner arm) the function compiles further from retail.
 *
 * distSq starts as the edge's squared length, computed before edgeLenSq
 * with the same expression: MWCC evaluates it once into edgeLenSq and
 * copies it to distSq, as retail does (computing edgeLenSq first, or via
 * LengthSqXZ, copies the other way round). The declarations sit at
 * function scope in this order for the register count: retail saves five
 * FPRs (radiusSq in the fifth); here edgeZ and refOffZ run out of volatile
 * registers and take f28/f27 while radiusSq stays volatile, which keeps the
 * same instruction stream. With the loop variables declared in the loop
 * only four are saved and the prologue is one save shorter.
 */
s32 ResolveSweepVsQuadFootprint(void *node, Actor *ref, void *pos, f32 *outT, f32 radius, f32 yPad) {
    Vec quad[8];
    AlignedMtx44 scratch;
    Vec *p = pos;
    f32 *zPtr;
    Vec *cur;
    s32 i;
    Vec *next;
    f32 edgeX;
    f32 refOffZ;
    f32 radiusSq;
    f32 edgeZ;
    f32 refOffX;
    f32 side;
    f32 dZ;
    f32 distSq;
    f32 dX;
    f32 proj;
    f32 edgeLenSq;

    BuildNodeWorldAabbCorners(quad, node, &scratch);
    if (kCapBandSlack + p->y > quad[0].y || p->y + yPad < quad[4].y) {
        return 0;
    }
    zPtr = &p->z;
    radiusSq = radius * radius;
    cur = quad;
    for (i = 0; i < 4; i++, cur++) {
        next = (i < 3) ? cur + 1 : quad;
        edgeX = next->x - cur->x;
        edgeZ = next->z - cur->z;
        if (kSegmentIntersectZero == edgeX && kSegmentIntersectZero == edgeZ) {
            continue;
        }
        refOffZ = ref->pos.z - cur->z;
        refOffX = ref->pos.x - cur->x;
        side = edgeX * refOffZ;
        side = -edgeZ * refOffX + side;
        if (side < kSegmentIntersectZero) {
            continue;
        }
        dZ = p->z - cur->z;
        distSq = edgeX * edgeX + edgeZ * edgeZ;
        dX = p->x - cur->x;
        proj = edgeZ * dZ;
        proj = edgeX * dX + proj;
        edgeLenSq = edgeX * edgeX + edgeZ * edgeZ;
        if (proj < kSegmentIntersectZero) {
        corner:
            distSq = dX * dX + dZ * dZ;
            if (distSq < radiusSq) {
                f32 invLen = FastInvSqrt(edgeLenSq);
                f32 invDist = FastInvSqrt(distSq);
                f32 nX = -edgeZ * invLen;
                f32 nZ = edgeX * invLen;
                f32 pushScale = radius * invDist - kSegmentIntersectOne;
                f32 projRef = nX * refOffX + nZ * refOffZ;
                f32 dist = nX * dX + nZ * dZ;

                *outT = (projRef - radius) / (projRef - dist);
                p->x += dX * pushScale;
                p->z += dZ * pushScale;
                return 1;
            }
        } else if (proj > distSq) {
            dX = p->x;
            dX -= next->x;
            dZ = *zPtr - next->z;
            goto corner;
        } else {
            f32 invLen = FastInvSqrt(distSq);
            f32 nZ = edgeX * invLen;
            f32 nX = -edgeZ * invLen;
            f32 dist = nX * dX + nZ * dZ;

            if (dist < radius) {
                f32 projRef = nX * refOffX + nZ * refOffZ;

                *outT = (projRef - radius) / (projRef - dist);
                p->x += nX * (radius - dist);
                p->z += nZ * (radius - dist);
                return 1;
            }
        }
    }
    return 0;
}

/* already landed as Vec3NormalizeH (Vec3NormalizeH): normalizes a
 * Vec3 in place, void return - but every caller in this cluster (see also
 * OpSpawnActorFromDirectionVector) reuses the pre-normalize magnitude retail leaves
 * sitting in f1 right before the real `blr`, hence the `f32`-returning
 * extern here instead of the real `void` signature. */

/* still undecompiled: 3D distance sqrt(x^2+y^2+z^2) via rsqrte+Newton-
 * Raphson refine, then *lenSq to recover sqrt - see ResolveCircleOverlapXZ. */

/* `radiusSq` less the square of `dist`: the squared half chord a line at `dist`
 * from a circle's centre cuts from it. */
static inline f32 HalfChordSq(f32 radiusSq, f32 dist) {
    return radiusSq - dist * dist;
}

/**
 * @note Address: 0x800B4A04
 * @note Size: 0x334
 * @note Match: 99.51% (fuzzy) 14 (objcmp) 14 (rawdiff) equivalent
 *
 * Per-candidate sweep-vs-capsule collision resolve, one of the 3 shape
 * tests ResolveActorSweepCollision's driver dispatches into (sibling of
 * TestSweepVsFacePlaneAndPolygonWithThreshold's face/polygon test and ResolveSweepVsQuadFootprint). `node`
 * is the same octree/shape "node" struct family as FindNearestSteppableNodeY/
 * QueryCollisionTreeRange (flags @0x10, shapeIndex @0x14, heightBot @0x24,
 * heightTop @0x30, position Vec3 @0x38/0x3c/0x40); `ctx` is the moving
 * actor's own sweep record (facing/velocity direction Vec3 @0x10/0x14/
 * 0x18, running best-time-of-impact accumulator @0xc, "which node hit"
 * pointer @0x8, previous position Vec3 @0x28/0x2c/0x30, current position
 * Vec3 @0x34/0x38/0x3c, contact-point output Vec3 @0x154/0x158/0x15c -
 * same accumulator convention as TestSweepVsFacePlaneAndPolygonWithThreshold's `record->0xc`).
 *
 * 1. Early-out unless `ctx`'s current Y overlaps `node`'s
 *    [heightBot, heightTop] band (plus `farg1` padding) - same style of
 *    band test as ResolveCircleOverlapXZ's Y check.
 * 2. Looks up `node`'s shape (`g_scene->shapeTable->entries[self->
 *    shapeIndex].shape`) and tests the ground-plane
 *    (Y=0) delta from `node` to `ctx`'s current position against it via
 *    ComputeDistanceHelpers's ComputeXZDistance (a 1-arg pure length
 *    function; r4 is never read), compared at this call site against the
 *    shape's own radius field (`shape->radius`) plus `farg0` (`threshold`).
 * 3. If `canStepUp` is set and `node`'s flags have bit 0x100 (a "steppable"
 *    flag, matching the same bit tested by other functions in this
 *    cluster), and `ctx` is close enough to `node`'s top to step onto
 *    it, nudges `ctx`'s Y up onto the ledge, re-derives the cached
 *    `delta0` (other's position minus the querying object's position) and
 *    returns 0 (a "step up instead of colliding" escape).
 * 4. Otherwise, takes the Y-flattened direction `delta0`, normalizes it
 *    (NormalizeVec3 doubles as the pre-normalize magnitude, see
 *    OpSpawnActorFromDirectionVector), rejects the offset from
 *    `ctx`'s previous position to `node` against it to get the
 *    perpendicular distance, and solves the swept-circle half-chord against
 *    `shape->radius + threshold`. The along-track coordinate for the chord
 *    is measured from `ctx`'s CURRENT position. On improving the running
 *    best fraction it commits: `winnerNode`, and the contact point on the
 *    capsule's surface (the XZ offset from `node` to `ctx`, rescaled to
 *    the padded radius, around `node`'s position).
 *
 * The squared half chord goes through HalfChordSq and the contact scale
 * through a local, which give retail's saved-register order.
 *
 * NonMatching: register numbering only, in the step-up test and the contact
 * point.
 */
s32 ResolveSweepVsCapsuleNode(Actor *node, SweepQueryContext *ctx, s32 canStepUp, f32 threshold, f32 yPad) {
    f32 scale;
    f32 dist;
    Vec delta1;
    ShapeRecord *shape;

    if ((kCapBandSlack + ctx->srcPoints[1].y) > (node->pos.y + node->extentMax.y) ||
        (ctx->srcPoints[1].y + yPad) < (node->pos.y + node->extentMin.y)) {
        return 0;
    }

    /* The shape pointer is taken before ComputeXZDistance but its radius is
     * only read after it, as retail does. */
    shape = GetActorShape(node);

    SubVecXZ(&delta1, &ctx->srcPoints[1], &node->pos);
    dist = ComputeXZDistance(&delta1.x);
    if (dist < shape->radius + threshold) {
        Vec offset;
        Vec delta2;
        Vec dir;
        Vec perp;
        f32 mag;
        f32 proj;
        f32 perpDist;
        f32 chordSq;
        f32 radius;
        f32 t;

        if (canStepUp != 0 && (node->flags & ACTOR_FLAG_STEPPABLE)) {
            f32 freshOtherY = ctx->srcPoints[1].y;
            f32 overlap = (node->pos.y + node->extentMax.y) - freshOtherY;

            if (overlap < kSweepMaxStepUp) {
                ctx->srcPoints[1].y = freshOtherY + overlap;
                SubVec(&ctx->delta0, &ctx->srcPoints[1], &((Actor *) ctx->self)->pos);
                return 0;
            }
        }

        SubVec(&delta2, &node->pos, &ctx->srcPoints[0]);
        delta2.y = kSegmentIntersectZero;

        dir = ctx->delta0;
        dir.y = kSegmentIntersectZero;
        mag = NormalizeVec3(&dir);

        RejectVecScaleNz(&perp, &offset, &delta2, &dir);
        perpDist = ComputeDistance3D(&perp.x);

        radius = shape->radius + threshold;
        chordSq = radius * radius;
        chordSq = HalfChordSq(chordSq, perpDist);
        SubVec(&offset, &node->pos, &ctx->srcPoints[1]);
        offset.y = kSegmentIntersectZero;
        proj = DotVec(&offset, &dir);
        t = (FastSqrt(chordSq) - proj) / mag;

        if (t < ctx->bestFraction) {
            ctx->bestFraction = t;
            ctx->winnerNode = node;
            scale = (shape->radius + threshold) / dist;
            ScaleVec(&delta1, &delta1, scale);
            ctx->contactPoint.x = node->pos.x + delta1.x;
            ctx->contactPoint.y = ctx->srcPoints[1].y;
            ctx->contactPoint.z = node->pos.z + delta1.z;
            return 1;
        }
    }

    return 0;
}

/* Shared 3x3-identity-style axis table, also used elsewhere (e.g.
 * KeroNatives_80028B24) for axis-angle rotation as
 * {Xaxis, Yaxis, Zaxis} = {1,0,0},{0,1,0},{0,0,1}. Confirmed via direct
 * byte read of orig/GKREB2/sys/main.dol @ 0x80166450:
 * 3f800000 00000000 00000000 | 00000000 3f800000 00000000 | 00000000 00000000 3f800000. */

/**
 * @note Address: 0x800B4620
 * @note Size: 0x3E4
 * @note Match: 99.80% (fuzzy) 8 (objcmp) 8 (rawdiff) equivalent
 *
 * Tests the sweep in `rec` (transformedPoints) against one face of a mesh
 * as a circle of radius `threshold`: the sweep's start must be in front of
 * the plane and its end less than `threshold` in front of it, and the end,
 * dropped onto the plane, must lie inside the face, where an edge that
 * runs mostly along world Y may be missed by up to `threshold`. Two
 * candidates are tried: the end itself and the end raised by
 * kSweepCandidateOffsetScale along g_unitAxes[1] (whose homogeneous lane
 * also adds that scale to its dot); when both pass, the one with the
 * smaller dot wins. A hit earlier than rec->bestFraction records its
 * fraction and writes the push `normal * (threshold - dotB)` (y zeroed) to
 * rec->delta.
 *
 * NonMatching: float registers in the edge loop (the vertex coordinates
 * and the negated dB). The cross product is recomputed inline at each use
 * (no `cross` local), which gives 9 raw diffs. Tried: every order of the four
 * differences and the candidate coordinates swapped.
 */
s32 TestSweepVsFacePlaneAndPolygonWithThreshold(SweepQueryContext *rec, Vec *vertices, u16 *face, Vec *normal, f32 threshold) {
    s32 count = *face++;
    f32 *n = &normal->x;
    Vec cand[2];
    Vec deltaA;
    Vec push;
    f32 dots[2];
    f32 dotA, dotB;
    f32 thresholdSq;
    s32 mask;
    s32 axisB, axisA, axis;
    s32 i;
    f32 t;

    SubVec(&deltaA, &rec->transformedPoints[0], &vertices[face[0]]);
    dotA = DotVec(&deltaA, normal);
    if (dotA < kSegmentIntersectZero) {
        return 0;
    }

    /* Candidate 0: the sweep's end. Candidate 1: the end raised along
     * g_unitAxes[1] by kSweepCandidateOffsetScale; its dot also carries
     * that scale as the homogeneous w lane of the offset. */
    SubVec(&cand[0], &rec->transformedPoints[1], &vertices[face[0]]);
    ScaleAddVec(&cand[1], &g_unitAxes[1], kSweepCandidateOffsetScale, &cand[0]);
    dots[0] = DotVec(&cand[0], normal);
    dots[1] = DotVec(&cand[1], normal);

    mask = (dots[0] < threshold) | ((dots[1] < threshold) << 1);
    if (mask != 0) {
        thresholdSq = threshold * threshold;
        deltaA.x = fabsf(n[0]);
        deltaA.y = fabsf(n[1]);
        deltaA.z = fabsf(n[2]);

        if (deltaA.x > deltaA.y) {
            axis = (deltaA.x > deltaA.z) ? 0 : 2;
        } else if (deltaA.y > deltaA.z) {
            axis = 1;
        } else {
            axis = 2;
        }

        if (n[axis] > kSegmentIntersectZero) {
            axisB = g_planeAxisPairs[axis * 2 + 0];
            axisA = g_planeAxisPairs[axis * 2 + 1];
        } else {
            axisA = g_planeAxisPairs[axis * 2 + 0];
            axisB = g_planeAxisPairs[axis * 2 + 1];
        }

        cand[0] = rec->transformedPoints[1];
        ScaleAddVec(&cand[1], &g_unitAxes[1], kSweepCandidateOffsetScale, &cand[0]);

        for (i = 0; i < 2; i++) {
            if (mask & (1 << i)) {
                f32 *pos = &cand[i].x;
                f32 posB_ = pos[axisB];
                f32 posA_ = pos[axisA];
                f32 *last = &vertices[face[count - 1]].x;
                s32 j;

                for (j = 0; j < count; j++) {
                    f32 *cur = &vertices[face[j]].x;
                    f32 dB = posB_ - last[axisB];
                    f32 dA = posA_ - last[axisA];
                    f32 edgeB = cur[axisB];
                    f32 edgeA = cur[axisA] - last[axisA];

                    edgeB -= last[axisB];
                    last = cur;
                    if (-dB * edgeA + dA * edgeB > kSegmentIntersectZero) {
                        /* Outside this edge: survive only within `threshold` of it,
                         * and only for an edge running mostly along world Y. */
                        if (axis != 1) {
                            if (axisB == 1) {
                                if (fabsf(edgeB) > fabsf(edgeA)
                                    && (-dB * edgeA + dA * edgeB) * (-dB * edgeA + dA * edgeB) < thresholdSq * (edgeB * edgeB + edgeA * edgeA)) {
                                    continue;
                                }
                            } else if (axisA == 1) {
                                if (fabsf(edgeA) > fabsf(edgeB)
                                    && (-dB * edgeA + dA * edgeB) * (-dB * edgeA + dA * edgeB) < thresholdSq * (edgeB * edgeB + edgeA * edgeA)) {
                                    continue;
                                }
                            }
                        }
                        mask &= ~(1 << i);
                        break;
                    }
                }
            }
        }

        if (mask != 0) {
            if (mask == 3) {
                mask = (dots[0] < dots[1]) ? 0 : 1;
            } else {
                mask = mask - 1;
            }
            dotB = dots[mask];

            t = (dotA - threshold) / (dotA - dotB);
            if (t < rec->bestFraction) {
                rec->bestFraction = t;
                push.x = n[0];
                push.y = kSegmentIntersectZero;
                push.z = n[2];
                ScaleVec(&rec->delta, &push, threshold - dotB);
                return 1;
            }
        }
    }

    return 0;
}

/**
 * @note Address: 0x800B44E8
 * @note Size: 0x138
 * @note Match: 100%
 *
 * For each of `count` candidates in `array` (skipping NULL entries, `actor`,
 * and any candidate whose own `+0x10` flags word HAS bit 0x20000000 set),
 * tests whether `pt`'s Y falls within a band around candidate->0x3c
 * (from candidate->0x3c up to candidate->0x3c + candidate->0x74->0x128),
 * and whether the XZ-plane distance between `pt` and candidate (fields
 * at +0x38/+0x40) is less than `candidate->0x74->0x80 + x` - if both
 * hold, pushes `pt` away from the candidate along the XZ delta,
 * scaled by the overlap ratio (classic "resolve circle overlap" collision
 * response). Ground-plane only (Y forced to kSegmentIntersectZero/0.0f before the
 * distance call - ComputeDistance3D is a generic 3D-distance helper, every
 * caller in this cluster zeroes Y to get an XZ-only result, matching
 * SegmentHitsPlane/TestPointWithinScaledRadiusOfAabb/TestAabbAgainstFrustum's own ground-plane
 * convention). `x`/`y` are per-call tuning values (push-radius grow and
 * Y-band grow respectively). Void - no return value in retail.
 * The local declaration order (`combined, hi, lo, py`) and the asm
 * helpers' named register variables (in place of hard-coded f0-f3, which
 * kept the caller's scratch values out of those registers) give retail's
 * float registers.
 */
void ResolveCircleOverlapXZ(s32 count, void *array, f32 x, f32 y, Actor *actor, Vec *pt) {
    void **arr = (void **) array;
    s32 i;

    for (i = 0; i < count; i++) {
        Actor *cand = arr[i];
        RenderSlotExtraData *nested;
        f32 pushFactor;
        f32 delta[3] __attribute__((aligned(8)));
        f32 dist;
        f32 combined, hi, lo, py;

        if (cand == NULL) {
            continue;
        }
        if (cand == actor) {
            continue;
        }
        if ((cand->flags & 0x20000000) != 0) {
            continue;
        }

        py = pt->y;
        lo = cand->pos.y;
        nested = cand->extraData;
        if (py + y > lo) {
            hi = lo + nested->height;
            if (py < hi) {
                ComputeDeltaXZ(delta, pt, &cand->pos);
                delta[1] = kSegmentIntersectZero;

                dist = ComputeDistance3D(delta);

                combined = nested->modelScale + x;
                if (dist < combined) {
                    pushFactor = combined / dist;

                    ApplyPushXZ(pt, delta, pushFactor, &cand->pos);
                }
            }
        }
    }
}

/* point.xz = candXZ + delta.xz * scale (point.y left untouched)
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). */
static void ApplyPushXZ(register void *point, register void *delta, register f32 scale, register void *candXZ) {
#ifdef __MWERKS__ // clang-format off
    register f32 py;
    register f32 dxy;
    register f32 dz;
    register f32 cxy;
    register f32 cz;

    ASM {
        psq_l    dxy, 0(delta), 0, 0
        psq_l    cxy, 0(candXZ), 0, 0
        psq_l    dz, 8(delta), 1, 0
        psq_l    cz, 8(candXZ), 1, 0
        lfs      py, 4(point)
        ps_madds0 dxy, dxy, scale, cxy
        ps_madds0 dz, dz, scale, cz
        psq_st   dxy, 0(point), 0, 0
        psq_st   dz, 8(point), 1, 0
        stfs     py, 4(point)
    }
#else // clang-format on
    f32 *p = point, *d = delta, *c = candXZ;

    p[0] = d[0] * scale + c[0];
    p[2] = d[2] * scale + c[2];
#endif
}

 /* still undecompiled: 3D distance sqrt(x^2+y^2+z^2) via rsqrte+Newton-Raphson refine, then *lenSq to recover sqrt */

/* delta = a - b (paired-single, x/y then z/pad - same idiom as
 * ComputeVec4Delta in fn_80025F50). Caller passes a
 * pre-offset pointer for `b` so both reads line up at +0/+8.
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). */
static void ComputeDeltaXZ(register f32 *dst, register void *a, register void *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 bxy;
    register f32 az;
    register f32 bz;

    ASM {
        psq_l    axy, 0(a), 0, 0
        psq_l    bxy, 0(b), 0, 0
        psq_l    az, 8(a), 1, 0
        ps_sub   axy, axy, bxy
        psq_l    bz, 8(b), 1, 0
        ps_sub   az, az, bz
        psq_st   axy, 0(dst), 0, 0
        psq_st   az, 8(dst), 1, 0
    }
#else // clang-format on
    f32 *pa = a, *pb = b;

    dst[0] = pa[0] - pb[0];
    dst[1] = pa[1] - pb[1];
    dst[2] = pa[2] - pb[2];
#endif
}

/**
 * @note Address: 0x800B3F90
 * @note Size: 0x558
 * @note Match: 100%
 *
 * Tests a vertical probe at `pos` against `node` by its shape (the low two
 * flag bits): the probe is a segment from `pos.y + threshold` down to
 * `pos.y - 1`, moved into the node's local space. Boxes (0 and 1) and
 * capsules (3) test the segment against the top plane (CrossesTopPlane);
 * a box then also needs the crossing point inside its top face and a
 * capsule inside its radius. A sphere (2) solves the segment against the
 * sphere's quadratic, reusing the probe's far end as the centre. On a hit
 * the contact point in `out` (which also holds the local-space point while
 * it is being tested) is moved back to world space and 1 is returned.
 * `mover` is never read. Sphere hits write `out` unconditionally; the plane
 * cases skip the write when `out` is NULL.
 */
s32 TestVerticalProbeVsActor(Actor *node, Actor *mover, Vec *pos, Vec *out, f32 threshold) {
    Vec probes[2];
    Vec delta;
    AlignedMtx44 mtx;
    Plane plane;
    s32 hit = 0;

    probes[0].x = pos->x;
    probes[0].y = pos->y + threshold;
    probes[0].z = pos->z;
    probes[1].x = pos->x;
    probes[1].y = pos->y - kSegmentIntersectOne;
    probes[1].z = pos->z;

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, probes, probes, 2);
    SubVec(&delta, &probes[1], &probes[0]);

    switch (node->flags & ACTOR_FLAG_SHAPE_KIND_MASK) {
    case 0:
    case 1:
        if (CrossesTopPlane(&plane, node, &delta, &probes[0], out)) {
            hit = TopFaceContains(node, out);
        }
        break;
    case 3:
        if (CrossesTopPlane(&plane, node, &delta, &probes[0], out)) {
            ShapeRecord *shape = GetActorShape(node);
            f32 x = out->x;
            f32 z = out->z;
            f32 radius = shape->radius;

            x *= x;
            x += z * z;
            hit = x < radius * radius;
        }
        break;
    case 2:
        hit = ProbeHitsSphere(node, &probes[0], &delta, &probes[1], out);
        break;
    }

    if (hit) {
        BuildNodeLocalToWorldMtx(mtx.m, node);
        TransformPoint(out, out, mtx.m);
        return 1;
    }

    return 0;
}

/* Retail calls both of these out of line. Without the pragma, MWCC inlines
 * TestLocalSweepVsFacePlaneAndPolygon into TestSweepVsFaceMesh, or (when that
 * one is kept out) TestSweepVsFaceMesh into PushSweepEndOutOfNode. */
#pragma dont_inline on

/**
 * @note Address: 0x800B3D4C
 * @note Size: 0x244
 * @note Match: 99.86% (fuzzy) 4 (objcmp) 4 (rawdiff) equivalent
 *
 * TestSweepVsFacePlaneAndPolygon for the segment in ctx->transformedPoints
 * (TestSweepVsFaceMesh's local-space sweep): the start is tested first,
 * the first vertex is looked up again for the end's test, and the push
 * goes to ctx->delta.
 *
 * NonMatching: register allocation.
 */
s32 TestLocalSweepVsFacePlaneAndPolygon(SweepQueryContext *ctx, u16 *face, Vec *vertices, Vec *normal) {
    s32 count = *face++;
    f32 *n = &normal->x;
    Vec *v0 = &vertices[face[0]];
    Vec hit;
    Vec delta;
    f32 dotA, dotB;
    s32 axis, axisA, axisB;

    SubVec(&delta, &ctx->transformedPoints[0], v0);
    dotA = DotVec(&delta, normal);
    if (dotA < -ctx->threshold) {
        return 0;
    }

    SubVec(&delta, &ctx->transformedPoints[1], &vertices[face[0]]);
    dotB = DotVec(&delta, normal);
    if (dotB > ctx->threshold) {
        return 0;
    }

    ScaleAddVec(&hit, normal, -dotB, &ctx->transformedPoints[1]);

    axis = DominantAxis((Vec *) n);

    if (n[axis] > kSegmentIntersectZero) {
        axisB = g_planeAxisPairs[axis * 2 + 0];
        axisA = g_planeAxisPairs[axis * 2 + 1];
    } else {
        axisA = g_planeAxisPairs[axis * 2 + 0];
        axisB = g_planeAxisPairs[axis * 2 + 1];
    }

    if (PointInsideFace(vertices, face, count, axisA, axisB, &hit)) {
        ScaleVec(&ctx->delta, normal, ctx->threshold - dotB);
        return 1;
    }
    return 0;
}

/* TestLocalSweepVsFacePlaneAndPolygon, now decompiled - note its own 2nd/4th params are
 * the face index list and face normal respectively, i.e. `face`/`faceNormal`
 * play SWAPPED roles here versus AccumulateSweepAgainstFaceRecordList's call into TestSweepVsFacePlaneAndPolygon. */

/**
 * @note Address: 0x800B3C44
 * @note Size: 0x108
 * @note Match: 100%
 *
 * Sibling of AccumulateSweepAgainstFaceRecordList - same walk over
 * a collision face mesh's normals and length-prefixed face index lists,
 * but calls TestLocalSweepVsFacePlaneAndPolygon per face instead of
 * TestSweepVsFacePlaneAndPolygon, and returns as soon as any face matches (no
 * accumulation pass). If `shape` is NULL, uses `node`'s own shape (its
 * `+0x14` u16 indexes g_scene->shapeTable) - otherwise uses it
 * directly, so callers can either pass a resolved shape or let this
 * function resolve one from a record. Builds an orientation matrix from
 * `node` via BuildNodeWorldToLocalMtx, transforms `ctx->srcPoints[2]` into
 * `ctx->transformedPoints[2]` via the confirmed 4-arg TransformPoints,
 * then stores their delta (transformedPoints[1] - transformedPoints[0])
 * into `ctx->delta` - the same real `SweepQueryContext` (see
 * include/game/SweepQueryContext.h) every other consumer in this
 * cluster shares; `ctx` here is built the same way by an as-yet-
 * unidentified caller. `ctx` is typed `SweepQueryContext *` directly: keeping
 * it as `void*` with a separate `u8*` alias local costs an extra `mr` copy
 * retail doesn't have. `faceNormal`/`face` are computed from one shared
 * `tmp = vertices + vertexCount` temporary (`faceNormal = tmp; face = tmp +
 * normalCount;`): retail keeps the pre-`faceNormal` sum in its own register
 * and copies it into `faceNormal`'s register with an extra `mr`. The loop is
 * a `while` with `i++` as its own statement between `faceNormal++` and
 * `face += ...`, matching retail's relative order of those updates. The local
 * declaration order `faceNormal, face, vertices, i` reproduces retail's
 * register assignment (MWCC assigns saved registers r26-r31 by first-use scan
 * order over that list).
 */
s32 TestSweepVsFaceMesh(SweepQueryContext *ctx, Actor *node, ShapeRecord *shape) {
    Vec *faceNormal;
    u16 *face;
    Vec *vertices;
    s32 i;
    AlignedMtx44 mtx;

    if (shape == NULL) {
        ShapeTable *table = g_scene->shapeTable;
        u16 idx = node->shapeIndex;
        shape = table->entries[idx].shape;
    }

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, ctx->transformedPoints, ctx->srcPoints, 2);

    SubVec(&ctx->delta, &ctx->transformedPoints[1], &ctx->transformedPoints[0]);

    vertices = shape->faceMesh.vertices;
    {
        Vec *tmp = vertices + shape->faceMesh.vertexCount;
        faceNormal = tmp;
        face = (u16 *) (tmp + shape->faceMesh.normalCount);
    }

    i = 0;
    while (i < shape->faceMesh.faceCount) {
        u16 len;

        if (TestLocalSweepVsFacePlaneAndPolygon(ctx, face, vertices, faceNormal) != 0) {
            return 1;
        }

        len = *face;
        faceNormal++;
        i++;
        face += len + 1;
    }

    return 0;
}
#pragma dont_inline reset

/* The query's radius. */
static inline f32 GetSweepThreshold(SweepQueryContext *ctx) {
    return ctx->threshold;
}

/* How far to push a point that is `depth` past a cap plane back out: twice
 * the depth, the other way. */
static inline f32 CapPushOut(f32 depth) {
    return kSweepTwo * -depth;
}

/**
 * @note Address: 0x800B3768
 * @note Size: 0x4DC
 * @note Match: 99.68% (fuzzy) 10 (objcmp) 10 (rawdiff) equivalent
 *
 * The capsule kind of PushSweepEndOutOfNode: a vertical cylinder with flat
 * caps at the node's local extentMax.y and extentMin.y, its radius from the
 * shape table plus the sweep's threshold. Takes the sweep's points into the
 * node's frame (the second is where the sweep ends) and, unless both are
 * clear above or below the caps, sets `ctx->delta` to the push that moves the
 * end out and returns 1:
 *  - a sweep that moves (|delta|^2 over kSegmentIntersectEpsilon) first
 *    looks for where it crosses the top cap's plane heading down and the
 *    bottom cap's heading up; a crossing within the radius pushes along the
 *    cap's normal, kSweepTwo times the end's depth behind the plane;
 *  - otherwise an end that is within the radius of the origin and between
 *    the caps is pushed back along the sweep's heading by its depth in the
 *    radius;
 *  - a sweep that does not move pushes an end so placed straight out from
 *    the axis, to the radius.
 *
 * The cap push is computed once, in `capPush`, and used by both cap
 * blocks. Each cap plane is filled in place and the end height is read
 * before the threshold, as in TestSegmentVsCapsuleNode.
 *
 * NonMatching, equivalent to retail: register numbering only.
 */
s32 PushPointOutOfCapsule(SweepQueryContext *ctx, Actor *node) {
    AlignedMtx44 worldToLocal;
    Vec hit;
    Vec delta;
    Plane plane;
    f32 threshold;
    f32 reach;
    f32 reachSq;
    f32 lenSq;
    f32 capPush;
    f32 endY;

    BuildNodeWorldToLocalMtx(worldToLocal.m, node);
    TransformPoints(worldToLocal.m, ctx->transformedPoints, ctx->srcPoints, 2);
    endY = ctx->transformedPoints[1].y;
    threshold = GetSweepThreshold(ctx);
    if (((endY - threshold) > node->extentMax.y - kCapBandSlack && (ctx->transformedPoints[0].y - threshold) > node->extentMax.y - kCapBandSlack)
        || ((endY + threshold) < node->extentMin.y
            && (ctx->transformedPoints[0].y + threshold) < node->extentMin.y)) {
        return 0;
    }
    /* Inline copy of GetActorShape: calling it changes this function's code. */
    reach = g_scene->shapeTable->entries[node->shapeIndex].shape->radius + threshold;
    SubVec(&delta, &ctx->transformedPoints[1], &ctx->transformedPoints[0]);
    reachSq = reach * reach;
    if (DotVec(&delta, &delta) > kSegmentIntersectEpsilon) {
        plane.normal.x = kSegmentIntersectZero;
        plane.normal.y = kSegmentIntersectOne;
        plane.normal.z = kSegmentIntersectZero;
        plane.d = -node->extentMax.y;
        if (CrossesPlane(&plane, &delta, &ctx->transformedPoints[0], &hit) && LengthSqXZ(hit.x, hit.z) < reachSq) {
            capPush = CapPushOut(plane.d + DotVec(&plane.normal, &ctx->transformedPoints[1]));
            ScaleVec(&ctx->delta, &plane.normal, capPush);
            return 1;
        }
        plane.normal.x = kSegmentIntersectZero;
        plane.normal.y = kBottomCapNormalY;
        plane.normal.z = kSegmentIntersectZero;
        plane.d = node->extentMin.y;
        if (CrossesPlane(&plane, &delta, &ctx->transformedPoints[0], &hit) && LengthSqXZ(hit.x, hit.z) < reachSq) {
            capPush = CapPushOut(plane.d + DotVec(&plane.normal, &ctx->transformedPoints[1]));
            ScaleVec(&ctx->delta, &plane.normal, capPush);
            return 1;
        }
        lenSq = DotVec(&ctx->transformedPoints[1], &ctx->transformedPoints[1]);
        if (lenSq < reachSq && ctx->transformedPoints[1].y <= node->extentMax.y
            && ctx->transformedPoints[1].y >= node->extentMin.y) {
            NormalizeVec3(&delta);
            ScaleVec(&ctx->delta, &delta, -(reach - FastSqrt(lenSq)));
            return 1;
        }
    } else {
        lenSq = DotVec(&ctx->transformedPoints[1], &ctx->transformedPoints[1]);
        if (lenSq < reachSq && ctx->transformedPoints[1].y <= node->extentMax.y
            && ctx->transformedPoints[1].y >= node->extentMin.y) {
            hit.x = ctx->transformedPoints[1].x;
            hit.y = kSegmentIntersectZero;
            hit.z = ctx->transformedPoints[1].z;
            ScaleVec(&ctx->delta, &hit, reach / ComputeDistance3D(&hit.x));
            return 1;
        }
    }
    return 0;
}

/* Artificial register-allocator perturbation for PushSweepEndOutOfNode
 * (found with the permuter): returns its argument. */
static inline f32 PassReach(f32 reach) {
    return reach;
}

/**
 * @note Address: 0x800B32D0
 * @note Size: 0x498
 * @note Match: 100%
 *
 * Whether the point `to`, taken `radius` thick, is inside `node`, and if so
 * moves it out along the way of least depth. `from` is where the sweep that
 * brought `to` here started (only the meshes and the capsule look at it).
 * The depth vector is made by what `node` is: a render slot with skinned
 * mesh records (TestSweepVsSkinnedMeshEntry), a face node or a node with
 * face meshes flagged 0x20 (TestSweepVsFaceMesh, each of them until one is hit), a
 * capsule (PushPointOutOfCapsule), a sphere (pushed straight away from its centre to
 * its shape radius plus `radius`, the one kind that skips the node's frame)
 * or a box. The box takes `to` into its frame and, if it is within `radius`
 * of all six faces (g_nodeOutsidePlanes, patched with the node's extents),
 * pushes it out of the face it is nearest to. The mesh, capsule and box
 * pushes are turned back out of the node's frame before they are added to
 * `to`.
 *
 * Matches only with the artificial PassReach call around the reach sum
 * (see that helper); without it the float registers of the sphere's push
 * and of the constants loaded at the top differ (21 differences).
 */
BOOL PushSweepEndOutOfNode(Actor *node, Actor *mover, Vec *from, Vec *to, f32 radius) {
    Vec offset;
    AlignedMtx44 localToWorld;
    SweepQueryContext ctx;
    s32 hit = 0;
    ShapeRecord *mesh;

    ctx.self = mover;
    ctx.threshold = radius;
    ctx.srcPoints[0] = *from;
    ctx.srcPoints[1] = *to;
    ctx.winnerNode = NULL;
    ctx.bestFraction = kCollisionFltMax;
    ctx.delta0.z = ctx.delta0.y = ctx.delta0.x = kSegmentIntersectZero;
    if (node->type == ACTOR_TYPE_RENDER_SLOT && (((RenderSlotExtraData *) node->extraData)->link->flags & 1)) {
        hit = TestSweepVsSkinnedMeshEntry(&ctx, node, ((RenderSlotExtraData *) node->extraData)->link);
    } else if (node->flags & ACTOR_FLAG_FACE) {
        hit = TestSweepVsFaceMesh(&ctx, node, NULL);
    } else {
        mesh = GetShapeTableFaceMeshes(g_scene->shapeTable, node->shapeIndex);
        if (mesh != NULL) {
            do {
                if (mesh->flags & 0x20) {
                    hit = TestSweepVsFaceMesh(&ctx, node, mesh);
                }
                mesh = mesh->faceMesh.next;
            } while (hit == 0 && mesh != NULL);
        } else {
            switch (node->flags & ACTOR_FLAG_SHAPE_KIND_MASK) {
            case 0:
            case 1:
                hit = PushPointOutOfBox(&ctx, node);
                break;
            case 3:
                hit = PushPointOutOfCapsule(&ctx, node);
                break;
            case 2: {
                f32 reach;
                f32 lenSq;
                BOOL inside;

                SubVec(&offset, &ctx.srcPoints[1], &node->pos);
                /* Inline copy of GetActorShape: calling it changes this function's code.
                 * Artificial: PassReach does nothing, but retail's register
                 * allocation needs the sum to cross a call boundary. */
                reach = PassReach(g_scene->shapeTable->entries[node->shapeIndex].shape->radius + ctx.threshold);
                lenSq = DotVec(&offset, &offset);
                if (lenSq < reach * reach) {
                    inside = TRUE;
                    ScaleVec(&ctx.delta0, &offset, reach * FastInvSqrt(lenSq) - kSegmentIntersectOne);
                } else {
                    inside = FALSE;
                }
                if (inside) {
                    AddVecInPlace(to, &ctx.delta0);
                    return 1;
                }
                break;
            }
            }
        }
    }
    if (hit != 0) {
        BuildNodeLocalToWorldMtx(localToWorld.m, node);
        RotatePoint(&ctx.delta0, &ctx.delta, localToWorld.m);
        AddVecInPlace(to, &ctx.delta0);
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x800B30A0
 * @note Size: 0x230
 * @note Match: 99.86% (fuzzy) 4 (objcmp) 4 (rawdiff) equivalent
 *
 * Tests the sweep from ctx->srcPoints[0] to [1] against one face of a
 * mesh: `face` is its u16 vertex count followed by indices into
 * `vertices`, `normal` its plane normal. The sweep's end must be no more
 * than GetSweepThreshold(ctx) in front of the plane and its start no more than
 * that behind it, and the end, dropped onto the plane, must lie inside the
 * face (PointInsideFace). On a hit writes the push `normal * (threshold -
 * dotB)` to ctx->delta0 and returns 1.
 *
 * Retail keeps it out of line in its one caller,
 * AccumulateSweepAgainstFaceRecordList.
 *
 * NonMatching: inside PointInsideFace, retail loads the projected point's
 * two coordinates into f7/f9 the other way round (4 raw diffs). Swapping
 * the pointA/pointB declarations or their uses, or the edge-test operand
 * order, makes this and its sibling callers worse.
 */
#pragma dont_inline on
s32 TestSweepVsFacePlaneAndPolygon(SweepQueryContext *ctx, u16 *face, Vec *vertices, Vec *normal) {
    s32 count = *face++;
    f32 *n = &normal->x;
    Vec *v0 = &vertices[face[0]];
    Vec hit;
    Vec delta;
    f32 dotA, dotB;
    s32 axis, axisA, axisB;

    SubVec(&delta, &ctx->srcPoints[1], v0);
    dotB = DotVec(&delta, normal);
    if (dotB > GetSweepThreshold(ctx)) {
        return 0;
    }

    SubVec(&delta, &ctx->srcPoints[0], v0);
    dotA = DotVec(&delta, normal);
    if (dotA < -GetSweepThreshold(ctx)) {
        return 0;
    }

    ScaleAddVec(&hit, normal, -dotB, &ctx->srcPoints[1]);

    axis = DominantAxis((Vec *) n);

    if (n[axis] > kSegmentIntersectZero) {
        axisB = g_planeAxisPairs[axis * 2 + 0];
        axisA = g_planeAxisPairs[axis * 2 + 1];
    } else {
        axisA = g_planeAxisPairs[axis * 2 + 0];
        axisB = g_planeAxisPairs[axis * 2 + 1];
    }

    if (PointInsideFace(vertices, face, count, axisA, axisB, &hit)) {
        ScaleVec(&ctx->delta0, normal, GetSweepThreshold(ctx) - dotB);
        return 1;
    }
    return 0;
}
#pragma dont_inline reset

/**
 * @note Address: 0x800B2F74
 * @note Size: 0x12C
 * @note Match: 100%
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
    u16 idx;
    u16 vertexCount;
    u16 normalCount;
    ShapeRecord *shape;
    Vec *normal;
    u16 *face;
    Vec *vertices;
    s32 i;
    s32 found = 0;

    record.self = actor;
    record.threshold = threshold;
    record.srcPoints[0] = actor->pos;
    record.srcPoints[1] = *target;
    record.bestFraction = kCollisionFltMax;

    idx = node->shapeIndex;
    shape = mgr->shapeTable->entries[idx].shape;
    vertices = shape->faceMesh.vertices;
    vertexCount = shape->faceMesh.vertexCount;
    normalCount = shape->faceMesh.normalCount;
    normal = vertices + vertexCount;
    face = (u16 *) (vertices + vertexCount + normalCount);

    for (i = 0; i < shape->faceMesh.faceCount; i++) {
        if (TestSweepVsFacePlaneAndPolygon(&record, face, vertices, normal) != 0) {
            found = 1;
            AddVec(hitPosOut, &record.srcPoints[1], &record.delta0);
            record.srcPoints[1] = *hitPosOut;
        }

        face += *face + 1;
        normal++;
    }

    return found;
}

/**
 * @note Address: 0x800B2DB8
 * @note Size: 0x1BC
 * @note Match: 100%
 *
 * TestSweepVsSkinnedMeshEntry with the plain six-sided box test.
 */
s32 TestSweepVsStaticMeshEntry(SweepQueryContext *ctx, Actor *node, ParsedBlobHeader *entry) {
    AlignedMtx44 mtx;
    f32 bounds[6];
    s32 i;

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, ctx->transformedPoints, ctx->srcPoints, 2);
    PoseActorSkeleton(node, FALSE);

    for (i = 0; i < entry->recordCount; i++) {
        ShapeRecord *record = entry->recordTable[i];

        if (record->flags & SHAPE_RECORD_DISABLED) {
            SkinnedMeshEntry *mesh = &record->skinnedMesh;
            Vec *vertices;
            s32 j;
            u16 *face;

            if (mesh->blendStreamByteLen != 0) {
                vertices = g_skinnedVertices;
                BlendVertexSkinningWeights(mesh, bounds, g_skinnedVertices);
                face = (u16 *) ((u8 *) mesh->positions + mesh->vertexCount * sizeof(Vec) + mesh->blendStreamByteLen);
            } else {
                vertices = mesh->positions;
                face = (u16 *) ((u8 *) mesh->positions + mesh->vertexCount * sizeof(Vec) + mesh->normalCount * sizeof(Vec));
            }

            {
                if (!(ctx->transformedPoints[0].x + GetSweepThreshold(ctx) < bounds[0]) && !(ctx->transformedPoints[0].x - GetSweepThreshold(ctx) > bounds[3]) &&
                    !(ctx->transformedPoints[0].y + GetSweepThreshold(ctx) < bounds[1]) && !(ctx->transformedPoints[0].y - GetSweepThreshold(ctx) > bounds[4]) &&
                    !(ctx->transformedPoints[0].z + GetSweepThreshold(ctx) < bounds[2]) && !(ctx->transformedPoints[0].z - GetSweepThreshold(ctx) > bounds[5])) {
                    for (j = 0; j < mesh->faceCount; j++) {
                        if (TestSweepVsFaceWithComputedNormal(ctx, face, vertices) != 0) {
                            return 1;
                        }
                        face = &face[face[0] + 1];
                    }
                }
            }
        }
    }

    return 0;
}

/**
 * @note Address: 0x800B2AEC
 * @note Size: 0x2CC
 * @note Match: 99.89% (fuzzy) 4 (objcmp) 4 (rawdiff) equivalent
 *
 * TestSweepVsFacePlaneAndPolygon for a mesh entry's face (the sweep in
 * ctx->transformedPoints) whose normal is not stored: it is computed from
 * the face's first three vertices. The start may be at most
 * kSweepBehindFaceEpsilon behind the plane; the push goes to ctx->delta.
 *
 * NonMatching: register allocation.
 */
s32 TestSweepVsFaceWithComputedNormal(SweepQueryContext *ctx, u16 *face, Vec *vertices) {
    s32 count = *face++;
    Vec *v0 = &vertices[face[0]];
    Vec *v1 = &vertices[face[1]];
    Vec *v2 = &vertices[face[2]];
    Vec hit;
    Vec delta;
    Vec normal;
    f32 dotA, dotB;
    s32 axis, axisA, axisB;

    ComputeTriangleNormal(&normal, v0, v1, v2);

    SubVec(&delta, &ctx->transformedPoints[0], v0);
    dotA = DotVec(&delta, &normal);
    if (dotA < kSweepBehindFaceEpsilon) {
        return 0;
    }

    SubVec(&delta, &ctx->transformedPoints[1], v0);
    dotB = DotVec(&delta, &normal);
    if (dotB > GetSweepThreshold(ctx)) {
        return 0;
    }

    ScaleAddVec(&hit, &normal, -dotB, &ctx->transformedPoints[1]);

    axis = DominantAxis(&normal);

    if ((&normal.x)[axis] > kSegmentIntersectZero) {
        axisB = g_planeAxisPairs[axis * 2 + 0];
        axisA = g_planeAxisPairs[axis * 2 + 1];
    } else {
        axisA = g_planeAxisPairs[axis * 2 + 0];
        axisB = g_planeAxisPairs[axis * 2 + 1];
    }

    if (PointInsideFace(vertices, face, count, axisA, axisB, &hit)) {
        ScaleVec(&ctx->delta, &normal, GetSweepThreshold(ctx) - dotB);
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x800B2928
 * @note Size: 0x1C4
 * @note Match: 100%
 *
 * Sweeps the segment in `ctx` (srcPoints, moved into `node`'s local space)
 * against the collision meshes of `node`'s model (`entry`, its parsed blob):
 * every SHAPE_RECORD_DISABLED record whose mesh, skinned to the current
 * pose when it has blend weights, has a bounding box the sweep's start
 * reaches within GetSweepThreshold(ctx). The box test skips an axis's lower bound
 * unless the previous axis's upper bound failed (TestSweepVsStaticMeshEntry
 * tests all six). An unskinned mesh leaves `bounds` holding the last
 * skinned one's box, as retail does. Returns 1 on the first face hit.
 */
s32 TestSweepVsSkinnedMeshEntry(SweepQueryContext *ctx, Actor *node, ParsedBlobHeader *entry) {
    AlignedMtx44 mtx;
    f32 bounds[6];
    s32 i;

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, ctx->transformedPoints, ctx->srcPoints, 2);
    PoseActorSkeleton(node, FALSE);

    for (i = 0; i < entry->recordCount; i++) {
        ShapeRecord *record = entry->recordTable[i];

        if (record->flags & SHAPE_RECORD_DISABLED) {
            SkinnedMeshEntry *mesh = &record->skinnedMesh;
            Vec *vertices;
            s32 j;
            u16 *face;

            if (mesh->blendStreamByteLen != 0) {
                vertices = g_skinnedVertices;
                BlendVertexSkinningWeights(mesh, bounds, g_skinnedVertices);
                face = (u16 *) ((u8 *) mesh->positions + mesh->vertexCount * sizeof(Vec) + mesh->blendStreamByteLen);
            } else {
                vertices = mesh->positions;
                face = (u16 *) ((u8 *) mesh->positions + mesh->vertexCount * sizeof(Vec) + mesh->normalCount * sizeof(Vec));
            }

            {
                if (!(ctx->transformedPoints[0].x + GetSweepThreshold(ctx) < bounds[0]) &&
                    (!(ctx->transformedPoints[0].x - GetSweepThreshold(ctx) > bounds[3]) || !(ctx->transformedPoints[0].y + GetSweepThreshold(ctx) < bounds[1])) &&
                    (!(ctx->transformedPoints[0].y - GetSweepThreshold(ctx) > bounds[4]) || !(ctx->transformedPoints[0].z + GetSweepThreshold(ctx) < bounds[2])) &&
                    !(ctx->transformedPoints[0].z - GetSweepThreshold(ctx) > bounds[5])) {
                    for (j = 0; j < mesh->faceCount; j++) {
                        if (TestSweepVsFaceWithComputedNormal(ctx, face, vertices) != 0) {
                            return 1;
                        }
                        face = &face[face[0] + 1];
                    }
                }
            }
        }
    }

    return 0;
}

/**
 * @note Address: 0x800B27CC
 * @note Size: 0x158
 * @note Match: 100%
 *
 * Slab test of the line through `start` and `end` (t = 0 at start, 1 at
 * end) against `node`'s bounding box: fills g_nodeOutsidePlanes' distance
 * terms from the box and narrows the line's range, starting from the whole
 * line, against each face. A face the line runs parallel to rejects it
 * when `start` is outside that face; an empty range rejects it. Returns 1
 * when the line enters the box at or after `start`, otherwise whether some
 * face bounded its exit.
 */
s32 ClipSegmentAgainstAabbPlanes(Actor *node, Vec *start, Vec *end) {
    BoxPlane *plane = g_nodeOutsidePlanes;
    Vec delta;
    f32 tNear;
    f32 tFar;
    s32 i;

    SubVec(&delta, end, start);
    plane[0].dist = node->extentMin.x;
    tNear = kCollisionNegFltMax;
    plane[1].dist = -node->extentMax.z;
    tFar = kCollisionFltMax;
    plane[2].dist = -node->extentMax.x;
    plane[3].dist = node->extentMin.z;
    plane[4].dist = -node->extentMax.y;
    plane[5].dist = node->extentMin.y;

    for (i = 0; i < 6; i++) {
        f32 denom = DotVec(&delta, &plane[i].normal);
        f32 dist = plane[i].dist + DotVec(start, &plane[i].normal);
        f32 t;

        if (fabsf(denom) < kSegmentIntersectEpsilon) {
            if (dist > 0.0f) {
                return 0;
            }
            continue;
        }
        t = -dist / denom;
        if (denom < 0.0f) {
            if (t > tFar) {
                return 0;
            }
            if (t > tNear) {
                tNear = t;
            }
        } else {
            if (t < tNear) {
                return 0;
            }
            if (t < tFar) {
                tFar = t;
            }
        }
    }
    if (tNear >= 0.0f) {
        return 1;
    }
    return tFar < kCollisionFltMax;
}
