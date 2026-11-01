#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Mtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/AlignedMtx44.h"
#include "game/ClassifyAabbCorners.h"
#include "game/BuildNodeWorldAabbCorners.h"
#include "game/PlaneOutcode.h"
#include "game/SceneCamera.h"
#include "game/AccumulateCornerExtents.h"
#include "game/Actor.h"
#include "game/AsmQualifier.h"

/**
 * @note Address: 0x8012C8F4
 * @note Size: 0x1BC
 * @note Match: 100%
 *
 * Produces the 8 world-space corners of `node`'s own local AABB
 * (`extentMin`/`extentMax`) into `out[8]`, always building the node's
 * local-to-world matrix first via BuildNodeLocalToWorldMtx (`scratch`).
 *
 * - If `ACTOR_FLAG_ROTATED` is set: writes the 8 corners out directly (the
 *   same min/max pattern as BuildAabbCorners), then transforms all 8
 *   through `scratch` via TransformPoints.
 * - Otherwise (axis-aligned node): a faster paired-single path that scales
 *   and translates each extent directly (no matrix multiply, since the
 *   basis is identity), giving the same 8 corners the rotated path would.
 *
 * Sole caller: ResolveActorSweepCollision's face branch
 * (`BuildNodeWorldAabbCorners(initOut, self, initScratch)`). `scratch` (the
 * matrix) is otherwise unused by that caller once this returns.
 *
 * Asm: paired-single code.
 */
void BuildNodeWorldAabbCorners(register Vec *out, register Actor *node, Mtx44 scratch) {
    BuildNodeLocalToWorldMtx(scratch, node);

    if (node->flags & ACTOR_FLAG_ROTATED) {
        out[0].x = node->extentMin.x;
        out[0].y = node->extentMax.y;
        out[0].z = node->extentMax.z;
        out[1].x = node->extentMax.x;
        out[1].y = node->extentMax.y;
        out[1].z = node->extentMax.z;
        out[2].x = node->extentMax.x;
        out[2].y = node->extentMax.y;
        out[2].z = node->extentMin.z;
        out[3].x = node->extentMin.x;
        out[3].y = node->extentMax.y;
        out[3].z = node->extentMin.z;
        out[4].x = node->extentMin.x;
        out[4].y = node->extentMin.y;
        out[4].z = node->extentMax.z;
        out[5].x = node->extentMax.x;
        out[5].y = node->extentMin.y;
        out[5].z = node->extentMax.z;
        out[6].x = node->extentMax.x;
        out[6].y = node->extentMin.y;
        out[6].z = node->extentMin.z;
        out[7].x = node->extentMin.x;
        out[7].y = node->extentMin.y;
        out[7].z = node->extentMin.z;

        TransformPoints(scratch, out, out, 8);
        return;
    }

    {
        register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5;
#ifndef __MWERKS__
        Vec lo;
        Vec hi;
#endif

#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_2, 0x20(node), 0, 0
            psq_l    ps_3, 0x28(node), 1, 0
            psq_l    ps_4, 0x2c(node), 0, 0
            psq_l    ps_5, 0x34(node), 1, 0
        }
#else // clang-format on
        lo = node->extentMin;
        hi = node->extentMax;
#endif

        if (node->flags & ACTOR_FLAG_SCALED) {
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l    ps_0, 0x68(node), 0, 0
                psq_l    ps_1, 0x70(node), 1, 0
                ps_mul   ps_2, ps_2, ps_0
                ps_mul   ps_3, ps_3, ps_1
                ps_mul   ps_4, ps_4, ps_0
                ps_mul   ps_5, ps_5, ps_1
            }
#else // clang-format on
            lo.x *= node->scale.x;
            lo.y *= node->scale.y;
            lo.z *= node->scale.z;
            hi.x *= node->scale.x;
            hi.y *= node->scale.y;
            hi.z *= node->scale.z;
#endif
        }

#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l      ps_0, 0x38(node), 0, 0
            psq_l      ps_1, 0x40(node), 1, 0
            ps_add     ps_4, ps_4, ps_0
            ps_add     ps_2, ps_2, ps_0
            ps_add     ps_5, ps_5, ps_1
            psq_st     ps_4, 0xc(out), 0, 0
            ps_add     ps_3, ps_3, ps_1
            ps_merge01 ps_0, ps_2, ps_4
            psq_st     ps_5, 0x14(out), 1, 0
            psq_st     ps_2, 0x54(out), 0, 0
            psq_st     ps_3, 0x5c(out), 1, 0
            psq_st     ps_2, 0x30(out), 0, 0
            ps_merge01 ps_2, ps_4, ps_2
            psq_st     ps_5, 0x38(out), 1, 0
            psq_st     ps_4, 0x18(out), 0, 0
            psq_st     ps_3, 0x20(out), 1, 0
            psq_st     ps_0, 0x0(out), 0, 0
            psq_st     ps_5, 0x8(out), 1, 0
            psq_st     ps_0, 0x24(out), 0, 0
            psq_st     ps_3, 0x2c(out), 1, 0
            psq_st     ps_2, 0x3c(out), 0, 0
            psq_st     ps_5, 0x44(out), 1, 0
            psq_st     ps_2, 0x48(out), 0, 0
            psq_st     ps_3, 0x50(out), 1, 0
        }
#else // clang-format on
        {
                lo.x += node->pos.x;
            lo.y += node->pos.y;
            lo.z += node->pos.z;
            hi.x += node->pos.x;
            hi.y += node->pos.y;
            hi.z += node->pos.z;

            out[0].x = lo.x;
            out[0].y = hi.y;
            out[0].z = hi.z;
            out[1] = hi;
            out[2].x = hi.x;
            out[2].y = hi.y;
            out[2].z = lo.z;
            out[3].x = lo.x;
            out[3].y = hi.y;
            out[3].z = lo.z;
            out[4].x = lo.x;
            out[4].y = lo.y;
            out[4].z = hi.z;
            out[5].x = hi.x;
            out[5].y = lo.y;
            out[5].z = hi.z;
            out[6].x = hi.x;
            out[6].y = lo.y;
            out[6].z = lo.z;
            out[7] = lo;
        }
#endif
    }
}

/**
 * @note Address: 0x8012C874
 * @note Size: 0x80
 * @note Match: 100%
 *
 * Classifies a box's 8 corners against `planeCount` planes: 1 if every
 * corner is inside all of them, -1 if every corner is outside one same
 * plane, 0 if the box straddles.
 */
s32 ClassifyAabbCorners(Vec *corners, s32 planeCount, Plane *planes) {
    s32 i;
    s32 allOutside = 0x3F;
    s32 anyOutside = 0;

    for (i = 0; i < 8; i++) {
        s32 code = ComputePointPlaneOutcode(&corners[i].x, planeCount, planes);
        allOutside &= code;
        anyOutside |= code;
    }
    if (anyOutside == 0) {
        return 1;
    }
    if (allOutside != 0) {
        return -1;
    }
    return 0;
}

/**
 * @note Address: 0x8012C780
 * @note Size: 0xF4
 * @note Match: 100%
 *
 * Writes the 8 corners of the axis-aligned box spanned by `min`/`max` into
 * `dest`, picking min or max per axis for each of the 8 combinations:
 *   dest[0] = (min.x, max.y, max.z)
 *   dest[1] = (max.x, max.y, max.z)
 *   dest[2] = (max.x, max.y, min.z)
 *   dest[3] = (min.x, max.y, min.z)
 *   dest[4] = (min.x, min.y, max.z)
 *   dest[5] = (max.x, min.y, max.z)
 *   dest[6] = (max.x, min.y, min.z)
 *   dest[7] = (min.x, min.y, min.z)
 * then tail-calls TransformPoints(mtx, dest, dest, 8), transforming the
 * corners in place by `mtx`.
 */
void BuildAabbCorners(Vec *dest, Vec *min, Vec *max, Mtx44 mtx) {

    dest[0].x = min->x;
    dest[0].y = max->y;
    dest[0].z = max->z;
    dest[1].x = max->x;
    dest[1].y = max->y;
    dest[1].z = max->z;
    dest[2].x = max->x;
    dest[2].y = max->y;
    dest[2].z = min->z;
    dest[3].x = min->x;
    dest[3].y = max->y;
    dest[3].z = min->z;
    dest[4].x = min->x;
    dest[4].y = min->y;
    dest[4].z = max->z;
    dest[5].x = max->x;
    dest[5].y = min->y;
    dest[5].z = max->z;
    dest[6].x = max->x;
    dest[6].y = min->y;
    dest[6].z = min->z;
    dest[7].x = min->x;
    dest[7].y = min->y;
    dest[7].z = min->z;

    TransformPoints(mtx, dest, dest, 8);
}

/**
 * @note Address: 0x8012C5C4
 * @note Size: 0x1BC
 * @note Match: 100%
 *
 * Grows the running bounds (*outMin, *outMax) by `node`'s local box in
 * world space: builds the node's local-to-world matrix
 * (BuildNodeLocalToWorldMtx), lists the box's eight corners from
 * extentMin/extentMax, transforms them (TransformPoints) and folds them in
 * with the paired-single min/max idiom (ACCUMULATE_CORNER_EXTENTS).
 * MergeAabbTreeRecursive calls it across a node chain, so the bounds
 * arrive pre-seeded.
 */
void ResolveNodeAabb(Actor *node, register Vec *outMin, register Vec *outMax) {
    AlignedMtx44 mtx;
    Vec corners[8];
    register Vec *pCorners;
    register s32 loopCount;
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7;

    BuildNodeLocalToWorldMtx(mtx.m, node);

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
    corners[4].x = node->extentMin.x;
    corners[4].y = node->extentMin.y;
    corners[4].z = node->extentMax.z;
    corners[5].x = node->extentMax.x;
    corners[5].y = node->extentMin.y;
    corners[5].z = node->extentMax.z;
    corners[6].x = node->extentMax.x;
    corners[6].y = node->extentMin.y;
    corners[6].z = node->extentMin.z;
    corners[7].x = node->extentMin.x;
    corners[7].y = node->extentMin.y;
    corners[7].z = node->extentMin.z;

    TransformPoints(mtx.m, corners, corners, 8);

    pCorners = corners;
    loopCount = 2;
    ACCUMULATE_CORNER_EXTENTS(pCorners, outMin, outMax, loopCount);
}

/**
 * @note Address: 0x8012C52C
 * @note Size: 0x98
 * @note Match: 100%
 *
 * Classifies `node`'s world-space box (built with view's +0xD0 matrix)
 * against `planeCount` planes, as ClassifyAabbCorners (inlined here).
 */
s32 ClassifyNodeWorldAabbCorners(SceneView *view, Actor *node, s32 planeCount, Plane *planes) {
    Vec corners[8];

    BuildNodeWorldAabbCorners(corners, node, view->modelMtx.m);
    return ClassifyAabbCorners(corners, planeCount, planes);
}
