#include <dolphin/types.h>

/**
 * @note Address: 0x8012A4B4
 * @note Size: 0x44
 * @note Match: 92.94% (fuzzy)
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
 * NonMatching: real logic 100% confirmed (the sole real caller's own
 * function stays byte-identical after this landing). Remaining 2/17
 * real word diffs are the same confirmed add-then-displacement-load vs
 * offset-then-indexed-load register/instruction-selection tie this
 * project documents elsewhere (e.g. game/MaybeShowSaveScreenMessage.c)
 * for the `node` pointer computation - tried extracting it into its
 * own separately-named local (the technique that closed the identical
 * tie there), no effect here. Not chased further.
 */
void *MaybeLinkPoolNodeToChain(void *base, s32 idx1, s32 idx2) {
    u8 *dest = (u8 *) base + idx1 * 8;
    u8 *node = *(u8 **) ((u8 *) base + idx2 * 8 + 8);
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
