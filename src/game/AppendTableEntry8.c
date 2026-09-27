#include <dolphin/types.h>
#include "game/AppendTableEntry8.h"

/**
 * @note Address: 0x8012A508
 * @note Size: 0x34
 *
 * Appends `shape` to `table` and returns its index.
 */
s32 AppendTableEntry8(ShapeTable *table, void *shape) {
    s32 index = table->count;

    table->entries[index].shape = shape;
    table->entries[index].unk4 = 0;
    table->count = index + 1;

    *((u8 *) shape + 0xc) &= 0x7f;

    return index;
}
