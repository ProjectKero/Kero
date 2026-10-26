#include <dolphin/types.h>
#include <string.h>

#include "game/InitDrawItemRecord.h"
#include "game/DrawItemList.h"
#include "dolphin/gx/GXEnum.h"

/**
 * @note Address: 0x8012D54C
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Returns entry `index` of a message texture cache (the array
 * g_renderState.texBindingCache points at). The counterpart of
 * GetTexCacheEntryPtr for this cache; used by BindTexture,
 * BindTextRenderState and FlushTextureCacheEntry.
 */
DrawItemList *GetTextureCacheSlot(TexBindingCache *cache, s32 index) {
    return &cache->entries[index];
}

/**
 * @note Address: 0x8012D4F8
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Sets up a draw item with default sampling: clamped, linear filtering.
 */
void InitDrawItemRecord(DrawItemRecord *record) {
    memset(record, 0, sizeof(DrawItemRecord));
    record->wrapT = GX_CLAMP;
    record->wrapS = GX_CLAMP;
    record->magFilt = GX_LINEAR;
    record->minFilt = GX_LINEAR;
    record->unused11 = 1;
    record->maxAniso = GX_ANISO_2;
}
