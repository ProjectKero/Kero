#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/DrawItemListSetup.h"
#include "game/GetTextureCacheSlot.h"
#include "game/MotionNodeState.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/SharedConstants.h"
#include "game/MathConstants.h"

/**
 * @note Address: 0x80030964
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 * NonMatching only in its constants: they share the motion system's .sdata2 pool.
 *
 * Sets up kind 30 of UpdateMotionNode (a texture-matrix rotation) on
 * `state`: the texture is the one `node`'s shape uses, the item is
 * `entry` of it, the matrix to turn is that item's current one, the angle
 * starts at zero and the rate is `degreesPerSecond` in radians.
 */
void InitUvRotateMotion(MotionNodeState *state, CollisionNode *node, s32 entry, f32 degreesPerSecond) {
    DrawItemList *texture = GetTextureCacheSlot(g_renderState.texBindingCache, g_scene->shapeTable->entries[node->shapeIndex].shape->firstPrimitive.textureId);

    state->u.uv.texture = texture;
    state->u.uv.entry = entry;
    state->u.uv.m[0] = texture->items[entry].unk18;
    state->u.uv.m[1] = texture->items[entry].unk1C;
    state->u.uv.m[2] = texture->items[entry].unk20;
    state->u.uv.m[3] = texture->items[entry].unk24;
    state->u.uv.angle = 0.0f;
    state->u.uv.rate = PI_F * degreesPerSecond / 180.0f;
}
