#include <dolphin/types.h>
#include "game/GameHeap.h"

extern void (*g_poolNodeReleaseHook)(void *node);

/**
 * @note Address: 0x8012CC30
 * @note Size: 0xCC
 *
 * True 100%. Iterates ctx's own fixed-stride (0x80-byte) node array
 * (base at ctx+0x10, count at ctx+8) and, for each node whose +0x16
 * "in use" flag is set, runs the same release logic as
 * MaybeReleasePoolNode's inner branch (see game/ReleasePoolNode.c):
 * calls the optional g_poolNodeReleaseHook, frees the node's own
 * +0x74 sub-object via GameHeapFree unless the node's +0x10 flags
 * word has its top bit set, clears +0x16, pushes the node onto its
 * own +0xC pool's freelist - but WITHOUT MaybeUnlinkPoolNode's
 * list-removal step and WITHOUT MaybeReleasePoolNode's "node has
 * children" (+8) skip-check, since this bulk-releases every node in
 * the array unconditionally rather than removing one live node from
 * a list. Finishes by zeroing ctx's own +8 (count) and +0xC fields.
 * Found via a batch scan of gaps around the AllocCounted*Array
 * cluster; despite the same 0x80-byte element stride, this array's
 * own count field sits at ctx+8, not +4 like
 * game/AllocCounted128ByteArray.c's own buffer layout - a DIFFERENT
 * (if related-looking) struct, not that allocator's direct
 * counterpart. Real struct/field names and the real relationship (if
 * any) between the two remain unconfirmed.
 *
 * Register-allocation gotcha (3-way r29/r30/r31 tie, more involved
 * than the usual 2-way case): MWCC assigns saved registers in
 * descending order (r31, r30, r29, ...) strictly by each local's
 * first TEXTUAL occurrence in the function, regardless of scope -
 * declaring `node`/`i` in their natural order at the top gave
 * node=r31/i=r30/pool=r29 (retail wants node=r29/i=r30/pool=r31);
 * hoisting `pool` to function scope BEFORE `node` (matching
 * game/ReleasePoolNode.c's single-variable version of this trick)
 * only fixed pool, flipping node/i's assignment instead. Declaring
 * all 3 locals at function scope in the order pool, i, node (pool's
 * first real use is textually last, i's is in the loop header, node's
 * is in the initializer) reproduces retail's exact assignment.
 */
void MaybeReleaseAllPoolNodesInArray(void *ctx) {
    u8 *pool;
    s32 i;
    u8 *node = (u8 *) ctx + 0x10;

    for (i = 0; i < *(s32 *) ((u8 *) ctx + 8); node += 0x80, i++) {
        if (*(u8 *) (node + 0x16) != 0) {
            pool = *(u8 **) (node + 0xC);

            if (g_poolNodeReleaseHook != NULL) {
                g_poolNodeReleaseHook(node);
            }
            if (*(void **) (node + 0x74) != NULL) {
                if ((*(u32 *) (node + 0x10) & 0x80000000) == 0) {
                    GameHeapFree(*(void **) (node + 0x74));
                    *(void **) (node + 0x74) = NULL;
                }
            }
            *(u8 *) (node + 0x16) = 0;
            *(s32 *) (node + 0x1C) = *(s32 *) (pool + 0xC);
            *(s32 *) (pool + 0xC) = (s32) node;
        }
    }
    *(s32 *) ((u8 *) ctx + 8) = 0;
    *(s32 *) ((u8 *) ctx + 0xC) = 0;
}
