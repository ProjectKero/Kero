#include <dolphin/types.h>
#include "game/GetIndirectArrayField0x8.h"
#include "game/GetStride0xCArrayElementAddress.h"

/**
 * @note Address: 0x800B9B10
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Returns resource slot `index` of g_resourceSlotTable.
 */
TextureCacheEntry *fn_800B9B10(s32 index) {
    return &g_resourceSlotTable[index];
}
