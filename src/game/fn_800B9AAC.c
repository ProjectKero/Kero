#include <dolphin/types.h>
#include "game/fn_800B9AAC.h"
#include "game/TextureCacheEntry.h"
#include "game/GetIndirectArrayField0x8.h"

/**
 * @note Address: 0x800B9AAC
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * The "kick a resource load if not yet loaded" half of the
 * fn_800B9AEC(slot)/fn_800B9AAC(slot) pair already referenced by
 * game/DrawIndexedLevelBox.c's own comment and
 * game/FlushActorMarkerQueue.c/ game/WorldHubStateInit.c's own real
 * callers: if the `slot`'th array element's own +0x4 field is still the -1
 * sentinel (not yet loaded), calls LoadTextureCacheEntry(entry, 1, 0x430) to
 * materialize it - matching the exact `LoadTextureCacheEntry(entry, 1, 0x430)` shape
 * game/DrawIndexedLevelBox.c's own call site already uses.
 */
void fn_800B9AAC(s32 slot) {
    void *entry = g_resourceSlotTable + slot * 0xC;

    if (*(s32 *) ((u8 *) entry + 4) == -1) {
        LoadTextureCacheEntry(entry, 1, 0x430);
    }
}
