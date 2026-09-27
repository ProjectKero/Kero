#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "game/TexObjCache.h"

/**
 * @note Address: 0x8012DA30
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 */
TexObjCacheEntry *GetTexCacheEntryPtr(TexObjCache *cache, s32 index) {
    return &cache->entries[index];
}

/**
 * @note Address: 0x8012DA44
 * @note Size: 0x1F0
 * @note Match: 96.18% (fuzzy)
 *
 * Adds the texture image `desc` (pixels at `data`) to the cache: fills the
 * next entry, flushes the pixels, builds its GXTexObj and records the LOD
 * state GX chose (for a mipmapped image, the whole LOD range). Returns the
 * entry's index, or -1 if the cache is full.
 */
s32 AddTexObjCacheEntry(TexObjCache *cache, void *data, TexImageDesc *desc) {
    TexObjCacheEntry *entry;
    GXTexFilter minFilt;
    GXTexFilter magFilt;
    f32 minLod;
    f32 maxLod;
    f32 lodBias;
    GXBool biasClamp;
    GXBool doEdgeLod;
    GXAnisotropy maxAniso;

    if (cache->count >= cache->capacity) {
        return -1;
    }

    entry = &cache->entries[cache->count];
    entry->width = desc->width;
    entry->height = desc->height;
    entry->format = desc->format;
    entry->numLods = desc->numLods;
    entry->size = desc->size;
    entry->flags = desc->flags;
    entry->data = data;
    entry->wrapS = entry->wrapT = GX_CLAMP;
    if (!(desc->flags & 1)) {
        entry->numLods = 1;
    }

    DCFlushRange(data, desc->size);
    GXInitTexObj(&entry->texObj, data, desc->width, desc->height, desc->format, GX_CLAMP, GX_CLAMP, entry->numLods > 1);
    GXGetTexObjLODAll(&entry->texObj, &minFilt, &magFilt, &minLod, &maxLod, &lodBias, &biasClamp, &doEdgeLod, &maxAniso);
    entry->minFilt = minFilt;
    entry->magFilt = magFilt;
    entry->minLod = minLod;
    entry->maxLod = maxLod;
    entry->lodBias = lodBias;
    entry->biasClamp = biasClamp;
    entry->doEdgeLod = doEdgeLod;
    entry->maxAniso = maxAniso;

    if (entry->numLods > 1) {
        entry->minLod = 0.0f;
        entry->maxLod = entry->numLods - 1;
        GXInitTexObjLOD(&entry->texObj, entry->minFilt, entry->magFilt, entry->minLod, entry->maxLod, entry->lodBias,
                        entry->biasClamp, entry->doEdgeLod, entry->maxAniso);
    }

    return cache->count++;
}
