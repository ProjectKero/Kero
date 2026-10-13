#include <dolphin/types.h>
#include <string.h>
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"

/* Copies `desc` into the next binding in `cache`, giving its items room in
 * the shared record pool, and derives both colors' alpha from its
 * transparency. Returns the new DrawItemList, or NULL if the table is
 * full. */
static inline DrawItemList *AppendBinding(TexBindingCache *cache, DrawItemListDesc *desc) {
    DrawItemList *list = NULL;
    s32 count = cache->count;
    s32 capacity = cache->capacity;

    if (count < capacity) {
        u8 *itemCount;

        list = &cache->entries[count];
        cache->count = count + 1;
        memcpy(list, desc, DRAW_ITEM_LIST_HEADER_SIZE);

        itemCount = &list->itemCount;
        if (*itemCount != 0) {
            DrawItemRecord *records = cache->records;

            list->items = &records[cache->recordCount];
            cache->recordCount += *itemCount;
            memcpy(list->items, &desc->item, *itemCount * sizeof(DrawItemRecord));
        } else {
            list->items = NULL;
        }

        {
            u8 alpha = (u8) (s32) ((1.0f - list->transparency) * 255.0f);

            list->defaultChanColor.rgba.a = alpha;
            list->color0C.rgba.a = alpha;
        }
    }
    return list;
}

/**
 * @note Address: 0x8012D658
 * @note Size: 0xEC
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 *
 * AppendTextureCacheEntryIndex returning the new DrawItemList itself.
 */
DrawItemList *AppendTextureCacheEntry(TexBindingCache *cache, DrawItemListDesc *desc) {
    return AppendBinding(cache, desc);
}

/**
 * @note Address: 0x8012D560
 * @note Size: 0xF8
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 *
 * Adds binding `desc` to `cache`; returns its index, or -1 if the table
 * is full.
 */
s32 AppendTextureCacheEntryIndex(TexBindingCache *cache, DrawItemListDesc *desc) {
    s32 result = -1;
    s32 count = cache->count;
    s32 capacity = cache->capacity;

    if (count < capacity) {
        DrawItemList *list = &cache->entries[count];
        u8 *itemCount;

        cache->count = count + 1;
        result = count;
        memcpy(list, desc, DRAW_ITEM_LIST_HEADER_SIZE);

        itemCount = &list->itemCount;
        if (*itemCount != 0) {
            DrawItemRecord *records = cache->records;

            list->items = &records[cache->recordCount];
            cache->recordCount += *itemCount;
            memcpy(list->items, &desc->item, *itemCount * sizeof(DrawItemRecord));
        } else {
            list->items = NULL;
        }

        {
            u8 alpha = (u8) (s32) ((1.0f - list->transparency) * 255.0f);

            list->defaultChanColor.rgba.a = alpha;
            list->color0C.rgba.a = alpha;
        }
    }

    return result;
}
