#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>
#include <float.h>

#include "game/RebaseDrawItemTextures.h"
#include "doom/z_zone.h"
#include "game/RenderPipelineState.h"
#include "game/ShapeSkinning.h"
#include "game/DrawItemList.h"
#include "game/TexCacheEntries.h"
#include "game/TexBindingCache.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/AttachPoint.h"
#include "game/ShapeRecord.h"


/* The texObjCache index of the blob's first texture. */
static inline u16 FirstTexIndex(ParsedBlobHeader *node) {
    return node->firstTexIndex;
}

/* Appends the blob's `count` draw-item lists to `cache`, rebasing each
 * list's texture indexes onto `firstTexIndex`. */
static inline void AppendTextureBindings(TexBindingCache *cache, ResourceBlob *blob, s32 count, s32 firstTexIndex) {
    s32 j;
    DrawItemListDesc *desc = (DrawItemListDesc *) ((u8 *) blob + blob->bindingOffset);

    for (j = 0; j < count; j++) {
        DrawItemList *list = AppendTextureCacheEntry(cache, desc);

        RebaseDrawItemTextures(list, firstTexIndex);
        desc = (DrawItemListDesc *) ((u8 *) desc + (list->itemCount * sizeof(DrawItemRecord) + DRAW_ITEM_LIST_HEADER_SIZE));
    }
}

/**
 * @note Address: 0x8013B5C4
 * @note Size: 0x29C
 * @note Match: 100%
 *
 * Loads a model resource: allocates a ParsedBlobHeader with a copy of
 * `data` (a ResourceBlob) right after it, registers the resource's
 * textures in g_renderState's texture cache and its texture bindings
 * (rebasing their texture indices past the ones just added), fixes the
 * shape table's offsets up to pointers in place, and folds every enabled
 * shape's box into `outVecA`/`outVecB` (min/max) after rebasing its
 * primitives' binding ids. A disabled shape gets flags 6 and sets bit 0 of
 * the header's flags instead. Returns the header, or NULL when the
 * allocation fails.
 */
ParsedBlobHeader *ParseResourceBlobAndComputeBounds(void *data, s32 dataSize, Vec *outVecA, Vec *outVecB) {
    ResourceBlob *blob;
    ParsedBlobHeader *node;
    s32 n;
    TexObjCache *texObjCache;
    s32 count;
    ShapeRecord **table;
    s32 i;
    ShapeRecord *record;
    TexBindingCache *texBindingCache;

    node = Z_Malloc((dataSize + 0x6F) & ~0xF);
    if (node != NULL) {
        texObjCache = g_renderState.texObjCache;
        texBindingCache = g_renderState.texBindingCache;

        memset(node, 0, sizeof(ParsedBlobHeader));
        memcpy(node + 1, data, dataSize);
        node->firstTexIndex = texObjCache->count;
        blob = (ResourceBlob *) (node + 1);
        node->firstTexBindingIndex = texBindingCache->count;

        count = ((ResourceBlob *) (node + 1))->texCount;
        if (((ResourceBlob *) (node + 1))->texCount != 0) {
            TexImageDesc *image = (TexImageDesc *) ((u8 *) blob + blob->texOffset);

            for (i = 0; i < count; i++) {
                AddTexObjCacheEntry(texObjCache, image + 1, image);
                image = (TexImageDesc *) ((u8 *) (image + 1) + image->size);
            }
        }

        count = blob->bindingCount;
        if (blob->bindingCount != 0) {
            AppendTextureBindings(texBindingCache, blob, count, FirstTexIndex(node));
        }

        {
            Vec *min = outVecA;
            Vec *max = outVecB;

            min->z = min->y = min->x = FLT_MAX;
            max->z = max->y = max->x = -FLT_MAX;
        }

        table = (ShapeRecord **) ((u8 *) blob + blob->shapeTableOffset);

        for (n = 0; n < blob->shapeCount; n++) {
            u32 *slotAsWord = (u32 *) (table + n);
            u8 recFlags;

            *slotAsWord += (u32) blob;
            record = table[n];
            recFlags = record->flags;

            if (!(recFlags & SHAPE_RECORD_COLLISION_MESH)) {
                Vec *min = outVecA;
                Vec *max = outVecB;
                Vec *recMin = &record->min;
                Vec *recMax = &record->max;

                RebaseShapeTextureIds(record, node->firstTexBindingIndex);

                if (min->x > recMin->x) min->x = recMin->x;
                if (min->y > recMin->y) min->y = recMin->y;
                if (min->z > recMin->z) min->z = recMin->z;
                if (max->x < recMax->x) max->x = recMax->x;
                if (max->y < recMax->y) max->y = recMax->y;
                if (max->z < recMax->z) max->z = recMax->z;
            } else {
                record->flags = recFlags | SHAPE_RECORD_HIDDEN | SHAPE_RECORD_UNUSED_4;
                node->flags |= 1;
            }
        }

        node->type = 3;
        node->recordCount = blob->shapeCount;
        node->recordTable = table;
        node->attachPointCount = blob->attachPointCount;
        if (blob->attachPointCount != 0) {
            node->attachPoints = (AttachPoint *) (node->recordTable + blob->shapeCount);
        }
    }

    return node;
}
