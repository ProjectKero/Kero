#include <dolphin/types.h>
#include "game/GetShapeVertexHeight.h"
#include "game/Scene.h"

/**
 * @note Address: 0x800851B8
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Returns the height of vertex `index` of the first primitive of `actor`'s
 * shape.
 */
f32 GetShapeVertexHeight(Actor *actor, s32 index) {
    ShapeRecord *shape = g_scene->shapeTable->entries[actor->param2].shape;

    return shape->firstPrimitive.vertices[index].pos.y;
}
