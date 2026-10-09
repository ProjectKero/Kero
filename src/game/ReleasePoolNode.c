#include <dolphin/types.h>
#include "game/PoolNodeList.h"
#include "game/ReleasePoolNode.h"
#include "game/ActorPool.h"
#include "game/SetActorPoolShapeTable.h"
#include "doom/z_zone.h"

/* Real size 0x8 (symbols.txt) despite holding a single function pointer -
 * same double-indirection-looking layout as g_poolNodeListHead, but here
 * only the pointer itself (not a second level of indirection) is read. */
extern void (*g_poolNodeReleaseHook)(void *node);

/**
 * @note Address: 0x8012CAB0
 * @note Size: 0xA4
 * @note Match: 100.00% (fuzzy)
 *
 * Every caller passes the scene's actor pool as `actorPool`, which is
 * never read: the node's own +0xC back-link names its pool. Unlinks `node` via UnlinkPoolNode, and if
 * its "in use" flag (+0x16) was set: calls the optional
 * g_poolNodeReleaseHook, frees `node`'s own +0x74 sub-object via Z_Free
 * unless `node`'s +0x10 flags word has its top bit set, clears the +0x16
 * flag, then pushes `node` onto `node`'s own +0xC pool's freelist (head at
 * the pool's own +0xC, next-link at the freed node's own +0x1C) - a
 * DIFFERENT, simpler singly-linked-list mechanism than
 * UnlinkPoolNode/LinkPoolNode's owner/sibling/child-list one. The entire body
 * is skipped if `node`'s own +8 field (its child-list head, per
 * UnlinkPoolNode/LinkPoolNode) is non-NULL - a node with children isn't
 * released. `pool` must be declared at function scope (before `n`,
 * uninitialized, assigned later) to get retail's r30/r31 register assignment
 * - a locally-scoped declaration at its first use compiles with the two
 * swapped.
 */
void ReleasePoolNode(void *actorPool, void *node) {
    ActorPool *pool;
    Actor *n = node;

    if (n->child != NULL) {
        return;
    }

    UnlinkPoolNode(n);
    if (n->type != 0) {
        pool = n->poolBackLink;

        if (g_poolNodeReleaseHook != NULL) {
            g_poolNodeReleaseHook(n);
        }
        if (n->extraData != NULL) {
            if ((n->flags & 0x80000000) == 0) {
                Z_Free(n->extraData);
                n->extraData = NULL;
            }
        }
        n->type = 0;
        n->freeListNext = pool->freeList;
        pool->freeList = n;
    }
}
