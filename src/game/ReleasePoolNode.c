#include <dolphin/types.h>
#include "game/PoolNodeList.h"
#include "game/GameHeap.h"

/* Real size 0x8 (symbols.txt) despite holding a single function pointer -
 * same double-indirection-looking layout as g_poolNodeListHead, but here
 * only the pointer itself (not a second level of indirection) is read. */
extern void (*g_poolNodeReleaseHook)(void *node);

/**
 * @note Address: 0x8012CAB0
 * @note Size: 0xA4
 * @note Match: 100%
 *
 * True 100%. Real signature has 2 params - the
 * first is never read (matches the already-verified-Matching
 * game/sweep/sweep_8002F4A4.c and game/ReleaseActorPoolNode.c call
 * sites, both of which also pass extra dead arguments this function
 * ignores). Unlinks `node` via UnlinkPoolNode, and if its "in use"
 * flag (+0x16) was set: calls the optional g_poolNodeReleaseHook,
 * frees `node`'s own +0x74 sub-object via GameHeapFree unless `node`'s
 * +0x10 flags word has its top bit set, clears the +0x16 flag, then
 * pushes `node` onto `node`'s own +0xC pool's freelist (head at the
 * pool's own +0xC, next-link at the freed node's own +0x1C) - a
 * DIFFERENT, simpler singly-linked-list mechanism than
 * UnlinkPoolNode/LinkPoolNode's owner/sibling/child-list one.
 * The entire body is skipped if `node`'s own +8 field (its child-list
 * head, per UnlinkPoolNode/LinkPoolNode) is non-NULL - a node
 * with children isn't released. `pool` must be declared at function
 * scope (before `n`, uninitialized, assigned later) to get retail's
 * r30/r31 register assignment - a locally-scoped declaration at its
 * first use compiles with the two swapped.
 * Real struct/field names unconfirmed.
 */
void MaybeReleasePoolNode(s32 unused, void *node) {
    u8 *pool;
    u8 *n = (u8 *) node;

    if (*(void **) (n + 8) != NULL) {
        return;
    }

    UnlinkPoolNode(n);
    if (*(u8 *) (n + 0x16) != 0) {
        pool = *(u8 **) (n + 0xC);

        if (g_poolNodeReleaseHook != NULL) {
            g_poolNodeReleaseHook(n);
        }
        if (*(void **) (n + 0x74) != NULL) {
            if ((*(u32 *) (n + 0x10) & 0x80000000) == 0) {
                GameHeapFree(*(void **) (n + 0x74));
                *(void **) (n + 0x74) = NULL;
            }
        }
        *(u8 *) (n + 0x16) = 0;
        *(s32 *) (n + 0x1C) = *(s32 *) (pool + 0xC);
        *(s32 *) (pool + 0xC) = (s32) n;
    }
}
