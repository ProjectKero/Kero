#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/fn_8003B5FC.h"


/**
 * @note Address: 0x8003B5FC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Returns the primitive count of `record`'s shape (`record->0x14` indexes
 * g_scene->shapeTable) multiplied by 0x1608. Real struct/field names and
 * the meaning of the 0x1608 scale factor are unconfirmed.
 */
s32 fn_8003B5FC(void *record) {
    ShapeTable *table = g_scene->shapeTable;
    u16 idx = *(u16 *) ((u8 *) record + 0x14);
    ShapeRecord *shape = table->entries[idx].shape;

    return shape->primitiveCount * 0x1608;
}
