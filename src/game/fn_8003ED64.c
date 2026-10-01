#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <stdlib.h>
#include "game/CollectAabbNodesAlongClippedSegment.h"
#include "game/CollisionNode.h"
#include "game/SweepContact.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SweepQuery.h"
#include "game/fn_8003ED64.h"
#include "game/fn_8003F13C.h"
#include "game/CollectSweepPathNodes.h"


/* Appends the contacts of the sweep with the nodes of `list` that its path
 * passes to the sweep's contact list. */
static inline void CollectSweepContacts(MotionSweep *sweep, CollisionNode *list, Vec *points) {
    s16 apexStep = sweep->apexStep;
    u16 count = sweep->pathCount;
    CollisionNode *node;

    if (CollectAabbNodesAlongClippedSegment(&g_sweepQuery, list, &points[0].x, &(points + count)[-1].x)) {
        BuildSweepQueryToLocal(&g_sweepQuery);
        for (node = g_sweepQuery.hits; node != NULL; node = node->resultNext) {
            s32 added = fn_8003F13C(&g_sweepQuery, node, points, count, apexStep, &sweep->contacts[sweep->contactCount]);

            if (added > 0) {
                sweep->contactCount += added;
                node->flags |= SWEEP_NODE_FLAG_CONTACT;
            }
        }
    }
}

/**
 * @note Address: 0x8003ED64
 * @note Size: 0x3C8
 * @note Match: 100% (fuzzy)
 *
 * Collects what the sweep along `sweep->path` hits. Clears the contact mark
 * (0x80000) on every live pool node of type above 2, has CollectSweepPathNodes find
 * the nodes it touches, then for each of the scene's two collision-node lists
 * (field0x18, then field0x14) finds the nodes the path's segment (first to
 * last point) passes, builds the query's world-to-frame matrix on first use
 * (the transpose of its axes, moved by -origin), and appends what
 * fn_8003F13C reports for each node to the contact list, marking the node.
 * The contacts are then sorted. Returns 0 (at once when there is no path).
 */
s32 fn_8003ED64(MotionSweep *sweep) {
    u8 *pool;
    CollisionNode *node;
    s32 i;
    Vec *points;

    sweep->touchedNodes = NULL;
    sweep->contactCount = 0;
    if (sweep->path == NULL) {
        return 0;
    }
    pool = (u8 *) g_scene->actorPool;
    node = (CollisionNode *) pool;
    for (i = 0; i < ((s32 *) pool)[2]; i++) {
        if (*(u8 *) ((u8 *) node + 0x26) > 2) {
            *(u32 *) ((u8 *) node + 0x20) &= ~SWEEP_NODE_FLAG_CONTACT;
        }
        node = (CollisionNode *) ((u8 *) node + 0x80);
    }
    points = GetIndexedElementData(sweep->path);
    CollectSweepPathNodes(sweep, points, 0, sweep->pathCount);
    CollectSweepContacts(sweep, g_scene->field0x18, points);
    CollectSweepContacts(sweep, g_scene->field0x14, points);
    if (sweep->contactCount > 1) {
        qsort(sweep->contacts, sweep->contactCount, sizeof(SweepContact), CompareSweepContacts);
    }
    return 0;
}
