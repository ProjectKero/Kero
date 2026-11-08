#include <dolphin/types.h>
#include <string.h>

#include "game/GetSceneTextureId.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/AnimationNodeState.h"
#include "game/TexCacheEntries.h"
#include "game/RenderPipelineState.h"

/**
 * @note Address: 0x8005A3B0
 * @note Size: 0x1C
 *
 * Returns the texture id of the first primitive of scene shape `index`.
 */
s32 GetSceneTextureId(s32 index) {
    ShapeRecord *shape = g_scene->shapeTable->entries[index].shape;

    return shape->firstPrimitive.textureId;
}

/**
 * @note Address: 0x8005A364
 * @note Size: 0x4C
 *
 * Copies one 0x24-byte texture-cache slot (via
 * GetTextureCacheSlot) out into caller-provided `dest`.
 */
void CopyTexBindingCacheEntry(DrawItemList *dest, s32 index) {
    void *slot = GetTextureCacheSlot(g_renderState.texBindingCache, index);
    memcpy(dest, slot, sizeof(DrawItemList));
}
