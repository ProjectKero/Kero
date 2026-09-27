#include <dolphin/types.h>
#include "game/fn_800B9AEC.h"
#include "game/GetIndirectArrayField0x8.h"

/**
 * @note Address: 0x800B9AEC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Returns whether resource slot `slot` has been loaded.
 */
s32 fn_800B9AEC(s32 slot) {
    TextureCacheEntry *entry = &g_resourceSlotTable[slot];

    return entry->handle != -1;
}
