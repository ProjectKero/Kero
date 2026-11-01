#include <dolphin/types.h>
#include <string.h>

#include "game/Scene.h"
#include "game/GetShapeTableFaceMeshes.h"
#include "game/AppendShapeTableEntry.h"
#include "game/ResetShapeTable.h"
#include "doom/z_zone.h"
#include "game/AllocShapeTable.h"
#include "game/ShapeRecord.h"

static inline void *AllocFromGameHeap(s32 size) {
    return Z_Malloc(size);
}

/**
 * @note Address: 0x8012A5C4
 * @note Size: 0x64
 * @note Match: 100%
 *
 * Allocates a `count*8+8`-byte buffer via Z_Malloc, zeroes it,
 * and on success stores `count` at offset 0.
 */
ShapeTable *AllocShapeTable(s32 count) {
    s32 size = count * 8 + 8;
    void *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        ((ShapeTable *) buf)->capacity = count;
    }
    return buf;
}

/**
 * @note Address: 0x8012A53C
 * @note Size: 0x88
 * @note Match: 100%
 *
 * Empties the scene's shape table (the sole caller,
 * ResetScene, passes `base->shapeTable`): frees every
 * SHAPE_RECORD_HEAP_OWNED shape, clears every entry, and resets the count.
 */
void ResetShapeTable(ShapeTable *table) {
    s32 i;

    for (i = 0; i < table->count; i++) {
        ShapeRecord *shape = table->entries[i].shape;

        if (shape->flags & SHAPE_RECORD_HEAP_OWNED) {
            Z_Free(shape);
        }

        table->entries[i].shape = NULL;
        table->entries[i].faceMeshes = NULL;
    }

    table->count = 0;
}

/**
 * @note Address: 0x8012A508
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Appends `shape` to `table` and returns its index.
 */
s32 AppendShapeTableEntry(ShapeTable *table, ShapeRecord *shape) {
    s32 index = table->count;

    table->entries[index].shape = shape;
    table->entries[index].faceMeshes = NULL;
    table->count = index + 1;

    shape->flags &= ~SHAPE_RECORD_UNUSED_80;

    return index;
}

/**
 * @note Address: 0x8012A4F8
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Returns the face mesh chain of shape table entry `index`.
 */
ShapeRecord *GetShapeTableFaceMeshes(ShapeTable *table, s32 index) {
    return table->entries[index].faceMeshes;
}
