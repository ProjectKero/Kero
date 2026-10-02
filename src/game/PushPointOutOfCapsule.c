#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/CapPlane.h"
#include "game/FastSqrt.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/PlaneOutcode.h"
#include "game/PsVec.h"
#include "game/PushPointOutOfCapsule.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/SweepQueryContext.h"
#include "game/TransformPoints.h"
#include "game/Vec3NormalizeH.h"

/**
 * @note Address: 0x800B3768
 * @note Size: 0x4DC
 * @note Match: 89.70% (fuzzy)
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
 * NonMatching: retail fuses the cap crossing's x*x + z*z into one fmadds
 * (the same residual as TestSegmentVsCapsuleNode), keeps one fewer saved
 * float register and orders the paired-single setup differently around the
 * shape lookup.
 */
s32 PushPointOutOfCapsule(SweepQueryContext *ctx, Actor *node) {
    AlignedMtx44 worldToLocal;
    Vec hit;
    Vec delta;
    Plane plane;
    f32 threshold;
    f32 topBand;
    f32 reach;
    f32 reachSq;
    f32 lenSq;

    BuildNodeWorldToLocalMtx(worldToLocal.m, node);
    TransformPoints(worldToLocal.m, ctx->transformedPoints, ctx->srcPoints, 2);
    threshold = ctx->threshold;
    topBand = node->extentMax.y - kCapBandSlack;
    if (((ctx->transformedPoints[1].y - threshold) > topBand && (ctx->transformedPoints[0].y - threshold) > topBand)
        || ((ctx->transformedPoints[1].y + threshold) < node->extentMin.y
            && (ctx->transformedPoints[0].y + threshold) < node->extentMin.y)) {
        return 0;
    }
    SubVec(&delta, &ctx->transformedPoints[1], &ctx->transformedPoints[0]);
    reach = g_scene->shapeTable->entries[node->shapeIndex].shape->radius + threshold;
    reachSq = reach * reach;
    if (DotVec(&delta, &delta) > kSegmentIntersectEpsilon) {
        MakeCapPlane(&plane, kSegmentIntersectOne, -node->extentMax.y);
        if (CrossesPlane(&plane, &delta, &ctx->transformedPoints[0], &hit) && (hit.x * hit.x + hit.z * hit.z) < reachSq) {
            ScaleVec(&ctx->delta, &plane.normal,
                     kSweepTwo * -(plane.d + DotVec(&plane.normal, &ctx->transformedPoints[1])));
            return 1;
        }
        MakeCapPlane(&plane, kBottomCapNormalY, node->extentMin.y);
        if (CrossesPlane(&plane, &delta, &ctx->transformedPoints[0], &hit) && (hit.x * hit.x + hit.z * hit.z) < reachSq) {
            ScaleVec(&ctx->delta, &plane.normal,
                     kSweepTwo * -(plane.d + DotVec(&plane.normal, &ctx->transformedPoints[1])));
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
