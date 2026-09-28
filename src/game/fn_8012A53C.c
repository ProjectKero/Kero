#include <dolphin/types.h>
#include "game/fn_8012A53C.h"
#include "game/GameHeap.h"

/**
 * @note Address: 0x8012A53C
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Empties the scene's shape table (the sole confirmed caller,
 * game/ResetScene.c, passes `base->shapeTable`): frees every
 * SHAPE_RECORD_HEAP_OWNED shape, clears every entry, and resets the count.
 */
void ResetShapeTable(ShapeTable *table) {
    s32 i;

    for (i = 0; i < table->count; i++) {
        ShapeRecord *shape = table->entries[i].shape;

        if (shape->flags & SHAPE_RECORD_HEAP_OWNED) {
            GameHeapFree(shape);
        }

        table->entries[i].shape = NULL;
        table->entries[i].faceMeshes = NULL;
    }

    table->count = 0;
}
