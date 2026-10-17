#include <dolphin/types.h>

#include "game/GetSceneTextureId.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"


/**
 * @note Address: 0x8005A3B0
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Returns the texture id of the first primitive of scene shape `index`.
 */
s32 GetSceneTextureId(s32 index) {
    ShapeRecord *shape = g_scene->shapeTable->entries[index].shape;

    return shape->firstPrimitive.textureId;
}
