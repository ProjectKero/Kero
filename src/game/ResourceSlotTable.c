#include <dolphin/types.h>
#include <stddef.h>

#include "game/ResourceSlotTable.h"
#include "game/TextureCatalog.h"
#include "game/AssetTables.h"
#include "doom/z_zone.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/TexObjCache.h"
#include "game/TextureCacheEntry.h"
#include "musyx/musyx.h"

/* This unit's .sbss, defined last-first: MWCC emits uninitialized small data in reverse order. */ // FIXME: useless comment, remove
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
        LoadTextureCacheEntry(entry, 1, 0x430);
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
