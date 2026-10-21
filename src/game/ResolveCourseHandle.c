#include <dolphin/types.h>
#include <string.h>

#include "game/RebaseDrawItemTextures.h"
#include "game/ResolveCourseHandle.h"
#include "game/Scene.h"
#include "game/ResolvedCourseHandle.h"
#include "game/LoadDvdAssetEntry.h"
#include "doom/z_zone.h"
#include "game/AppendShapeTableEntry.h"
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/TexObjCache.h"
#include "game/LoadPoolNodeTree.h"
#include "game/KeroVM.h"
#include "game/StopAmbientTrack.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/DolphinRuntimeState.h"
#include "game/ShapeRecord.h"

/* the shared 640-entry render-slot-handle array, see LevelStateUpdate's own extern comment */ // FIXME: orphaned comment

/* `offset` bytes past `base` in a loaded blob. */
static inline u8 *BlobOffset(u8 *base, u32 offset) {
    return base + offset;
}

/**
 * @note Address: 0x800A150C
 * @note Size: 0x36C
 * @note Match: 98.01% (fuzzy) 72 (objcmp) 72 (rawdiff) equivalent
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
 *   primitives have their binding ids rebased; kept in scene->field0x68;
 * - the textures, registered in the scene's texture cache; kept in
 *   scene->field0x6C;
 * - the actor event scripts (LoadKeroScripts).
 * Then frees the blob, rebases the handle's slot ids, stops ambient
 * channels 7 down to 2 and starts the course's ambient tracks on channels
 * 2 and 3 (when set). Always returns 1.
 *
 * NonMatching: saved-register numbering only (retail keeps `raw`
 * in r21 and the index biases in r22/r25). Tried without gain: declaration
 * orders.
 */
s32 ResolveCourseHandle(Scene *scene, char **path) {
    s32 rawSize;
    void *raw;
    u32 bindingIndexBias;
    u32 indexBias;
    /* Kept live in a register across the whole function (same as retail's
     * own r31) - referencing the global directly at every use site instead
     * would make MWCC recompute the `lis/addi g_resolvedCourseHandle@ha/@l`
     * address pair fresh each time instead of caching it once. */
    ResolvedCourseHandle *ch = &g_resolvedCourseHandle;
    u32 shapeTableGeneration;
    s32 i;

    if (scene->field0x68 != NULL) {
        Z_Free(scene->field0x68);
        scene->field0x68 = NULL;
    }
    if (scene->field0x6C != NULL) {
        Z_Free(scene->field0x6C);
        scene->field0x6C = NULL;
    }

    memset(g_actorTable, 0, sizeof(g_actorTable));

    raw = LoadDvdAssetEntry(path, &rawSize);

    indexBias = scene->texObjCache->count;
    bindingIndexBias = scene->texBindingCache->count;
    shapeTableGeneration = scene->shapeTable->count;

    memcpy(ch, raw, sizeof(ResolvedCourseHandle));

    if (ch->poolNodeInitRecordCount != 0) {
        scene->poolNodeListHead = LoadPoolNodeTree(scene->actorPool, NULL,
            ch->poolNodeInitRecordCount,
            (PoolNodeInitRecord *) BlobOffset((u8 *) raw, ch->poolNodeInitRecordOffset),
            ch->poolNodeInitRecordSize, shapeTableGeneration);
    } else {
        scene->poolNodeListHead = NULL;
    }

    if (ch->indexFixupRecordCount != 0) {
        s32 count = ch->indexFixupRecordCount;
        DrawItemListDesc *desc = (DrawItemListDesc *) BlobOffset((u8 *) raw, ch->indexFixupRecordOffset);
        TexBindingCache *texBindingCache = scene->texBindingCache;

        for (i = 0; i < count; i++) {
            DrawItemList *list = AppendTextureCacheEntry(texBindingCache, desc);

            RebaseDrawItemTextures(list, indexBias);
            desc = (DrawItemListDesc *) BlobOffset((u8 *) desc, list->itemCount * sizeof(DrawItemRecord) + DRAW_ITEM_LIST_HEADER_SIZE);
        }
    }

    if (ch->shapeRecordCount != 0) {
        s32 count = ch->shapeRecordCount;
        u32 size = ch->shapeRecordSize;
        u8 *shapeBlobRaw = BlobOffset((u8 *) raw, ch->shapeRecordOffset);
        ShapeTable *shapeTable = scene->shapeTable;
        u8 *shapeBlob = (u8 *) Z_Malloc(size);
        u32 *offsetTable = (u32 *) shapeBlob;
        ShapeRecord *shape;

        memcpy(shapeBlob, shapeBlobRaw, size);

        shape = (ShapeRecord *) (((u32) shapeBlob + (count + 1) * 4 + 0xF) & ~0xF);
        for (i = 0; i < count; i++) {
            AppendShapeTableEntry(shapeTable, shape);

            if (shape->flags & SHAPE_RECORD_DISABLED) {
                shape->faceMesh.next = NULL;
                shape->faceMesh.unk2A = 0;
            } else if ((s32) bindingIndexBias > 0) {
                ShapePrimitive *prim = &shape->firstPrimitive;
                s32 j;

                for (j = 0; j < shape->primitiveCount; j++) {
                    prim->textureId = (prim->textureId + bindingIndexBias);
                    prim = (ShapePrimitive *) BlobOffset((u8 *) prim, prim->size);
                }
            }
            shape = (ShapeRecord *) BlobOffset((u8 *) shape, offsetTable[i + 1] - offsetTable[i]);
        }
        scene->field0x68 = shapeBlob;
    }

    if (ch->texCacheRecordCount != 0) {
        s32 count = ch->texCacheRecordCount;
        u32 size = ch->texCacheRecordSize;
        TexObjCache *texObjCache = scene->texObjCache;
        u8 *texCacheBlobRaw = BlobOffset((u8 *) raw, ch->texCacheRecordOffset);
        u8 *texCacheBlob = (u8 *) Z_Malloc(size);
        TexImageDesc *image;

        memcpy(texCacheBlob, texCacheBlobRaw, size);
        image = (TexImageDesc *) texCacheBlob;

        for (i = 0; i < count; i++) {
            AddTexObjCacheEntry(texObjCache, image + 1, image);
            image = (TexImageDesc *) BlobOffset((u8 *) (image + 1), image->size);
        }
        scene->field0x6C = texCacheBlob;
    }

    if (ch->eventScriptBlobSize != 0) {
        u32 size = ch->eventScriptBlobSize;
        u8 *eventBlobRaw = BlobOffset((u8 *) raw, ch->eventScriptBlobOffset);
        u32 *eventBlob = Z_Malloc(size);

        memcpy(eventBlob, eventBlobRaw, size);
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
