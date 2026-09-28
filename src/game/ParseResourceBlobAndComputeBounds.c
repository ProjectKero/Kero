#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>
#include "doom/z_zone.h"
#include <game/RenderPipelineState.h>
#include "game/fn_8012C4F0.h"
#include "game/DrawItemListSetup.h"
#include "game/TexObjCache.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/RenderPipelineState.h"

/* This unit's own FLT_MAX / -FLT_MAX: the empty box the shapes fold into. */
const f32 kBoundsResetPlusFltMax = 3.4028235e+38f;
const f32 kBoundsResetNegFltMax = -3.4028235e+38f;

/**
 * @note Address: 0x8013B5C4
 * @note Size: 0x29C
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
 *
 * NonMatching: register numbering, and retail starts the binding
 * rebase loop's offset from a copy of its counter where this build loads
 * a second zero.
 */
ParsedBlobHeader *ParseResourceBlobAndComputeBounds(void *data, s32 dataSize, void *outVecA, void *outVecB) {
    TexObjCache *texObjCache;
    TexBindingCache *texBindingCache;
    ParsedBlobHeader *node = (ParsedBlobHeader *) Z_Malloc((dataSize + 0x6F) & ~0xF);
    ResourceBlob *blob;
    s32 count;
    ShapeRecord **table;
    s32 i;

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
            image = (TexImageDesc *) ((u8 *) image + (image->size + sizeof(TexImageDesc)));
        }
    }

    count = blob->bindingCount;
    if (blob->bindingCount != 0) {
        DrawItemListDesc *desc = (DrawItemListDesc *) ((u8 *) blob + blob->bindingOffset);
        u16 firstTexIndex = node->firstTexIndex;

        for (i = 0; i < count; i++) {
            DrawItemList *list = AppendTextureCacheEntry(texBindingCache, desc);

            if (list->itemCount != 0) {
                s32 j;

                for (j = 0; j < list->itemCount; j++) {
                    if (list->items[j].unk8 >= 0) {
                        list->items[j].unk8 += firstTexIndex;
                    }
                }
            }
            desc = (DrawItemListDesc *) ((u8 *) desc + (list->itemCount * sizeof(DrawItemRecord) + DRAW_ITEM_LIST_HEADER_SIZE));
        }
    }

    {
        Vec *min = (Vec *) outVecA;
        Vec *max = (Vec *) outVecB;

        min->z = min->y = min->x = kBoundsResetPlusFltMax;
        max->z = max->y = max->x = kBoundsResetNegFltMax;
    }

    table = (ShapeRecord **) ((u8 *) blob + blob->shapeTableOffset);

    for (i = 0; i < blob->shapeCount; i++) {
        u32 *slotAsWord = (u32 *) (table + i);
        ShapeRecord *record;
        u8 recFlags;

        *slotAsWord += (u32) blob;
        record = table[i];
        recFlags = record->flags;

        if (!(recFlags & SHAPE_RECORD_DISABLED)) {
            Vec *min = (Vec *) outVecA;
            Vec *max = (Vec *) outVecB;
            Vec *recMin = &record->min;
            Vec *recMax = &record->max;

            fn_8012C4F0(record, node->firstTexBindingIndex);

            if (min->x > recMin->x) min->x = recMin->x;
            if (min->y > recMin->y) min->y = recMin->y;
            if (min->z > recMin->z) min->z = recMin->z;
            if (max->x < recMax->x) max->x = recMax->x;
            if (max->y < recMax->y) max->y = recMax->y;
            if (max->z < recMax->z) max->z = recMax->z;
        } else {
            record->flags = recFlags | 6;
            node->flags |= 1;
        }
    }

    node->type = 3;
    node->recordCount = blob->shapeCount;
    node->recordTable = table;
    node->extraCount = blob->extraCount;
    if (blob->extraCount != 0) {
        node->extraTable = (void **) node->recordTable + blob->shapeCount;
    }
    }

    return node;
}
