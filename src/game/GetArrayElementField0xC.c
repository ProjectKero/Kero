#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/GetArrayElementField0xC.h"

/**
 * @note Address: 0x8012A4F8
 * @note Size: 0x10
 * @note Match: 100.00% (fuzzy)
 *
 * Returns shape table entry `index`'s second word.
 */
s32 GetArrayElementField0xC(ShapeTable *table, s32 index) {
    return table->entries[index].unk4;
}
