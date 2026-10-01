#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/FastSqrt.h"
#include "game/PsVec.h"
#include "game/PlaneOutcode.h"
#include "game/Scene.h"
#include "game/AlignedMtx44.h"
#include "game/SharedConstants.h"
#include "game/fabsf.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kSegmentIntersectEpsilon; /* small positive epsilon, 1e-7f */
extern const f32 kSegmentIntersectZero; /* 0.0f */
extern const f32 kSegmentIntersectOne; /* 1.0f - see game/ResolveSweepVsQuadFootprint.c's own
                                         * comment for the shared-address history; here it is
                                         * confirmed to be a genuine 1.0f used both as the lower
                                         * probe's Y offset and as a plane-normal/fraction-bound
                                         * constant. */

/* not independently landed - real signature/behavior unconfirmed. Called
 * here a 2nd time right before the final world-space commit, mirroring
 * game/ResolveActorSweepCollision.c's own identical (mtx, node) re-derive-transform call
 * right after a face hit - presumably produces the inverse/reverse
 * transform needed to map the local-space hit point this function solves
 * for back out to world space. */

/**
 * @note Address: 0x800B3F90
 * @note Size: 0x558
 * @note Match: 61.7% (fuzzy)
 *
 * Tests a vertical probe at `pos` against `node` by its shape (the low two
 * flag bits): the probe is a segment from `pos.y + threshold` down to
 * `pos.y - 1`, moved into the node's local space. Boxes (0 and 1) and
 * capsules (3) test the segment against the top plane (CrossesTopPlane);
 * a box then also needs the crossing point inside its top face (a 4-edge
 * cross-product test) and a capsule inside its radius. A sphere (2)
 * solves the segment against the sphere's quadratic. On a hit the contact
 * point in `out` (which also holds the local-space point while it is being
 * tested) is moved back to world space and 1 is returned. `unused` is
 * never read. Sphere hits write `out` unconditionally; the plane cases
 * skip the write when `out` is NULL.
 *
 * NonMatching: retail keeps the delta and the probe start in registers
 * across the plane test and the loop, where the DotVec / ScaleAddVec
 * helpers reload them from the stack, and its frame is larger.
 */
/* Whether the probe segment (`posB` to `posB + delta`, in the node's local
 * space) crosses the node's top plane going down; on a hit stores the
 * crossing point in `out`. Retail has this inlined in both the box and the
 * capsule cases. */
static inline s32 CrossesTopPlane(f32 top, Vec *delta, Vec *posB, f32 *out) {
    Plane plane;
    f32 denom;
    f32 t;

    plane.normal.x = kSegmentIntersectZero;
    plane.normal.y = kSegmentIntersectOne;
    plane.normal.z = kSegmentIntersectZero;
    plane.d = -top;
    denom = DotVec(delta, &plane.normal);
    if (fabsf(denom) < kSegmentIntersectEpsilon) {
        return 0;
    }
    if (denom > kSegmentIntersectZero) {
        return 0;
    }
    t = -(plane.d + DotVec(posB, &plane.normal)) / denom;
    if (t <= kSegmentIntersectZero || t >= kSegmentIntersectOne) {
        return 0;
    }
    if (out != NULL) {
        ScaleAddVec((Vec *) out, delta, t, posB);
    }
    return 1;
}

s32 TestVerticalProbeVsCollisionNode(void *node, void *unused, f32 *pos, f32 *out, f32 threshold) {
    CollisionNode *n = (CollisionNode *) node;
    Vec probes[2];
    Vec delta;
    AlignedMtx44 mtx;
    s32 hit = 0;

    probes[0].x = pos[0];
    probes[0].y = pos[1] + threshold;
    probes[0].z = pos[2];
    probes[1].x = pos[0];
    probes[1].y = pos[1] - kSegmentIntersectOne;
    probes[1].z = pos[2];

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, probes, probes, 2);
    SubVec(&delta, &probes[1], &probes[0]);

    switch (n->flags & 3) {
    case 0:
    case 1:
        /* types 0/1: the box's top face, a 4-edge cross-product test */
        if (CrossesTopPlane(n->extentMax.y, &delta, &probes[0], out)) {
            f32 cornerX[4];
            f32 cornerZ[4];
            f32 prevX, prevZ;
            s32 k;
            s32 inside = 1;

            cornerX[0] = n->extentMin.x;
            cornerX[1] = n->extentMax.x;
            cornerX[2] = n->extentMax.x;
            cornerX[3] = n->extentMin.x;
            cornerZ[0] = n->extentMax.z;
            cornerZ[1] = n->extentMax.z;
            cornerZ[2] = n->extentMin.z;
            cornerZ[3] = n->extentMin.z;
            prevX = cornerX[3];
            prevZ = cornerZ[3];
            for (k = 0; k < 4; k++) {
                f32 edgeX = cornerX[k] - prevX;
                f32 edgeZ = cornerZ[k] - prevZ;
                f32 cross = edgeX * (out[2] - prevZ) - edgeZ * (out[0] - prevX);

                if (cross >= kSegmentIntersectZero) {
                    inside = 0;
                    break;
                }
                prevX = cornerX[k];
                prevZ = cornerZ[k];
            }
            hit = inside;
        }
        break;
    case 3:
        if (CrossesTopPlane(n->extentMax.y, &delta, &probes[0], out)) {
            ShapeRecord *shape = g_scene->shapeTable->entries[n->shapeIndex].shape;
            f32 radius = shape->radius;

            hit = (out[0] * out[0] + out[2] * out[2]) < (radius * radius);
        }
        break;
    case 2: {
        Vec center;
        Vec toCenter;
        ShapeRecord *shape;
        f32 radius, lenSq, dot, distSq, disc;

        center.x = (n->extentMin.x + n->extentMax.x) * kHalf + n->pos.x;
        center.y = (n->extentMin.y + n->extentMax.y) * kHalf + n->pos.y;
        center.z = (n->extentMin.z + n->extentMax.z) * kHalf + n->pos.z;
        SubVec(&toCenter, &center, &probes[0]);
        shape = g_scene->shapeTable->entries[n->shapeIndex].shape;
        radius = shape->radius;
        lenSq = DotVec(&delta, &delta);
        dot = DotVec(&toCenter, &delta);
        distSq = DotVec(&toCenter, &toCenter);
        disc = lenSq * (radius * radius) - (lenSq * distSq - dot * dot);
        if (disc >= kSegmentIntersectZero) {
            f32 t = (dot - FastSqrt(disc)) / lenSq;

            if (t < kSegmentIntersectOne) {
                ScaleAddVec((Vec *) out, &delta, t, &probes[0]);
                hit = 1;
            }
        }
        break;
    }
    }

    if (hit) {
        BuildNodeLocalToWorldMtx(mtx.m, node);
        TransformPoint(out, out, mtx.m);
        return 1;
    }

    return 0;
}
