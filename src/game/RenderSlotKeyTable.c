#include <dolphin/types.h>
#include <string.h>
#include "doom/z_zone.h"
#include "game/AllocRenderSlotKeyTable.h"
#include "game/RenderSlotKeyTable.h"
#include "game/ResetRenderSlotLookupTable.h"
#include "game/AnimSkeleton.h"
#include <stddef.h>
#include "game/InsertRenderSlotKeyRecordFast.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/InsertRenderSlotKeyRecordSlow.h"

static inline void *AllocFromGameHeap(s32 size) {
    return Z_Malloc(size);
}

/**
 * @note Address: 0x8013BB58
 * @note Size: 0x64
 * @note Match: 100%
 *
 * Allocates a `count*0x30+0x88`-byte buffer via Z_Malloc, zeroes
 * it, and on success stores `count` at offset 0.
 */
RenderSlotKeyTable *AllocRenderSlotKeyTable(s32 count) {
    s32 size = count * 0x30 + 0x88;
    void *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        ((RenderSlotKeyTable *) buf)->capacity = count;
    }
    return buf;
}

/**
 * @note Address: 0x8013BA7C
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * Teardown/reset counterpart of AllocRenderSlotKeyTable. Sole caller:
 * ResetScene, on `g_scene->renderSlotLookupTable` (allocated via
 * `AllocRenderSlotKeyTable(0x80)` in InitScene).
 *
 * Clears `count`, then for each of the 16 buckets: frees the data of every
 * node on the link ("fast") chain and clears the bucket head, then frees
 * the skeleton (FreeAnimSkeleton) and data of every node on the record
 * ("slow") chain and clears that bucket head too. The nodes themselves are
 * not freed: they live in the table's `nodes` array, which is then zeroed
 * (all `capacity` of them). `count` is cleared a second time at the end.
 */
void ResetRenderSlotLookupTable(RenderSlotKeyTable *table) {
    s32 i;
    RenderSlotKeyNode *node;

    table->count = 0;

    for (i = 0; i < 16; i++) {

        for (node = table->linkBuckets[i]; node != NULL; node = node->next) {
            if (node->data != NULL) {
                Z_Free(node->data);
            }
        }
        table->linkBuckets[i] = NULL;

        for (node = table->recordBuckets[i]; node != NULL; node = node->next) {
            FreeAnimSkeleton(&node->body.skeleton);
            if (node->data != NULL) {
                Z_Free(node->data);
            }
        }
        table->recordBuckets[i] = NULL;
    }

    memset(table->nodes, 0, table->capacity * sizeof(RenderSlotKeyNode));
    table->count = 0;
}

/**
 * @note Address: 0x8013B968
 * @note Size: 0x114
 * @note Match: 100%
 *
 * Takes the table's next node, parses `data` into its bounds with
 * ParseResourceBlobAndComputeBounds and, if that succeeds, links it into
 * its bounds bucket under `key` (the string must outlive the table) and
 * copies the two bounds vectors out. Returns the parsed data, or NULL (the
 * node is then left allocated but unlinked).
 */
ParsedBlobHeader *InsertRenderSlotKeyRecordFast(RenderSlotKeyTable *table, const char *key, void *data, s32 dataSize, void *outVecA, void *outVecB) {
    RenderSlotKeyNode *node;
    void *result;
    u8 bucket;
    u32 count;
    s32 hash;
    s32 key2, key3;

    count = table->count;
    node = &table->nodes[count];
    table->count = count + 1;

    result = ParseResourceBlobAndComputeBounds(data, dataSize, &node->body.bounds.vecA, &node->body.bounds.vecB);
    node->data = result;
    if (node->data != NULL) {
        // RENDER_SLOT_KEY_HASH, spelled out.
        hash = (key[0] << 1) + (key[1] >> 1);
        key2 = key[2];
        key3 = key[3];
        node->type = 1;
        hash += key2;
        hash += key3;
        bucket = ((hash + 0xD) >> 3) & 0xF;
        node->bucketIndex = bucket;
        node->key = key;

        node->next = table->linkBuckets[node->bucketIndex];
        table->linkBuckets[node->bucketIndex] = node;

        *(RawWords3 *) outVecA = node->body.bounds.vecA;
        *(RawWords3 *) outVecB = node->body.bounds.vecB;
    }

    return node->data;
}

// Allocates the record copy's buffer.
static inline void *AllocRenderSlotCopy(s32 size) {
    return Z_Malloc(size);
}

/**
 * @note Address: 0x8013B860
 * @note Size: 0x108
 * @note Match: 100%
 *
 * Heap-copies `data`, takes the table's next node and builds its skeleton
 * from the copy with BuildAnimSkeleton; if that succeeds, links the node
 * into its record bucket under `key` (the string must outlive the table),
 * writes the skeleton data to `outData` and returns the node's skeleton,
 * like LookupRenderSlotKeyRecordSlow. Returns NULL if either step fails.
 */
AnimSkeleton *InsertRenderSlotKeyRecordSlow(RenderSlotKeyTable *table, const char *key, void *data, s32 dataSize, void **outData) {
    void *copy = AllocRenderSlotCopy(dataSize);
    RenderSlotKeyNode *node;
    s32 hash;
    s32 bucket;
    void *result;
    u32 count;
    s32 key2, key3;

    if (copy != NULL) {
        memcpy(copy, data, dataSize);

        count = table->count;
        node = &table->nodes[count];
        table->count = count + 1;

        result = BuildAnimSkeleton(&node->body.skeleton, copy);
        node->data = result;
        if (result != NULL) {
            // RENDER_SLOT_KEY_HASH, spelled out.
            hash = (key[0] << 1) + (key[1] >> 1);
            key2 = key[2];
            key3 = key[3];
            node->type = 2;
            hash += key2;
            hash += key3;
            bucket = ((hash + 0xD) >> 3) & 0xF;
            node->bucketIndex = bucket;
            node->key = key;

            node->next = table->recordBuckets[node->bucketIndex];
            table->recordBuckets[node->bucketIndex] = node;

            *outData = node->data;
            return &node->body.skeleton;
        }
    }
    return NULL;
}
