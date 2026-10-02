#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BoxPlane.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/FastSqrt.h"
#include "game/GetShapeTableFaceMeshes.h"
#include "game/PsVec.h"
#include "game/PushSweepEndOutOfNode.h"
#include "game/RenderSlotExtraData.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/SweepQueryContext.h"
#include "game/TestSweepVsSkinnedMeshEntry.h"
#include "game/TransformPoints.h"
#include "game/fabsf.h"
#include "game/PushPointOutOfCapsule.h"
#include "game/TestSweepVsFaceMesh.h"

/* The box kind of node: takes the sweep's points into the node's frame and
 * sets `ctx->delta` to the push out of the box's face nearest the second
 * point, unless that point is more than `ctx->threshold` away from a face. */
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
    best = lbl_8029ED5C;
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

/**
 * @note Address: 0x800B32D0
 * @note Size: 0x498
 * @note Match: 98.96% (fuzzy)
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
 * NonMatching: float register numbering in the sphere's push and the
 * constants loaded at the top (the earlier retail registers are f2/f0 where
 * this takes f0/f1); the instructions are all there.
 */
BOOL PushSweepEndOutOfNode(Actor *node, Actor *self, Vec *from, Vec *to, f32 radius) {
    Vec offset;
    AlignedMtx44 localToWorld;
    SweepQueryContext ctx;
    s32 hit = 0;
    ShapeRecord *mesh;

    ctx.self = self;
    ctx.threshold = radius;
    ctx.srcPoints[0] = *from;
    ctx.srcPoints[1] = *to;
    ctx.winnerNode = NULL;
    ctx.bestFraction = lbl_8029ED5C;
    ctx.delta0.x = kSegmentIntersectZero;
    ctx.delta0.y = kSegmentIntersectZero;
    ctx.delta0.z = kSegmentIntersectZero;
    if (node->treeState == 4 && (((RenderSlotExtraData *) node->extraData)->link->flags & 1)) {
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
                reach = g_scene->shapeTable->entries[node->shapeIndex].shape->radius + ctx.threshold;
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
