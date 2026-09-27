#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/DrawItemListSetup.h"
#include "game/ResetResourceSlotToUnloaded.h"

static inline TexBindingCache *HeapAllocTexBindingCache(s32 size) {
    return GameHeapAlloc(size);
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
 * Resets a g_resourceSlotTable-style resource slot's own +4/+8 fields back to
 * the -1 "not yet loaded" sentinel. Called from fn_800B9B20 (resets every
 * slot in the g_resourceSlotTable table) and ResetResourceRecordManager (resets
 * a released manager's own cached slot-0 pointer).
 */
void ResetResourceSlotToUnloaded(s32 *arg0) {
    arg0[1] = -1;
    arg0[2] = -1;
}
