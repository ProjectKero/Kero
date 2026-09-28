#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/GetShapeTableFaceMeshes.h"

/**
 * @note Address: 0x8012A4F8
 * @note Size: 0x10
 * @note Match: 100.00% (fuzzy)
 *
 * Returns the face mesh chain of shape table entry `index`.
 */
ShapeRecord *GetShapeTableFaceMeshes(ShapeTable *table, s32 index) {
    return table->entries[index].faceMeshes;
}
