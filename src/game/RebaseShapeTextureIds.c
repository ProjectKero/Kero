#include <dolphin/types.h>

#include "game/RebaseShapeTextureIds.h"
#include "game/ShapeRecord.h"

/**
 * @note Address: 0x8012C4F0
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Adds `firstTexBindingIndex` to the texture id of each of `shape`'s
 * primitives, rebasing a loaded model's ids onto the texBindingCache
 * entries it registered.
 */
void RebaseShapeTextureIds(ShapeRecord *shape, u16 firstTexBindingIndex) {
    s32 i = 0;
    ShapePrimitive *prim = &shape->firstPrimitive;

    while (i < shape->primitiveCount) {
        prim->textureId += firstTexBindingIndex;
        i++;
        prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
    }
}
