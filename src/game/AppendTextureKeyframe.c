#include <dolphin/types.h>
#include "game/AppendTextureKeyframe.h"
#include "game/GetTextureCacheSlot.h"
#include "game/MotionNodeState.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"

/**
 * @note Address: 0x80032B50
 * @note Size: 0xE4
 *
 * Adds a key to the texture keyframes (kind 17) of the motion node `node`:
 * the texture id of primitive `primitiveIndex` of shape `shapeIndex`, and
 * its first draw item's texture, held for `duration` seconds. If the shape
 * has no such primitive only the duration is added and the returned id is
 * whatever the register held.
 *
 * NonMatching: register numbering only (and the shared .sdata2 pool).
 */
u16 AppendTextureKeyframe(CollisionNode *node, s32 shapeIndex, f32 duration, s32 primitiveIndex) {
    s32 i = 0;
    MotionKeyframes *keys = &((MotionNodeState *) node->extraData)->u.keys;
    ShapeRecord *shape = g_scene->shapeTable->entries[shapeIndex].shape;
    ShapePrimitive *primitive = &shape->firstPrimitive;
    u16 textureId;

    while (i < shape->primitiveCount) {
        DrawItemList *list = GetTextureCacheSlot(g_renderState.texBindingCache, primitive->textureId);

        if (i == primitiveIndex) {
            keys->table0[keys->keyCount] = list->items->unk8;
            keys->table1[keys->keyCount] = primitive->textureId;
            textureId = primitive->textureId;
            break;
        }
        i++;
        primitive = (ShapePrimitive *) ((u8 *) primitive + primitive->size);
    }
    keys->thresholds[keys->keyCount] = duration;
    keys->keyCount++;
    return textureId;
}
