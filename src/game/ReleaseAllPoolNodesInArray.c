#include <dolphin/types.h>
#include "game/ReleaseAllPoolNodesInArray.h"
#include "game/ActorPool.h"
#include "game/SetActorPoolShapeTable.h"
#include "doom/z_zone.h"

#include "game/SetPoolNodeReleaseHook.h"

/**
 * @note Address: 0x8012CC30
 * @note Size: 0xCC
 * @note Match: 100% (fuzzy)
 *
 * Iterates ctx's own fixed-stride (0x80-byte) node array (base at ctx+0x10,
 * count at ctx+8) and, for each node whose +0x16 "in use" flag is set, runs
 * the same release logic as ReleasePoolNode's inner branch (see
 * game/ReleasePoolNode.c): calls the optional g_poolNodeReleaseHook, frees
 * the node's own +0x74 sub-object via Z_Free unless the node's +0x10
 * flags word has its top bit set, clears +0x16, pushes the node onto its own
 * +0xC pool's freelist - but WITHOUT UnlinkPoolNode's list-removal step and
 * WITHOUT ReleasePoolNode's "node has children" (+8) skip-check, since
 * this bulk-releases every node in the array unconditionally rather than
 * removing one live node from a list. Finishes by zeroing ctx's own +8
 * (count) and +0xC fields. Found via a batch scan of gaps around the
 * AllocCounted*Array cluster. CONFIRMED (via InitScene/
 * ResetScene) this `ctx` IS game/AllocCounted128ByteArray.c's
 * own returned buffer - specifically g_scene+0x48, the real actor pool
 * ActorTree pulls slots from - not a different struct: that
 * allocator's own `count` store at +4 is the array's fixed CAPACITY (0x400
 * here), while this function's own +8 is a separate, independently-tracked
 * live-count that starts at 0 and only grows as actors are allocated - the 2
 * fields don't collide, they're just different fields of the same 0x10-byte
 * header. That header's own +0 field (previously undocumented, zeroed by the
 * allocator's memset) is set by the already-landed
 * SetActorPoolShapeTable (game/SetActorPoolShapeTable.c) right after allocation to point at a companion
 * 0x200-entry word array (game/AllocCountedWordArray.c's own
 * g_scene+0x4C) - real purpose of that companion array still
 * unconfirmed, but it is NOT unrelated padding.
 *
 * Register-allocation gotcha (3-way r29/r30/r31 tie, more involved than the
 * usual 2-way case): MWCC assigns saved registers in descending order (r31,
 * r30, r29...) strictly by each local's first TEXTUAL occurrence in the
 * function, regardless of scope - declaring `node`/`i` in their natural order
 * at the top gave node=r31/i=r30/pool=r29 (retail wants
 * node=r29/i=r30/pool=r31); hoisting `pool` to function scope BEFORE `node`
 * (matching game/ReleasePoolNode.c's single-variable version of this trick)
 * only fixed pool, flipping node/i's assignment instead. Declaring all 3
 * locals at function scope in the order pool, i, node (pool's first real use
 * is textually last, i's is in the loop header, node's is in the initializer)
 * reproduces retail's exact assignment.
 */
void ReleaseAllPoolNodesInArray(void *ctx) {
    ActorPool *pool;
    s32 i;
    Actor *node = ((ActorPool *) ctx)->slots;

    for (i = 0; i < ((ActorPool *) ctx)->highWater; node++, i++) {
        if (node->type != ACTOR_TYPE_NONE) {
            pool = node->poolBackLink;

            if (g_poolNodeReleaseHook != NULL) {
                g_poolNodeReleaseHook(node);
            }
            if (node->extraData != NULL) {
                if ((node->flags & 0x80000000) == 0) {
                    Z_Free(node->extraData);
                    node->extraData = NULL;
                }
            }
            node->type = ACTOR_TYPE_NONE;
            node->freeListNext = pool->freeList;
            pool->freeList = node;
        }
    }
    ((ActorPool *) ctx)->highWater = 0;
    ((ActorPool *) ctx)->freeList = NULL;
}
