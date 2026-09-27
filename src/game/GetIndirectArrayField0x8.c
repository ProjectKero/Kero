#include <dolphin/types.h>
#include "game/GetIndirectArrayField0x8.h"

/**
 * @note Address: 0x800B9A98
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Returns resource slot `index`'s text-texture binding.
 */
s32 GetIndirectArrayField0x8(s32 index) {
    TextureCacheEntry *slot = &g_resourceSlotTable[index];

    return slot->boundIndex;
}
