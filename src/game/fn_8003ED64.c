#include <dolphin/types.h>
#include <stdlib.h>
#include "game/CollectAabbNodesAlongClippedSegment.h"
#include "game/CollisionNode.h"
#include "game/SweepContact.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SweepQuery.h"
#include "game/fn_8003ED64.h"
#include "game/fn_8003F13C.h"
#include "game/fn_80040644.h"

extern const f32 lbl_8029D278; /* 1.0f */
extern const f32 lbl_8029D27C; /* 0.0f */

/* The pool node flag fn_8003ED64 clears and sets: the node has a contact in the current sweep. */
#define SWEEP_NODE_FLAG_CONTACT 0x80000

/* Appends the contacts of the sweep with the nodes of `list` that its path
 * passes to the sweep's contact list. */
static inline void CollectSweepContacts(MotionSweep *sweep, CollisionNode *list, u8 *points) {
    s16 kind = sweep->kind;
    u16 count = sweep->pathCount;
    CollisionNode *node;

    if (CollectAabbNodesAlongClippedSegment(&g_sweepQuery, list, (f32 *) points, (f32 *) (points + count * 0xC - 0xC))) {
        if (g_sweepQuery.hasToLocal == 0) {
            f32 (*m)[4] = g_sweepQuery.toLocal;
            f32 (*axes)[3] = g_sweepQuery.axes;

            m[0][0] = axes[0][0];
            m[0][1] = axes[1][0];
            m[0][2] = axes[2][0];
            m[0][3] = lbl_8029D27C;
            m[1][0] = axes[0][1];
            m[1][1] = axes[1][1];
            m[1][2] = axes[2][1];
            m[1][3] = lbl_8029D27C;
            m[2][0] = axes[0][2];
            m[2][1] = axes[1][2];
            m[2][2] = axes[2][2];
            m[2][3] = lbl_8029D27C;
            m[3][0] = -DotVec(&g_sweepQuery.origin, (Vec *) axes[0]);
            m[3][1] = -DotVec(&g_sweepQuery.origin, (Vec *) axes[1]);
            m[3][2] = -DotVec(&g_sweepQuery.origin, (Vec *) axes[2]);
            m[3][3] = lbl_8029D278;
            g_sweepQuery.hasToLocal = 1;
        }
        for (node = g_sweepQuery.hits; node != NULL; node = node->resultNext) {
            s32 added = fn_8003F13C(&g_sweepQuery, node, points, count, kind, &sweep->contacts[sweep->contactCount]);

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
 * (0x80000) on every live pool node of type above 2, has fn_80040644 set up
 * the query, then for each of the scene's two collision-node lists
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
    u8 *points;

    sweep->unk90 = 0;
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
    points = sweep->path->data;
    fn_80040644(sweep, points, 0, sweep->pathCount);
    CollectSweepContacts(sweep, g_scene->field0x18, points);
    CollectSweepContacts(sweep, g_scene->field0x14, points);
    if (sweep->contactCount > 1) {
        qsort(sweep->contacts, sweep->contactCount, sizeof(SweepContact), CompareSweepContacts);
    }
    return 0;
}
