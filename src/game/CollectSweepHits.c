#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <stdlib.h>
#include "game/CollectAabbNodesAlongClippedSegment.h"
#include "game/Actor.h"
#include "game/SweepContact.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SweepQuery.h"
#include "game/CollectSweepHits.h"
#include "game/CollectNodeSweepContacts.h"
#include "game/CollectSweepPathNodes.h"


/* Appends the contacts of the sweep with the nodes of `list` that its path
 * passes to the sweep's contact list. */
static inline void CollectSweepContacts(MotionSweep *sweep, Actor *list, Vec *points) {
    s16 apexStep = sweep->apexStep;
    u16 count = sweep->pathCount;
    Actor *node;

    if (CollectAabbNodesAlongClippedSegment(&g_sweepQuery, list, &points[0].x, &(points + count)[-1].x)) {
        BuildSweepQueryToLocal(&g_sweepQuery, lbl_8029D27C, lbl_8029D278);
        for (node = g_sweepQuery.hits; node != NULL; node = node->resultNext) {
            s32 added = CollectNodeSweepContacts(&g_sweepQuery, node, points, count, apexStep, &sweep->contacts[sweep->contactCount]);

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
 * CollectNodeSweepContacts reports for each node to the contact list, marking the node.
 * The contacts are then sorted. Returns 0 (at once when there is no path).
 */
s32 CollectSweepHits(MotionSweep *sweep) {
    u8 *pool;
    Actor *node;
    s32 i;
    Vec *points;

    sweep->touchedNodes = NULL;
    sweep->contactCount = 0;
    if (sweep->path == NULL) {
        return 0;
    }
    pool = (u8 *) g_scene->actorPool;
    node = (Actor *) pool;
    for (i = 0; i < ((s32 *) pool)[2]; i++) {
        if (*(u8 *) ((u8 *) node + 0x26) > 2) {
            *(u32 *) ((u8 *) node + 0x20) &= ~SWEEP_NODE_FLAG_CONTACT;
        }
        node = (Actor *) ((u8 *) node + 0x80);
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
