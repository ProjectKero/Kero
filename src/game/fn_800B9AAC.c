#include <dolphin/types.h>
#include "game/fn_800B9AAC.h"
#include "game/TextureCacheEntry.h"
#include "game/GetIndirectArrayField0x8.h"

/**
 * @note Address: 0x800B9AAC
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Loads and binds resource slot `slot` if it isn't loaded yet.
 */
void fn_800B9AAC(s32 slot) {
    TextureCacheEntry *entry = &g_resourceSlotTable[slot];

    if (entry->handle == -1) {
        LoadTextureCacheEntry(entry, 1, 0x430);
    }
}
