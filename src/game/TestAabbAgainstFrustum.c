#include <dolphin/types.h>
#include "game/TransformPoints.h"
#include "game/PlaneOutcode.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/AlignedMtx44.h"
#include "game/CollisionNode.h"
#include "game/TestAabbAgainstFrustum.h"


/* 6 axis-aligned half-space planes, each {normal[3], dist}; normals are
 * fixed .data constants (+X, -Z, -X, +Z, -Y, +Y in that order), only
 * `dist` gets patched per-call below. Shared scratch, not owned by any
 * one file - see game/OpCopySceneLookupFieldsToExtraData.c-style raw-cast convention for why
 * this stays untyped-extern rather than claiming an Object() for it. */
typedef struct {
    f32 normal[3];
    f32 dist;
} CullPlane;

extern CullPlane lbl_8024FDA0[6];

/**
 * @note Address: 0x800B5FF0
 * @note Size: 0xD8
 * @note Match: 100% (fuzzy)
 *
 * `a`'s own AABB (extentMin at +0x20, extentMax at +0x2c - confirmed by
 * cross-referencing this function's 6 plane-distance patches against
 * lbl_8024FDA0's real fixed normal directions) defines 6 half-space culling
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
s32 TestAabbAgainstFrustum(CollisionNode *a, Vec *b) {
    AlignedMtx44 mtx;
    f32 pts[8][3];
    s32 i;
    s32 mask;

    BuildNodeWorldToLocalMtx(mtx.m, a);
    TransformPoints(mtx.m, pts, b, 8);

    lbl_8024FDA0[0].dist = -a->extentMin.x;
    lbl_8024FDA0[1].dist = a->extentMax.z;
    lbl_8024FDA0[2].dist = a->extentMax.x;
    lbl_8024FDA0[3].dist = -a->extentMin.z;
    lbl_8024FDA0[4].dist = a->extentMax.y;
    lbl_8024FDA0[5].dist = -a->extentMin.y;

    mask = 0x3f;
    for (i = 0; i < 8; i++) {
        mask &= ComputePointPlaneOutcode(pts[i], 6, (Plane *) lbl_8024FDA0);
    }

    return mask == 0;
}
