#include <dolphin/types.h>
#include "game/LinkPoolNodeToChain.h"
#include "game/Scene.h"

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
 * `base` is a ShapeTable: appends shape `idx2` (entries[idx2].shape) to
 * the end of shape `idx1`'s face mesh chain (entries[idx1].faceMeshes,
 * linked through faceMesh.next), or makes it the chain if that is empty.
 * Returns the appended shape either way.
 *
 * The table is indexed from a base with its offset added,
 * `((u8 **) (base + 8))[idx2 * 2]` and `base + idx1 * 8` (+0xC), which gives
 * retail's add then displacement loads (typed ShapeTable indexing does not);
 * the shape is read before `dest` is formed.
 */
void *LinkPoolNodeToChain(void *base, s32 idx1, s32 idx2) {
    u8 *node = ((u8 **) ((u8 *) base + 8))[idx2 * 2];
    u8 *dest = (u8 *) base + idx1 * 8;
    ShapeRecord *cur = *(ShapeRecord **) (dest + 0xC); /* entries[idx1].faceMeshes */

    if (cur == NULL) {
        *(u8 **) (dest + 0xC) = node;
        return node;
    }

    while (cur->faceMesh.next != NULL) {
        cur = cur->faceMesh.next;
    }
    cur->faceMesh.next = (ShapeRecord *) node;
    return node;
}
