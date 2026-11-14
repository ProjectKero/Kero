#ifndef GAME_TEXBINDINGCACHE_H
#define GAME_TEXBINDINGCACHE_H

#include <dolphin/types.h>
#include "game/TextureCacheEntry.h"
#include <dolphin/gx/GXStruct.h>

struct TextureCacheEntry;
struct TexBindingCache;

/* TexImageDesc.flags */
#define TEX_IMAGE_FLAG_MIPMAPS 1 /* the image has mipmaps */
#define TEX_CACHE_FLAG_OWNS_DATA 0x80 /* TexObjCacheEntry.flags: the cache allocated `data` and frees it */

/* The 0x20-byte header in front of a texture image's pixel data. */
typedef struct TexImageDesc {
    u16 width;    /* 0x00 */
    u16 height;   /* 0x02 */
    u8 format;    /* 0x04 - GXTexFmt */
    u8 numLods;   /* 0x05 */
    u16 flags;    /* 0x06 - bit 0: the image has mipmaps */
    u32 size;     /* 0x08 - bytes of pixel data */
    u8 pad0C[0x14];
} TexImageDesc;

/* One loaded texture: its image parameters, the sampling state last applied
 * to it, and the GXTexObj built from them. */
typedef struct TexObjCacheEntry {
    u16 width;        /* 0x00 */
    u16 height;       /* 0x02 */
    u8 format;        /* 0x04 - GXTexFmt */
    u8 numLods;       /* 0x05 */
    u8 wrapS : 4;     /* 0x06 - GXTexWrapMode */
    u8 wrapT : 4;
    u8 doEdgeLod;     /* 0x07 */
    u32 size : 24;    /* 0x08 */
    u32 flags : 8;    /* 0x0B - TexImageDesc.flags */
    void *data;       /* 0x0C */
    u8 minFilt;       /* 0x10 - GXTexFilter */
    u8 magFilt;       /* 0x11 */
    u8 maxAniso;      /* 0x12 - GXAnisotropy */
    u8 biasClamp;     /* 0x13 */
    f32 minLod;       /* 0x14 */
    f32 maxLod;       /* 0x18 */
    f32 lodBias;      /* 0x1C */
    GXTexObj texObj;  /* 0x20 */
} TexObjCacheEntry;

/* The loaded-texture table (g_renderState.texObjCache). */
typedef struct TexObjCache {
    s32 capacity;
    s32 count;
    TexObjCacheEntry entries[1]; /* really `capacity` entries */
} TexObjCache;


TexObjCacheEntry *GetTexCacheEntryPtr(TexObjCache *cache, s32 index);
s32 AddTexObjCacheEntry(TexObjCache *cache, void *data, TexImageDesc *desc);
void ClearTexObjCache(TexObjCache *cache);
TexObjCache *AllocTexObjCache(s32 capacity);

/* Loads `tex` into the texture cache, and binds it with `bindFlags` if
 * `bind` is set. */
void LoadTextureCacheEntry(struct TextureCacheEntry *tex, s32 bind, s32 bindFlags);

void ClearTexBindingCache(struct TexBindingCache *cache);
struct TexBindingCache *AllocTexBindingCache(s32 capacity);
void ResetResourceSlotToUnloaded(struct TextureCacheEntry *slot);

#endif
