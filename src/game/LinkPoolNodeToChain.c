#include <dolphin/types.h>
#include <stddef.h>

#include "game/LinkPoolNodeToChain.h"
#include "game/ShapeRecord.h"
#include "game/Scene.h"

/**
 * @note Address: 0x8012A4B4
 * @note Size: 0x44
 * @note Match: 100%
 *
 * `base` is a ShapeTable: appends shape `idx2` (entries[idx2].shape) to
 * the end of shape `idx1`'s face mesh chain (entries[idx1].faceMeshes,
 * linked through faceMesh.next), or makes it the chain if that is empty.
 * Returns the appended shape either way. The sole caller, OpFlagsToChain,
 * reads the returned shape's +0xC byte.
 */
void *LinkPoolNodeToChain(ShapeTable *base, s32 idx1, s32 idx2) {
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
