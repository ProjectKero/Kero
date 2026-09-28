#include <dolphin/types.h>
#include "game/LoadPoolNodeTree.h"
#include "game/AllocActorSlot.h"
#include "game/CollisionNode.h"
#include "game/DolphinRuntimeState.h"
#include "game/GameHeap.h"
#include "game/PsVec.h"
#include "game/ServiceLargeStreamBuffer.h"
#include "game/StreamBuffer.h"
#include "game/UnitAxes.h"

/**
 * @note Address: 0x800A1878
 * @note Size: 0x368
 *
 * Builds a course's pool-node tree from `count` PoolNodeInitRecords and
 * returns its root. The records are read from `records` in memory, or, when
 * `stream` is non-NULL, `size` bytes are read into a temporary buffer from
 * `stream` at file offset `records`. Each record becomes one actor-pool
 * node linked under its parent by depth, with shapeIndexBias added to its
 * shape index (the course's shapes are appended after the ones already in
 * the scene's shape table). A node whose basis is not the identity is
 * marked rotated, one with a non-unit scale is marked scaled, and one with
 * a render slot is published in g_renderSlotHandleTable.
 */
CollisionNode *LoadPoolNodeTree(void *actorPool, StreamBuffer *stream, s32 count, PoolNodeInitRecord *records, u32 size, u32 shapeIndexBias) {
    PoolNodeInitRecord *rec;
    s32 i;
    s32 depth;
    CollisionNode *parent;
    CollisionNode *sibling;
    PoolNodeInitRecord *buf;
    CollisionNode *root = NULL;
    CollisionNode *prev;
    CollisionNode *node;
    s32 renderSlot;

    if (stream == NULL) {
        buf = records;
    } else {
        buf = GameHeapAlloc(size);
        SeekStreamBufferSlot(stream, (s32) records, 0);
        ServiceLargeStreamBuffer(buf, size, 1, stream);
    }

    rec = buf;
    prev = NULL;
    sibling = NULL;
    parent = NULL;
    depth = 0;
    for (i = 0; i < count; i++) {
        node = (CollisionNode *) AllocActorSlot(actorPool);
        if (root == NULL) {
            root = node;
        }

        if (rec->depth > depth) {
            depth = rec->depth;
            parent = prev;
            sibling = NULL;
        } else if (rec->depth < depth) {
            for (; depth > rec->depth; depth--) {
                sibling = parent;
                parent = parent->parent;
            }
        }

        node->parent = parent;
        if (parent != NULL && parent->child == NULL) {
            parent->child = node;
        }
        if (sibling != NULL) {
            sibling->next = node;
        }
        sibling = node;

        node->shapeIndex = rec->shapeIndex + shapeIndexBias;
        node->flags = rec->flags & ~POOL_NODE_INIT_BRANCH;
        node->eventIndex = rec->eventIndex;
        if (node->eventIndex >= 0) {
            node->flags |= COLLISION_NODE_FLAG_HAS_EVENT;
        }
        node->treeState = (rec->flags & POOL_NODE_INIT_BRANCH) ? 2 : 3;

        node->pos.x = rec->pos.x;
        node->pos.y = rec->pos.y;
        node->pos.z = rec->pos.z;
        node->basisRow0.x = rec->basis[0].x;
        node->basisRow0.y = rec->basis[0].y;
        node->basisRow0.z = rec->basis[0].z;
        node->basisRow1.x = rec->basis[1].x;
        node->basisRow1.y = rec->basis[1].y;
        node->basisRow1.z = rec->basis[1].z;
        node->basisRow2.x = rec->basis[2].x;
        node->basisRow2.y = rec->basis[2].y;
        node->basisRow2.z = rec->basis[2].z;
        if (0.9999999f > DotVec(&node->basisRow0, &g_unitAxes[0]) || 0.9999999f > DotVec(&node->basisRow1, &g_unitAxes[1]) ||
            0.9999999f > DotVec(&node->basisRow2, &g_unitAxes[2])) {
            node->flags |= COLLISION_NODE_FLAG_ROTATED;
        }

        node->scale.x = rec->scale.x;
        node->scale.y = rec->scale.y;
        node->scale.z = rec->scale.z;
        if (rec->scale.x != 1.0f || rec->scale.y != 1.0f || rec->scale.z != 1.0f) {
            node->flags |= COLLISION_NODE_FLAG_SCALED;
        }

        renderSlot = rec->renderSlot;
        if (renderSlot > 0) {
            node->renderSlot = renderSlot;
            if (renderSlot <= 640) {
                g_renderSlotHandleTable[renderSlot - 1] = (s32) node;
            }
        }

        prev = node;
        rec++;
    }

    if (stream != NULL) {
        GameHeapFree(buf);
    }

    root->flags |= 4;
    return root;
}
