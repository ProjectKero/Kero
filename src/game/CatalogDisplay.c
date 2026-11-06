#include <dolphin/types.h>
#include <stddef.h>
#include <string.h>

#include "game/Scene.h"
#include "game/CatalogDisplay.h"
#include "game/LayoutCatalogDisplay.h"
#include "game/ReleasePoolNodeTree.h"
#include "doom/z_zone.h"
#include "game/GameHeap.h"
#include "game/RebaseDrawItemTextures.h"
#include "game/ResolvedCourseHandle.h"
#include "game/LoadLevelThread.h"
#include "game/ShapeTable.h"
#include "game/DrawItemList.h"
#include "game/TexCacheEntries.h"
#include "game/TexBindingCache.h"
#include "game/LoadPoolNodeTree.h"
#include "game/KeroVM.h"
#include "game/SoundPlayback.h"
#include "game/DolphinRuntimeState.h"
#include "game/ShapeRecord.h"

/* `offset` bytes past `base` in a loaded blob. */
static inline void *BlobOffset(void *base, u32 offset) {
    return (u8 *) base + offset;
}

/* Adds the `count` draw item lists from `first` on to `cache`, rebasing their
 * texture indices by `firstTexIndex`. */
static inline void AppendTextureBindings(TexBindingCache *cache, DrawItemListDesc *desc, s32 count, s32 firstTexIndex) {
    s32 i;

    for (i = 0; i < count; i++) {
        DrawItemList *list = AppendTextureCacheEntry(cache, desc);

        RebaseDrawItemTextures(list, firstTexIndex);
        desc = BlobOffset(desc, list->itemCount * sizeof(DrawItemRecord) + DRAW_ITEM_LIST_HEADER_SIZE);
    }
}

/* A copy of the `size` bytes at `src` in a new zone block. */
static inline void *CopyBlob(void *src, u32 size) {
    void *copy = Z_Malloc(size);

    memcpy(copy, src, size);
    return copy;
}

/* Adds `bias` to the texture binding index of each of `shape`'s primitives. */
static inline void RebasePrimitiveTextures(ShapeRecord *shape, u32 bias) {
    ShapePrimitive *prim = &shape->firstPrimitive;
    s32 j;

    for (j = 0; j < shape->primitiveCount; j++) {
        prim->textureId = (prim->textureId + bias);
        prim = BlobOffset(prim, prim->size);
    }
}

/* Adds `shape` to `shapeTable`: a disabled shape loses its face mesh link, and
 * the others' primitives have their texture binding indices rebased by `bias`. */
static inline void AddShapeRecord(ShapeTable *shapeTable, ShapeRecord *shape, s32 bias) {
    AppendShapeTableEntry(shapeTable, shape);

    if (shape->flags & SHAPE_RECORD_COLLISION_MESH) {
        shape->faceMesh.next = NULL;
        shape->faceMesh.unused2A = 0;
    } else if (bias > 0) {
        RebasePrimitiveTextures(shape, bias);
    }
}

/* Copies the `count` texture images (`size` bytes at `src`, each a header
 * followed by its data) and adds them to `cache`; returns the copy. */
static inline TexImageDesc *LoadTexImages(TexObjCache *cache, u8 *src, u32 size, s32 count) {
    s32 i;
    TexImageDesc *images;
    TexImageDesc *image;

    images = Z_Malloc(size);
    memcpy(images, src, size);
    image = images;

    for (i = 0; i < count; i++) {
        AddTexObjCacheEntry(cache, image + 1, image);
        image = BlobOffset(image + 1, image->size);
    }
    return images;
}

/* Parses the sections of the course blob at `raw` (header copied to `ch`)
 * into `scene`. The biases are the counts of textures, shapes and texture
 * bindings the scene already had; the new records' indices are rebased past
 * them; `size` comes in as the shape count (the pool nodes' shape index
 * bias). The pragma lets it inline: it is bigger than the default limit.
 *
 * `size` is then reused for each section's byte size, as retail code often
 * reuses a variable (a local of its own, per-section helpers, or passing the
 * field straight to LoadTexImages all reorder the size/offset loads). */
#pragma inline_max_size(1000)
static inline void LoadCourseSections(Scene *scene, ResolvedCourseHandle *ch, void *raw, u32 indexBias, u32 size, u32 bindingIndexBias) {
    void *table;
    s32 i;

    memcpy(ch, raw, sizeof(ResolvedCourseHandle));

    if (ch->poolNodeInitRecordCount != 0) {
        scene->poolNodeListHead = LoadPoolNodeTree(scene->actorPool, NULL,
            ch->poolNodeInitRecordCount,
            BlobOffset(raw, ch->poolNodeInitRecordOffset),
            ch->poolNodeInitRecordSize, size);
    } else {
        scene->poolNodeListHead = NULL;
    }

    if (ch->indexFixupRecordCount != 0) {
        table = scene->texBindingCache;
        AppendTextureBindings(table, BlobOffset(raw, ch->indexFixupRecordOffset), ch->indexFixupRecordCount, indexBias);
    }

    if (ch->shapeRecordCount != 0) {
        s32 count;
        u8 *shapeBlobRaw;
        u32 *offsetTable;
        ShapeRecord *shape;
        u8 *shapeBlob;

        count = ch->shapeRecordCount;
        size = ch->shapeRecordSize;
        shapeBlobRaw = BlobOffset(raw, ch->shapeRecordOffset);
        table = scene->shapeTable;
        shapeBlob = Z_Malloc(size);
        memcpy(shapeBlob, shapeBlobRaw, size);
        offsetTable = (u32 *) shapeBlob;
        shape = (ShapeRecord *) (((u32) shapeBlob + (count + 1) * 4 + 0xF) & ~0xF);

        for (i = 0; i < count; i++) {
            AddShapeRecord(table, shape, bindingIndexBias);
            shape = BlobOffset(shape, offsetTable[i + 1] - offsetTable[i]);
        }
        scene->shapeBlob = shapeBlob;
    }

    if (ch->texCacheRecordCount != 0) {
        u8 *texCacheBlobRaw;

        size = ch->texCacheRecordSize;
        texCacheBlobRaw = BlobOffset(raw, ch->texCacheRecordOffset);
        scene->texCacheBlob = LoadTexImages(scene->texObjCache, texCacheBlobRaw, size, ch->texCacheRecordCount);
    }

    if (ch->eventScriptBlobSize != 0) {
        u8 *eventBlobRaw;
        u32 *eventBlob;

        size = ch->eventScriptBlobSize;
        eventBlobRaw = BlobOffset(raw, ch->eventScriptBlobOffset);
        eventBlob = CopyBlob(eventBlobRaw, size);
        LoadKeroScripts(scene->vm, eventBlob);
    }
}
#pragma inline_max_size reset

/**
 * @note Address: 0x800A150C
 * @note Size: 0x36C
 * @note Match: 100%
 *
 * Loads the course data at `path` into `scene` (called by LoadStateScene).
 * Frees the tables of a previously loaded course, clears
 * g_actorTable, loads the blob (LoadDvdAssetEntry) and copies
 * its header into g_resolvedCourseHandle. The header describes the blob's
 * sections, parsed in order:
 * - the pool node records, built into scene->poolNodeListHead
 *   (LoadPoolNodeTree);
 * - the texture bindings, appended to the scene's binding cache with their
 *   texture indices rebased past the textures already loaded;
 * - the shape records (with an offset table), appended to the scene's
 *   shape table; disabled shapes lose their face mesh link, and the others'
 *   primitives have their binding ids rebased; kept in scene->shapeBlob;
 * - the textures, registered in the scene's texture cache; kept in
 *   scene->texCacheBlob;
 * - the actor event scripts (LoadKeroScripts).
 * Then frees the blob, rebases the handle's slot ids, stops ambient
 * channels 7 down to 2 and starts the course's ambient tracks on channels
 * 2 and 3 (when set). Always returns 1.
 */
s32 ResolveCourseHandle(Scene *scene, char **path) {
    s32 rawSize;
    s32 i;
    ResolvedCourseHandle *ch = &g_resolvedCourseHandle;
    u32 indexBias;
    void *raw;

    FREE_IF_USED(scene->shapeBlob);
    FREE_IF_USED(scene->texCacheBlob);

    memset(g_actorTable, 0, sizeof(g_actorTable));

    raw = LoadDvdAssetEntry(path, &rawSize);

    indexBias = scene->texObjCache->count;

    LoadCourseSections(scene, ch, raw, indexBias, scene->shapeTable->count, scene->texBindingCache->count);

    Z_Free(raw);

    for (i = 0; i < ch->slotCount; i++) {
        ch->slotIds[i] += indexBias;
    }

    for (i = 7; i >= 2; i--) {
        StopAmbientTrack(i);
    }

    if (ch->ambientTrackSlot2 != 0xFFFF) {
        LoadAndPlayAmbientTrackFromDvd(2, ch->ambientTrackSlot2);
    }
    if (ch->ambientTrackSlot3 != 0xFFFF) {
        LoadAndPlayAmbientTrackFromDvd(3, ch->ambientTrackSlot3);
    }

    return 1;
}

/**
 * @note Address: 0x800A14D4
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Clears the catalog's two buffers and lays it out for `mode`; always
 * returns 1. `scene` is never read.
 */
s32 InitCatalogDisplay(Scene *scene, CatalogDisplay *catalog, s32 mode) {

    catalog->buffer3C4 = NULL;
    catalog->buffer3C8 = NULL;
    LayoutCatalogDisplay(catalog, mode);
    return 1;
}

/**
 * @note Address: 0x800A145C
 * @note Size: 0x78
 * @note Match: 100%
 *
 * Releases the catalog's pool node tree to g_scene's actor pool and frees
 * its two buffers. `scene` is never read; the pool comes from g_scene.
 */
void ReleaseCatalogDisplay(Scene *scene, CatalogDisplay *catalog) {
    if (catalog->poolTree != NULL) {
        ReleasePoolNodeTree(g_scene->actorPool, catalog->poolTree);
        catalog->poolTree = NULL;
    }
    FREE_IF_USED(catalog->buffer3C4);
    FREE_IF_USED(catalog->buffer3C8);
}
