#include <dolphin/types.h>
#include <stddef.h>

#include "game/ResourceSlotTable.h"
#include "game/TextureCatalog.h"
#include "game/AssetTables.h"
#include "doom/z_zone.h"
#include "game/LoadLevelThread.h"
#include "game/TexBindingCache.h"
#include "game/DrawItemList.h"
#include "game/TextureCacheEntry.h"
#include "musyx/musyx.h"
#include "game/TexCacheEntries.h"
#include "game/RenderPipelineState.h"

s32 g_resourceSlotCount;
TextureCacheEntry *g_resourceSlotTable;
void *g_resourceSlotBlob;

/**
 * @note Address: 0x800B9B84
 * @note Size: 0x9C
 * @note Match: 100%
 *
 * Loads the common texture catalogue (g_commTexCatPath) and builds
 * g_resourceSlotTable from it: one entry per image, pointing into the
 * catalogue, unloaded and unbound. Does nothing if the catalogue fails to
 * load; frees it and returns without building the table if the allocation
 * fails.
 */
void InitResourceSlotTable(void) {
    s32 size;
    TextureCatalog *catalog = LoadDvdAssetEntry(&g_commTexCatPath, &size);
    s32 count;
    TextureCacheEntry *slot;
    s32 i;

    if (catalog == NULL) {
        return;
    }

    count = catalog->count;
    g_resourceSlotCount = count;

    slot = Z_Malloc(count * sizeof(TextureCacheEntry));
    if (slot == NULL) {
        Z_Free(catalog);
        return;
    }

    g_resourceSlotBlob = catalog;
    g_resourceSlotTable = slot;

    for (i = 0; i < g_resourceSlotCount; i++) {
        slot->image = (TexImageDesc *) ((u8 *) catalog + catalog->offsets[i]);
        slot->handle = -1;
        slot->boundIndex = -1;
        slot++;
    }
}

/**
 * @note Address: 0x800B9B20
 * @note Size: 0x64
 * @note Match: 100%
 *
 * Unloads every resource slot, if the table has been built.
 */
void ResetResourceSlots(void) {
    s32 i;

    if (g_resourceSlotTable != NULL) {
        for (i = 0; i < g_resourceSlotCount; i++) {
            ResetResourceSlotToUnloaded(&g_resourceSlotTable[i]);
        }
    }
}

/**
 * @note Address: 0x800B9B10
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Returns resource slot `index` of g_resourceSlotTable.
 */
TextureCacheEntry *GetResourceSlot(s32 index) {
    return &g_resourceSlotTable[index];
}

/**
 * @note Address: 0x800B9AEC
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Returns whether resource slot `slot` has been loaded.
 */
BOOL IsResourceSlotLoaded(s32 slot) {
    TextureCacheEntry *entry = &g_resourceSlotTable[slot];

    return entry->handle != -1;
}

/**
 * @note Address: 0x800B9AAC
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Loads and binds resource slot `slot` if it isn't loaded yet.
 */
void LoadResourceSlot(s32 slot) {
    TextureCacheEntry *entry = &g_resourceSlotTable[slot];

    if (entry->handle == -1) {
        LoadTextureCacheEntry(entry, 1, DRAW_ITEM_LIST_FLAG_ALPHA_SOURCE | DRAW_ITEM_LIST_FLAG_ALPHA_TEST | DRAW_ITEM_LIST_FLAG_BLEND);
    }
}

/**
 * @note Address: 0x800B9A98
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Returns resource slot `index`'s text-texture binding.
 */
s32 GetResourceSlotBinding(s32 index) {
    TextureCacheEntry *slot = &g_resourceSlotTable[index];

    return slot->boundIndex;
}

/* Sets the slot's default and colour-0C alpha to `alpha`, invalidated. */
static inline void SetSlotAlpha(DrawItemList *slot, s8 alpha) {
    slot->defaultChanColor.rgba.a = alpha;
    slot->color0C.rgba.a = alpha;
    slot->unused04 = -1;
}

/**
 * @note Address: 0x800B99C4
 * @note Size: 0xD4
 * @note Match: 100%
 *
 * Stores `image` into `entry`'s own +0 field, then calls
 * LoadTextureCacheEntry(entry, bind, bindFlags). Looks up the
 * shared texture-cache slot for `entry->boundIndex` (same
 * g_renderState.texBindingCache as InitWorldHubState) and, if the slot exists
 * and has items, stores `alpha` into its `transparency`, writes `wrapS`/`wrapT` into
 * the first item's wrapS/wrapT bytes, converts `alpha` to a byte via the same
 * `(255.0f*(1.0f-alpha))` shape as LoadTextureCacheImage, and
 * stores that byte as the alpha of defaultChanColor and color0C plus sets
 * unused04 to -1. Always returns 1. `unused` is not read.
 */
s32 LoadTextureCacheEntryWithAlpha(TextureCacheEntry *entry, void *image, s32 unused, s32 bind, s32 bindFlags, s8 wrapS, s8 wrapT, f32 alpha) {
    DrawItemList *slot;

    *(void **) entry = image;
    LoadTextureCacheEntry(entry, bind, bindFlags);
    slot = GetTextureCacheSlot(g_renderState.texBindingCache, entry->boundIndex);
    if (slot != NULL && slot->items != NULL) {
        s8 byteVal;
        f32 delta;

        slot->transparency = alpha;
        slot->items->wrapS = wrapS;
        slot->items->wrapT = wrapT;
        delta = 1.0f - slot->transparency;
        byteVal = (255.0f * delta);
        SetSlotAlpha(slot, byteVal);
    }
    return 1;
}

/**
 * @note Address: 0x800B98D8
 * @note Size: 0xEC
 * @note Match: 100%
 *
 * `entry` is a TextureCacheEntry: `image` gets `srcPtr`, and `boundIndex`
 * is the texture-cache index passed to GetTextureCacheSlot
 * (the same RenderState.texBindingCache, +0x1168 - include/game/
 * RenderPipelineState.h - texture-array lookup used by GetTextureCacheSlot in
 * game/TexCacheEntries.c). Calls LoadTextureCacheEntry(entry, 1, flags|0x100)
 * up front (a mode/state setter of some
 * kind). If the slot (a DrawItemList) exists
 * and has items: resets `transparency` to 0.0f, clears the first item's
 * wrapS/wrapT, computes an alpha byte via
 * `(255.0f * (1.0f - transparency))` and stores it as the alpha of
 * both defaultChanColor and color0C, and sets unused04 = -1. Regardless of the
 * first lookup's outcome, re-looks-up the SAME slot again and (if
 * found) sets the first item's color and alpha presets (type, alphaPreset)
 * and texture remaps (colorRemapTex, alphaRemapTex) to 2.
 *
 * All 11 callers pass `size`, which is not read. LoadLanguageMenuImage and LoadSplashImage
 * forward their own `entry` unmodified (see their comments).
 */
void LoadTextureCacheImage(void *entry, void *srcPtr, s32 size, s32 flags) {
    RenderState *rs;
    DrawItemList *slot;

    ((TextureCacheEntry *) entry)->image = srcPtr;
    LoadTextureCacheEntry(entry, 1, flags | 0x100);

    rs = &g_renderState;
    slot = GetTextureCacheSlot(rs->texBindingCache, ((TextureCacheEntry *) entry)->boundIndex);
    if (slot != NULL && slot->items != NULL) {
        s8 alpha;

        slot->transparency = 0.0f;
        slot->items->wrapS = 0;
        slot->items->wrapT = 0;
        alpha = (255.0f * (1.0f - slot->transparency));
        SetSlotAlpha(slot, alpha);
    }

    slot = GetTextureCacheSlot(rs->texBindingCache, ((TextureCacheEntry *) entry)->boundIndex);
    if (slot != NULL) {
        slot->items->alphaPreset = 2;
        slot->items->type = 2;
        slot->items->alphaRemapTex = 2;
        slot->items->colorRemapTex = 2;
    }
}
