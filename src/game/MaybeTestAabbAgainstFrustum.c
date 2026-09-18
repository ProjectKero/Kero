#include <dolphin/types.h>
#include "game/TransformPoints.h"
#include "game/PlaneOutcode.h"
#include "game/BuildNodeWorldToLocalMtx.h"


/* 6 axis-aligned half-space planes, each {normal[3], dist}; normals are
 * fixed .data constants (+X, -Z, -X, +Z, -Y, +Y in that order), only
 * `dist` gets patched per-call below. Shared scratch, not owned by any
 * one file - see game/OpCopyActorManagerLookupFieldsToExtraData.c-style raw-cast convention for why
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
 * `a`'s own AABB (max at +0x20/+0x24/+0x28, min at +0x2c/+0x30/+0x34 -
 * confirmed by cross-referencing this function's 6 plane-distance patches
 * against lbl_8024FDA0's real fixed normal directions) defines 6 half-space
 * culling planes. Builds a matrix from `a` via BuildNodeWorldToLocalMtx,
 * transforms 8 points read from `b` through it via TransformPoints, then
 * tests each transformed point against all 6 planes
 * (ComputePointPlaneOutcode) and AND-reduces the per-point "outside" bitmasks
 * together - the classic "AABB entirely outside a single plane" frustum-cull
 * test. Returns 1 (potentially visible) if no single plane rejected every
 * point, 0 (culled) otherwise. Sibling of
 * BuildAabbCorners/TestSphereVsOrientedBoxNode in the same
 * previously-unclaimed 33-function cluster - `b` is presumably an
 * already-built 8-corner point array (0x60 bytes) like BuildAabbCorners
 * produces. Needed `mtx` 16-byte aligned (matching the project's existing
 * `Mtx44 __attribute__((aligned(16)))` convention, e.g.
 * game/MaybeRotateAndNormalizeBaseVectorsAndSetFlag1.c) to get retail's
 * dynamic stack-realignment prologue - without it MWCC uses a plain static
 * frame and the whole function diffs.
 */
s32 MaybeTestAabbAgainstFrustum(u8 *a, void *b) {
    f32 mtx[16] __attribute__((aligned(16)));
    f32 pts[8][3];
    s32 i;
    s32 mask;

    BuildNodeWorldToLocalMtx(mtx, a);
    TransformPoints(mtx, pts, b, 8);

    lbl_8024FDA0[0].dist = -*(f32 *) (a + 0x20);
    lbl_8024FDA0[1].dist = *(f32 *) (a + 0x34);
    lbl_8024FDA0[2].dist = *(f32 *) (a + 0x2c);
    lbl_8024FDA0[3].dist = -*(f32 *) (a + 0x28);
    lbl_8024FDA0[4].dist = *(f32 *) (a + 0x30);
    lbl_8024FDA0[5].dist = -*(f32 *) (a + 0x24);

    mask = 0x3f;
    for (i = 0; i < 8; i++) {
        mask &= ComputePointPlaneOutcode(pts[i], 6, (Plane *) lbl_8024FDA0);
    }

    return mask == 0;
}
