#include <dolphin/types.h>
#include "game/fn_800851B8.h"
#include "game/Scene.h"

/**
 * @note Address: 0x800851B8
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Returns the first float of element `index` of `actor`'s shape record.
 */
f32 fn_800851B8(Actor *actor, s32 index) {
    ShapeRecord *shape = g_scene->shapeTable->entries[actor->param2].shape;

    return shape->elements[index].value;
}
