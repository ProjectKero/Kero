#include <dolphin/types.h>
#include <string.h>

#include "game/RebaseDrawItemTextures.h"
#include "game/ResolveCourseHandle.h"
#include "game/Scene.h"
#include "game/ResolvedCourseHandle.h"
#include "game/LoadLevelThread.h"
#include "doom/z_zone.h"
#include "game/GameHeap.h"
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

/* Adds the `count` draw item lists at `desc` to `cache`, rebasing their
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

/**
 * @note Address: 0x800A150C
 * @note Size: 0x36C
 * @note Match: 98.40% (fuzzy) 57 (objcmp) 57 (rawdiff) equivalent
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
    ShapeRecord *shape;
    u32 bindingIndexBias;
    s32 i;
    void *raw;
    ResolvedCourseHandle *ch = &g_resolvedCourseHandle;
    u32 shapeTableGeneration;
    u32 indexBias;

    FREE_IF_USED(scene->shapeBlob);
    FREE_IF_USED(scene->texCacheBlob);

    memset(g_actorTable, 0, sizeof(g_actorTable));

    raw = LoadDvdAssetEntry(path, &rawSize);

    indexBias = scene->texObjCache->count;
    bindingIndexBias = scene->texBindingCache->count;
    shapeTableGeneration = scene->shapeTable->count;

    memcpy(ch, raw, sizeof(ResolvedCourseHandle));

    if (ch->poolNodeInitRecordCount != 0) {
        scene->poolNodeListHead = LoadPoolNodeTree(scene->actorPool, NULL,
            ch->poolNodeInitRecordCount,
            BlobOffset(raw, ch->poolNodeInitRecordOffset),
            ch->poolNodeInitRecordSize, shapeTableGeneration);
    } else {
        scene->poolNodeListHead = NULL;
    }

    if (ch->indexFixupRecordCount != 0) {
        AppendTextureBindings(scene->texBindingCache, BlobOffset(raw, ch->indexFixupRecordOffset), ch->indexFixupRecordCount, indexBias);
    }

    if (ch->shapeRecordCount != 0) {
        s32 count = ch->shapeRecordCount;
        u32 size = ch->shapeRecordSize;
        u8 *shapeBlobRaw = BlobOffset(raw, ch->shapeRecordOffset);
        ShapeTable *shapeTable = scene->shapeTable;
        u8 *shapeBlob = CopyBlob(shapeBlobRaw, size);
        s32 j;
        u32 *offsetTable = (u32 *) shapeBlob;

        shape = (ShapeRecord *) (((u32) shapeBlob + (count + 1) * 4 + 0xF) & ~0xF);
        for (i = 0; i < count; i++) {
            AppendShapeTableEntry(shapeTable, shape);

            if (shape->flags & SHAPE_RECORD_DISABLED) {
                shape->faceMesh.next = NULL;
                shape->faceMesh.unused2A = 0;
            } else if ((s32) bindingIndexBias > 0) {
                ShapePrimitive *prim = &shape->firstPrimitive;

                for (j = 0; j < shape->primitiveCount; j++) {
                    prim->textureId = (prim->textureId + bindingIndexBias);
                    prim = BlobOffset(prim, prim->size);
                }
            }
            shape = BlobOffset(shape, offsetTable[i + 1] - offsetTable[i]);
        }
        scene->shapeBlob = shapeBlob;
    }

    if (ch->texCacheRecordCount != 0) {
        s32 count = ch->texCacheRecordCount;
        u32 size = ch->texCacheRecordSize;
        TexObjCache *texObjCache = scene->texObjCache;
        u8 *texCacheBlobRaw = BlobOffset(raw, ch->texCacheRecordOffset);
        u8 *texCacheBlob = CopyBlob(texCacheBlobRaw, size);
        TexImageDesc *image;

        image = (TexImageDesc *) texCacheBlob;

        for (i = 0; i < count; i++) {
            AddTexObjCacheEntry(texObjCache, image + 1, image);
            image = BlobOffset(image + 1, image->size);
        }
        scene->texCacheBlob = texCacheBlob;
    }

    if (ch->eventScriptBlobSize != 0) {
        u32 size = ch->eventScriptBlobSize;
        u8 *eventBlobRaw = BlobOffset(raw, ch->eventScriptBlobOffset);
        u32 *eventBlob = CopyBlob(eventBlobRaw, size);
        LoadKeroScripts(scene->vm, eventBlob);
    }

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
