#include <dolphin/types.h>
#include "game/CollectSweepPathNodes.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/SweepQuery.h"
#include "game/UnitAxes.h"
#include "game/NodeTouchesSweepPath.h"
#include "game/fn_800B60C8.h"

/**
 * @note Address: 0x80040644
 * @note Size: 0x3D0
 * @note Match: 96.87% (fuzzy)
 *
 * Builds g_sweepQuery for the part of `path` from `first`: its frame has the
 * horizontal direction from the first point to the last as axes[2], up as
 * axes[1] and the cross of the two as axes[0]; `frameMin`/`frameMax` get the
 * extent of the points in it (zero to the path's horizontal length along
 * axes[2], and across and up from the first point), and the box and origin
 * the first point, grown to hold every other. A path with no horizontal
 * length is left alone. fn_800B60C8 then finds the nodes in the box; each one
 * that NodeTouchesSweepPath says the path touches is moved onto `sweep->touchedNodes`
 * and marked.
 *
 * NonMatching: register numbering (retail's loop and frame setup use r4/r7
 * where this uses r5/r8, and a different float register for zero).
 */
s32 CollectSweepPathNodes(MotionSweep *sweep, Vec *path, s32 first, s32 count) {
    Vec *dir = (Vec *) g_sweepQuery.axes[2];
    Vec *start = path + first;
    Vec *point;
    Vec rel;
    f32 length;
    s32 i;
    CollisionNode *node;

    length = ComputeNormalizedXZDelta(dir, start, &(path + count)[-1]);
    if (length < lbl_8029D2A8) {
        return 0;
    }
    *(Vec *) g_sweepQuery.axes[1] = g_unitAxes[1];
    CrossVec((Vec *) g_sweepQuery.axes[1], dir, (Vec *) g_sweepQuery.axes[0]);
    g_sweepQuery.frameMin.x = lbl_8029D27C;
    g_sweepQuery.frameMin.y = lbl_8029D27C;
    g_sweepQuery.frameMin.z = lbl_8029D27C;
    g_sweepQuery.frameMax.x = lbl_8029D27C;
    g_sweepQuery.frameMax.y = lbl_8029D27C;
    g_sweepQuery.frameMax.z = length;
    g_sweepQuery.boxMax = *start;
    g_sweepQuery.boxMin = *start;
    g_sweepQuery.origin = *start;
    g_sweepQuery.hasToLocal = 0;

    point = path + (first + 1);
    for (i = first + 1; i < count; i++, point++) {
        f32 across;

        SubVec(&rel, point, start);
        across = g_sweepQuery.axes[2][2] * rel.x - dir->x * rel.z;
        if (g_sweepQuery.frameMax.x < across) {
            g_sweepQuery.frameMax.x = across;
        } else if (g_sweepQuery.frameMin.x > across) {
            g_sweepQuery.frameMin.x = across;
        }
        if (g_sweepQuery.frameMax.y < rel.y) {
            g_sweepQuery.frameMax.y = rel.y;
        } else if (g_sweepQuery.frameMin.y > rel.y) {
            g_sweepQuery.frameMin.y = rel.y;
        }
        if (g_sweepQuery.boxMin.x > point->x) {
            g_sweepQuery.boxMin.x = point->x;
        }
        if (g_sweepQuery.boxMin.y > point->y) {
            g_sweepQuery.boxMin.y = point->y;
        }
        if (g_sweepQuery.boxMin.z > point->z) {
            g_sweepQuery.boxMin.z = point->z;
        }
        if (g_sweepQuery.boxMax.x < point->x) {
            g_sweepQuery.boxMax.x = point->x;
        }
        if (g_sweepQuery.boxMax.y < point->y) {
            g_sweepQuery.boxMax.y = point->y;
        }
        if (g_sweepQuery.boxMax.z < point->z) {
            g_sweepQuery.boxMax.z = point->z;
        }
    }

    if (fn_800B60C8(&g_sweepQuery)) {
        BuildSweepQueryToLocal(&g_sweepQuery);

        count -= first;
        node = g_sweepQuery.hits;
        while (node != NULL) {
            if (NodeTouchesSweepPath(&g_sweepQuery, node, start, count)) {
                CollisionNode *next = node->resultNext;

                node->resultNext = sweep->touchedNodes;
                sweep->touchedNodes = node;
                node->flags |= SWEEP_NODE_FLAG_CONTACT;
                node = next;
            } else {
                node = node->resultNext;
            }
        }
        return 1;
    }
    return 0;
}
