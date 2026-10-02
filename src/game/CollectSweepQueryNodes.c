#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/TransformPoint.h"
#include "game/Scene.h"
#include "game/TestPointWithinScaledRadiusOfAabb.h"
#include "game/PsVec.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/TransformPoints.h"
#include "game/PSMathAsm.h"
#include "game/ComputeTriangleNormal.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/AlignedMtx44.h"
#include "game/TestSphereVsOrientedBoxNode.h"
#include "game/PlaneOutcode.h"
#include "game/BoxPlane.h"
#include "game/TestAabbAgainstFrustum.h"
#include "game/CollectSweepQueryNodes.h"
#include "game/GetShapeTableFaceMeshes.h"
#include "game/QueryCollisionTreeRange.h"
#include "game/SweepQuery.h"
#include "game/ShapeRecord.h"

/* One retail unit (fused from TestPointWithinScaledRadiusOfAabb, TestSphereVsOrientedBoxNode and
 * TestAabbAgainstFrustum, which CollectSweepQueryNodes inlines or calls). */

/**
 * @note Address: 0x800B5B54
 * @note Size: 0x10C
 * @note Match: 92.96% (fuzzy)
 *
 * `a`'s shape's radius, scaled by `a->scale.x`, is the test radius. Computes a
 * world position via `TransformPoint(&pos, a+0x38, c)` (`c` forwarded
 * straight through - dead here otherwise, per DrawItemListSetup.c/
 * RenderSlotItems.c's confirmed 3-arg TransformPoint signature), then for
 * each of pos.x/y/z clamps against `b`'s min corner (+0x0/+0x4/+0x8) and
 * max corner (+0xc/+0x10/+0x14) - classic point-to-AABB clamped squared
 * distance - and returns whether the accumulated squared distance is
 * within radius^2. Sibling of SegmentHitsPlane (same previously-
 * unclaimed 33-function cluster, same kSegmentIntersectZero constant, here reused
 * by retail as both the axis-clamp threshold and the sum accumulator's
 * initial value - kept as the same extern rather than a literal to stay
 * byte-faithful regardless of its exact value). NonMatching: prologue/
 * frame shape and overall control flow are exact (confirmed via full
 * instruction diff), but the running-sum accumulator lands in a
 * different register than retail chose for the axis-2/3 fmadds target,
 * needing an extra `fmr` retail doesn't have - a register-allocation
 * tie-break, not a logic gap. Tried a short decomp-permuter search
 * (best score 1585 vs base 2105, ~5 min unattended); every "improved"
 * candidate it found actually drops or duplicates a real `sum +=` update
 * (a correctness-breaking mutation the difflib-based scorer can't see -
 * see kero_permuter_setup memory's AcquireResourceSlot precedent for the
 * same false-positive mechanism), so none are safe to port back. Real
 * logic/operand roles fully confirmed via disasm cross-check. Re-ran
 * longer (~3200 iterations, -j 8, GC/2.7 + `-use_lmw_stmw on`) after the
 * Actor struct conversion - same pattern held, best score 1855
 * vs base 2140, still no zero-score/safe candidate found.
 */
s32 TestPointWithinScaledRadiusOfAabb(Actor *a1, Vec *b, Mtx44 c) {
    f32 *box = &b->x;
    ShapeTable *table = g_scene->shapeTable;
    u16 idx = a1->shapeIndex;
    ShapeRecord *shape = table->entries[idx].shape;
    f32 radius = shape->radius;
    f32 pos[3];
    f32 sum;
    f32 d;

    radius *= a1->scale.x;
    TransformPoint(pos, &a1->pos, c);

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

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* the 12 edges of a cube, indexing the 8 transformed corners below */
typedef struct {
    u8 v0, v1;
} EdgeIdx;
extern EdgeIdx lbl_8024FE00[12];

/* the 6 quad faces of a cube, same vertex-index convention as lbl_8024FE00 */
typedef struct {
    u8 v0, v1, v2, v3;
} FaceIdx;
extern FaceIdx lbl_8024FE18[6];

/* delta.xz = b - a (paired-single, x/y then z/pad - same ComputeVec4Delta
 * idiom used throughout this cluster, see game/fn_80025F50.c). */
static void ComputeVtxDeltaXZ(register f32 *dst, register void *a, register void *b) {
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    f3, 0(b), 1, 0
        psq_l    f0, 0(a), 1, 0
        psq_l    f2, 8(b), 1, 0
        ps_sub   f3, f3, f0
        psq_l    f1, 8(a), 1, 0
        ps_sub   f2, f2, f1
        psq_st   f3, 0(dst), 0, 0
        psq_st   f2, 8(dst), 1, 0
    }
#endif // clang-format on
}

/**
 * @note Address: 0x800B5C60
 * @note Size: 0x390
 * @note Match: 81.49% (fuzzy)
 *
 * Sphere-vs-oriented-bounding-box collision test (query point = the
 * local-space origin after transforming `b`'s 8 corners into `a`'s own
 * frame; radius from the SAME shape lookup as
 * game/TestPointWithinScaledRadiusOfAabb.c: `radiusSq = shape->radius^2`
 * for `a`'s shape). Builds a matrix from `a` via
 * BuildNodeWorldToLocalMtx, transforms `b`'s 8 points through it via TransformPoints.
 *
 * Loop 1 (12 iterations, `lbl_8024FE00`'s 12 cube edges): for each edge,
 * finds the closest point to the origin on segment [vtxA,vtxB] in the
 * XZ plane (Y ignored throughout, a ground-plane game) via the standard
 * clamped-projection formula, calling the still-undecompiled
 * ComputeXZInverseDistance for the interior-projection case. Returns 1 immediately
 * if any edge's closest-point distance-squared is under radiusSq.
 *
 * Loop 2 (6 iterations, `lbl_8024FE18`'s 6 cube faces): for each face,
 * builds its normal via game/ComputeTriangleNormal.c, computes
 * the plane constant, guards against a near-zero Y-extent (skip if
 * `|normal.y * (a->0x30-a->0x24)| < kSegmentIntersectEpsilon`), computes a
 * parametric Y-clip value and requires it strictly inside
 * `(kSegmentIntersectZero, kSegmentIntersectOne)`, then tests the origin against all 4
 * quad edges via 2D cross products (pure scalar, no radius term - this
 * loop tests exact face containment, complementing loop 1's edge/radius
 * test). Returns 1 if a face passes every check.
 *
 * Returns 0 if neither loop finds a hit. Real struct/field names beyond
 * the confirmed offsets are unconfirmed. First-pass control flow
 * confirmed via m2c against build/GKREB2/asm/auto_01_800B5C60_text.s
 * (m2c decoded everything except the 2 paired-single chunks m2c can't
 * handle, both hand-transcribed here). NonMatching, 190/912 bytes - the
 * biggest and most intricate function in this cluster (previously
 * deferred as too complex in an earlier pass). 2 real bugs found and
 * fixed while chasing this: several squared-sum/dot-product expressions
 * needed splitting into 2 sequential statements (matching retail's
 * fused fmadds accumulation order) instead of one combined `a*a+b*b`
 * expression; and the 4 face-edge cross products needed an explicit
 * separate-subtract-then-negate-then-fmadd form (matching retail's
 * `fneg`+`fmadds`) rather than the algebraically-equal but
 * differently-compiled `a*(c-d)-b*(e-f)` subtract form. Tried a
 * `ps_abs`-based asm fix for the face-loop's guard computation
 * (retail's own instruction); it forced a register class the compiler
 * didn't want, regressing the diff, and was reverted. Remaining
 * residual is register-numbering/scheduling noise, not further logic
 * bugs, confirmed via a full instruction-level diff pass.
 */
s32 TestSphereVsOrientedBoxNode(Actor *a1, Vec *b) {
    ShapeTable *table = g_scene->shapeTable;
    u16 idx = a1->shapeIndex;
    ShapeRecord *shape = table->entries[idx].shape;
    f32 radiusSq = shape->radius * shape->radius;
    AlignedMtx44 mtx;
    f32 pts[8][3] __attribute__((aligned(8)));
    s32 i;

    BuildNodeWorldToLocalMtx(mtx.m, a1);
    TransformPoints(mtx.m, pts, b, 8);

    for (i = 0; i < 12; i++) {
        register u8 *vtxA = (u8 *) pts[lbl_8024FE00[i].v0];
        register u8 *vtxB = (u8 *) pts[lbl_8024FE00[i].v1];
        f32 hi = a1->extentMin.y;
        f32 lo = a1->extentMax.y;
        s32 hit;

        if (*(f32 *) (vtxA + 4) < hi && *(f32 *) (vtxB + 4) < hi) {
            hit = 0;
        } else if (*(f32 *) (vtxA + 4) > lo && *(f32 *) (vtxB + 4) > lo) {
            hit = 0;
        } else {
            f32 delta[3] __attribute__((aligned(8)));
            f32 lenSq;
            f32 distSq;

            ComputeVtxDeltaXZ(delta, vtxA, vtxB);
            lenSq = delta[0] * delta[0];
            lenSq = delta[2] * delta[2] + lenSq;

            if (lenSq < kSegmentIntersectEpsilon) {
                f32 ax = *(f32 *) (vtxA + 0);
                f32 az = *(f32 *) (vtxA + 8);
                distSq = ax * ax;
                distSq = az * az + distSq;
            } else {
                f32 ax = *(f32 *) (vtxA + 0);
                f32 az = *(f32 *) (vtxA + 8);
                f32 tNum;

                tNum = delta[0] * ax;
                tNum = delta[2] * az + tNum;
                tNum = -tNum;

                if (tNum <= kSegmentIntersectZero) {
                    distSq = ax * ax;
                    distSq = az * az + distSq;
                } else if (tNum >= lenSq) {
                    f32 bx = *(f32 *) (vtxB + 0);
                    f32 bz = *(f32 *) (vtxB + 8);
                    distSq = bx * bx;
                    distSq = bz * bz + distSq;
                } else {
                    f32 cross;

                    cross = delta[0] * az;
                    cross = -delta[2] * ax + cross;
                    distSq = cross * ComputeXZInverseDistance(delta);
                    distSq = distSq * distSq;
                }
            }

            hit = (distSq > radiusSq) ? 0 : 1;
        }

        if (hit != 0) {
            return 1;
        }
    }

    for (i = 0; i < 6; i++) {
        register u8 *pv0 = (u8 *) pts[lbl_8024FE18[i].v0];
        register u8 *pv1 = (u8 *) pts[lbl_8024FE18[i].v1];
        u8 *pv2 = (u8 *) pts[lbl_8024FE18[i].v2];
        u8 *pv3 = (u8 *) pts[lbl_8024FE18[i].v3];
        f32 normal[3] __attribute__((aligned(8)));
        f32 d;
        f32 normalY;
        f32 boxHeight;
        f32 guard;

        ComputeTriangleNormal(normal, pv0, pv1, pv2);

        d = -DotVec((Vec *) pv0, (Vec *) normal);
        normalY = normal[1];

        boxHeight = a1->extentMax.y - a1->extentMin.y;
        guard = normalY * boxHeight;
        if (guard < 0.0f) {
            guard = -guard;
        }

        if (guard >= kSegmentIntersectEpsilon) {
            f32 maxY = a1->extentMin.y;
            f32 t = -(normalY * maxY + d) / (normalY * boxHeight);

            if (t > kSegmentIntersectZero) {
            if (t < kSegmentIntersectOne) {
                f32 e0z = *(f32 *) (pv0 + 8);
                f32 e0x = *(f32 *) (pv0 + 0);
                f32 e1x = *(f32 *) (pv1 + 0);
                f32 e1z = *(f32 *) (pv1 + 8);
                f32 dx, dz, cross;

                dx = e1x - e0x;
                dz = e1z - e0z;
                cross = -e0z * dx;
                cross = e0x * dz + cross;

                if (cross < kSegmentIntersectZero) {
                    f32 e2x = *(f32 *) (pv2 + 0);
                    f32 e2z = *(f32 *) (pv2 + 8);

                    dx = e2x - e1x;
                    dz = e2z - e1z;
                    cross = -e1z * dx;
                    cross = e1x * dz + cross;

                    if (cross < kSegmentIntersectZero) {
                        f32 e3x = *(f32 *) (pv3 + 0);
                        f32 e3z = *(f32 *) (pv3 + 8);

                        dx = e3x - e2x;
                        dz = e3z - e2z;
                        cross = -e2z * dx;
                        cross = e2x * dz + cross;

                        if (cross < kSegmentIntersectZero) {
                            dx = e0x - e3x;
                            dz = e0z - e3z;
                            cross = -e3z * dx;
                            cross = e3x * dz + cross;

                            if (cross < kSegmentIntersectZero) {
                                return 1;
                            }
                        }
                    }
                }
            }
            }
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

/**
 * @note Address: 0x800B5FF0
 * @note Size: 0xD8
 * @note Match: 100% (fuzzy)
 *
 * `a`'s own AABB (extentMin at +0x20, extentMax at +0x2c - confirmed by
 * cross-referencing this function's 6 plane-distance patches against
 * g_nodeInsidePlanes's real fixed normal directions) defines 6 half-space culling
 * planes. Builds a matrix from `a` via BuildNodeWorldToLocalMtx,
 * transforms 8 points read from `b` through it via TransformPoints, then
 * tests each transformed point against all 6 planes
 * (ComputePointPlaneOutcode) and AND-reduces the per-point "outside" bitmasks
 * together - the classic "AABB entirely outside a single plane" frustum-cull
 * test. Returns 1 (potentially visible) if no single plane rejected every
 * point, 0 (culled) otherwise. Sibling of
 * BuildAabbCorners/TestSphereVsOrientedBoxNode in the same
 * previously-unclaimed 33-function cluster - `b` is presumably an
 * already-built 8-corner point array (0x60 bytes) like BuildAabbCorners
 * produces.
 */
s32 TestAabbAgainstFrustum(Actor *a, Vec *b) {
    AlignedMtx44 mtx;
    f32 pts[8][3];
    s32 i;
    s32 mask;

    BuildNodeWorldToLocalMtx(mtx.m, a);
    TransformPoints(mtx.m, pts, b, 8);

    g_nodeInsidePlanes[0].dist = -a->extentMin.x;
    g_nodeInsidePlanes[1].dist = a->extentMax.z;
    g_nodeInsidePlanes[2].dist = a->extentMax.x;
    g_nodeInsidePlanes[3].dist = -a->extentMin.z;
    g_nodeInsidePlanes[4].dist = a->extentMax.y;
    g_nodeInsidePlanes[5].dist = -a->extentMin.y;

    mask = 0x3f;
    for (i = 0; i < 8; i++) {
        mask &= ComputePointPlaneOutcode(pts[i], 6, (Plane *) g_nodeInsidePlanes);
    }

    return mask == 0;
}

/**
 * @note Address: 0x800B60C8
 * @note Size: 0x618
 * @note Match: 98.60% (fuzzy)
 *
 * Fills `query->hits` with the nodes of the scene that touch the query's
 * oriented box (the extent `frameMin`..`frameMax` in the frame of `axes` at
 * `origin`), linked through resultNext, and returns whether there are any.
 * The candidates are the nodes whose bounds overlap `boxMin`..`boxMax`; the
 * box is turned into its eight world-space corners (`frameCorners`) and each
 * candidate is tested by what it is: a face node or a node with face meshes
 * flagged 0x20 against its box or the mesh's, a box node
 * (TestAabbAgainstFrustum, and the mesh version), a capsule against the
 * corners (TestSphereVsOrientedBoxNode), a sphere by the distance from its
 * position in the query frame to the box (TestPointWithinScaledRadiusOfAabb).
 *
 * NonMatching: the sphere test's clamped-distance sum takes f1 where retail
 * has f2 (the same register residual as TestPointWithinScaledRadiusOfAabb).
 */
s32 CollectSweepQueryNodes(SweepQuery *query) {
    Actor *node;
    Actor *hit;
    Actor *next;
    ShapeRecord *mesh;
    f32 (*toWorld)[4] = query->toWorld;
    f32 (*axes)[3] = query->axes;
    f32 box[2][3];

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
                        BuildSweepQueryToLocal(query, kSegmentIntersectZero, kSegmentIntersectOne);
                        if (TestPointWithinScaledRadiusOfAabb(node, &query->frameMin, query->toLocal)) {
                            hit = node;
                        }
                        break;
                    }
                }
            }
        }
        next = node->resultNext;
        if (hit != NULL) {
            hit->resultNext = query->hits;
            query->hits = hit;
        }
        node = next;
    }
    return query->hits != NULL;
}
