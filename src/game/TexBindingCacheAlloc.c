#include <dolphin/types.h>
#include <string.h>
#include "doom/z_zone.h"
#include "game/DrawItemListSetup.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"

static inline TexBindingCache *HeapAllocTexBindingCache(s32 size) {
    return Z_Malloc(size);
}

/**
 * @note Address: 0x8012D744
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Empties `cache`: no entries and no records handed out.
 */
void ClearTexBindingCache(TexBindingCache *cache) {
    cache->count = 0;
    cache->recordCount = 0;
}

/**
 * @note Address: 0x8012D754
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Allocates an empty, zeroed cache with room for `capacity` entries and
 * a pool of four draw-item records per entry, placed after the entries.
 */
TexBindingCache *AllocTexBindingCache(s32 capacity) {
    s32 size = capacity * 0xC4 + 0x14;
    TexBindingCache *cache = HeapAllocTexBindingCache(size);

    if (cache != NULL) {
        memset(cache, 0, size);
        cache->capacity = capacity;
        cache->recordCapacity = capacity * 4;
        cache->records = (DrawItemRecord *) &cache->entries[capacity];
    }
    return cache;
}

/**
 * @note Address: 0x8012D7D0
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Marks `slot` as not loaded and not bound, so the next use reloads it.
 */
void ResetResourceSlotToUnloaded(TextureCacheEntry *slot) {
    slot->handle = -1;
    slot->boundIndex = -1;
}
