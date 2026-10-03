#include <dolphin/types.h>
#include "game/LinkPoolNodeToChain.h"

/**
 * @note Address: 0x8012A4B4
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Real
 * signature `(void *base, s32 idx1, s32 idx2)` returning `void *` -
 * matches the existing include/game/fn_8012A4B4.h guess (m2c's own raw
 * translation showed no explicit `return`, but the sole real caller,
 * game/ActorEventHandlerCluster_80026630.c's OpForwardFlagsToChain,
 * genuinely dereferences the returned pointer's own +0xC byte - the
 * same "leftover live register at return" idiom this project has
 * confirmed multiple times elsewhere for functions m2c mis-typed void).
 *
 * Appends the node at `(base + idx2*8)`'s own +8 field onto the singly-
 * linked list rooted at `(base + idx1*8)`'s own +0xC field (each node's
 * own +0x2C is its "next" pointer) - if that list is empty, sets the
 * root directly instead of walking. Returns the appended node pointer
 * either way. Real struct/field names and array-entry stride beyond
 * this confirmed shape are unconfirmed.
 *
 * The node table is indexed from a base with its offset added,
 * `((u8 **) (base + 8))[idx2 * 2]`, which gives retail's add then
 * displacement load; the node is read before `dest` is formed.
 */
void *LinkPoolNodeToChain(void *base, s32 idx1, s32 idx2) {
    u8 *node = ((u8 **) ((u8 *) base + 8))[idx2 * 2];
    u8 *dest = (u8 *) base + idx1 * 8;
    u8 *cur = *(u8 **) (dest + 0xC);

    if (cur == NULL) {
        *(u8 **) (dest + 0xC) = node;
        return node;
    }

    while (*(u8 **) (cur + 0x2C) != NULL) {
        cur = *(u8 **) (cur + 0x2C);
    }
    *(u8 **) (cur + 0x2C) = node;
    return node;
}
