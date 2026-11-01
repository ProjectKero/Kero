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
ShapeRecord *LinkPoolNodeToChain(ShapeTable *base, s32 idx1, s32 idx2) {
    ShapeRecord *node = base->entries[idx2].shape;
    ShapeRecord *cur = base->entries[idx1].faceMeshes;

    if (cur == NULL) {
        base->entries[idx1].faceMeshes = node;
        return node;
    }

    while (cur->faceMesh.next != NULL) {
        cur = cur->faceMesh.next;
    }
    cur->faceMesh.next = node;
    return node;
}
