#include <dolphin/types.h>

#include "game/Scene.h"
#include "game/MeshBurstGroupsSize.h"
#include "game/MeshBurstExtraData.h"
#include "game/Actor.h"
#include "game/ShapeRecord.h"


/**
 * @note Address: 0x8003B5FC
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Returns the bytes of MeshBurstGroups a mesh burst of `source`'s shape
 * needs: one per primitive. InitCtxSubtypeAndAllocExtraData adds the
 * MeshBurstExtraData header.
 */
s32 MeshBurstGroupsSize(Actor *source) {
    ShapeTable *table = g_scene->shapeTable;
    u16 idx = source->shapeIndex;
    ShapeRecord *shape = table->entries[idx].shape;

    return shape->primitiveCount * sizeof(MeshBurstGroup);
}
