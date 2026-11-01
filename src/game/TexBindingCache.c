#include <dolphin/types.h>
#include <string.h>

#include "doom/z_zone.h"
#include "game/DrawItemList.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipelineState.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGet.h"
#include "dolphin/gx/GXTexture.h"
#include "dolphin/os/OSCache.h"

static inline TexBindingCache *HeapAllocTexBindingCache(s32 size) {
    return Z_Malloc(size);
}

/* The LOD state GXGetTexObjLODAll reports for a texture object. */
typedef struct TexLodParams {
    GXTexFilter minFilt;
    GXTexFilter magFilt;
    f32 minLod;
    f32 maxLod;
    f32 lodBias;
    GXBool biasClamp;
    GXBool doEdgeLod;
    GXAnisotropy maxAniso;
} TexLodParams;

/* Adds an image to the render state's texObjCache. */
static inline s32 AddRenderTexImage(void *data, TexImageDesc *desc) {
    TexObjCache *cache = g_renderState.texObjCache;
    u8 *pixels = data;
    return AddTexObjCacheEntry(cache, pixels, desc);
}

static inline TexObjCache *HeapAllocTexObjCache(s32 size) {
    return Z_Malloc(size);
}

/**
 * @note Address: 0x8012DCA8
 * @note Size: 0x64
 * @note Match: 100%
 *
 * Allocates an empty, zeroed cache with room for `capacity` entries.
 */
TexObjCache *AllocTexObjCache(s32 capacity) {
    s32 size = (capacity << 6) + 8;
    TexObjCache *cache = HeapAllocTexObjCache(size);

    if (cache != NULL) {
        memset(cache, 0, size);
        cache->capacity = capacity;
    }
    return cache;
}

/**
 * @note Address: 0x8012DC34
 * @note Size: 0x74
 * @note Match: 100%
 *
 * Empties `cache`, freeing the image data of every entry that owns it
 * (flags bit 0x80).
 */
void ClearTexObjCache(TexObjCache *cache) {
    s32 i;

    for (i = 0; i < cache->count; i++) {
        if (cache->entries[i].flags & TEX_CACHE_FLAG_OWNS_DATA) {
            Z_Free(cache->entries[i].data);
        }
    }
    cache->count = 0;
}

/**
 * @note Address: 0x8012DA44
 * @note Size: 0x1F0
 * @note Match: 100%
 *
 * Adds the texture image `desc` (pixels at `data`) to `cache`: fills the next
 * entry, flushes the pixels, builds its GXTexObj and records the LOD state GX
 * chose (for a mipmapped image, the whole LOD range). Returns the entry's
 * index, or -1 if the cache is full.
 */
s32 AddTexObjCacheEntry(TexObjCache *cache, void *data, TexImageDesc *desc) {
    if (cache->count < cache->capacity) {
        TexObjCacheEntry *entry = &cache->entries[cache->count];
        TexLodParams lod;

        entry->width = desc->width;
        entry->height = desc->height;
        entry->format = desc->format;
        entry->numLods = desc->numLods;
        entry->size = desc->size;
        entry->flags = desc->flags;
        entry->data = data;
        entry->wrapS = entry->wrapT = GX_CLAMP;
        if (!(desc->flags & TEX_IMAGE_FLAG_MIPMAPS)) {
            entry->numLods = 1;
        }

        DCFlushRange(data, desc->size);
        GXInitTexObj(&entry->texObj, data, desc->width, desc->height, desc->format, GX_CLAMP, GX_CLAMP, entry->numLods > 1);
        GXGetTexObjLODAll(&entry->texObj, &lod.minFilt, &lod.magFilt, &lod.minLod, &lod.maxLod, &lod.lodBias, &lod.biasClamp, &lod.doEdgeLod, &lod.maxAniso);
        entry->minFilt = lod.minFilt;
        entry->magFilt = lod.magFilt;
        entry->minLod = lod.minLod;
        entry->maxLod = lod.maxLod;
        entry->lodBias = lod.lodBias;
        entry->biasClamp = lod.biasClamp;
        entry->doEdgeLod = lod.doEdgeLod;
        entry->maxAniso = lod.maxAniso;

        if (entry->numLods > 1) {
            entry->minLod = 0.0f;
            entry->maxLod = entry->numLods - 1;
            GXInitTexObjLOD(&entry->texObj, entry->minFilt, entry->magFilt, entry->minLod, entry->maxLod, entry->lodBias,
                            entry->biasClamp, entry->doEdgeLod, entry->maxAniso);
        }

        return cache->count++;
    }
    return -1;
}

/**
 * @note Address: 0x8012DA30
 * @note Size: 0x14
 * @note Match: 100%
 */
TexObjCacheEntry *GetTexCacheEntryPtr(TexObjCache *cache, s32 index) {
    return &cache->entries[index];
}

/**
 * @note Address: 0x8012D7E0
 * @note Size: 0x250
 * @note Match: 100%
 *
 * Loads `tex`'s image into the loaded-texture table and, if `bind` is set,
 * also creates a text-texture binding for it with the given flags.
 */
void LoadTextureCacheEntry(TextureCacheEntry *tex, s32 bind, s32 bindFlags) {
    tex->handle = AddRenderTexImage(tex->image + 1, tex->image);

    if (bind != 0) {
        DrawItemListDesc desc;

        memset(&desc, 0, sizeof(DrawItemListDesc));
        InitDrawItemRecord(&desc.item);
        desc.defaultChanColor.packed = 0xFFFFFFFF;
        desc.flags |= bindFlags | DRAW_ITEM_LIST_FLAG_UNUSED_100 | DRAW_ITEM_LIST_FLAG_UNUSED_40 | DRAW_ITEM_LIST_FLAG_UNUSED_02;
        desc.itemCount = 1;
        desc.item.texIndex = tex->handle;

        tex->boundIndex = AppendTextureCacheEntryIndex(g_renderState.texBindingCache, &desc);
    }
}

/**
 * @note Address: 0x8012D7D0
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Marks `slot` as not loaded and not bound, so the next use reloads it.
 */
void ResetResourceSlotToUnloaded(TextureCacheEntry *slot) {
    slot->handle = -1;
    slot->boundIndex = -1;
}

/**
 * @note Address: 0x8012D754
 * @note Size: 0x7C
 * @note Match: 100%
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
 * @note Address: 0x8012D744
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Empties `cache`: no entries and no records handed out.
 */
void ClearTexBindingCache(TexBindingCache *cache) {
    cache->count = 0;
    cache->recordCount = 0;
}
