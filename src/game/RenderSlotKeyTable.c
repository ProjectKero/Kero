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

static inline s32 *AllocFromGameHeap(s32 size) {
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
s32 *AllocRenderSlotKeyTable(s32 count) {
    s32 size = count * 0x30 + 0x88;
    s32 *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *buf = count;
    }
    return buf;
}

/**
 * @note Address: 0x8013BA7C
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * Teardown/reset counterpart of game/AllocRenderSlotKeyTable.c's own
 * `AllocRenderSlotKeyTable(count)` - that allocator builds a single
 * `count*0x30+0x88`-byte buffer: an 0x88-byte header (`count` at +0,
 * one other field at +4, two 16-entry bucket-head arrays at +8..+0x47
 * and +0x48..+0x87) followed by `count` 0x30-byte records at +0x88.
 * Sole confirmed caller: ResetScene, on
 * `g_scene->renderSlotLookupTable` (allocated via
 * `AllocRenderSlotKeyTable(0x80)` in InitScene) -
 * the same 16-bucket hash tables game/LookupRenderSlotKeyRecordFast.c/
 * game/LookupRenderSlotKeyRecordSlow.c/game/InsertRenderSlotKeyRecordFast.c/
 * game/InsertRenderSlotKeyRecordSlow.c walk (+8 array = the "fast" table,
 * +0x48 array = the "slow" table, matching those files' own documented
 * offsets).
 *
 * Clears `table`'s own +4 field, then for each of the 16 bucket indices:
 * walks the +8 (fast) bucket's singly-linked node chain (next pointer at
 * node+0), freeing each node's own +8 sub-object via Z_Free if
 * non-NULL, then nulls that bucket head; then walks the +0x48 (slow)
 * bucket's chain the same way, but ALSO calls
 * `FreeAnimSkeleton(&node->body.skeleton)` on every node
 * before freeing its own +8 sub-object, then nulls that bucket head too.
 * Note neither loop unlinks/frees the node structs themselves - only
 * their owned +8 sub-object and (slow-list only) the node's skeleton;
 * the nodes are presumably part
 * of the fixed `records[count]` array reclaimed below, not individually
 * heap-allocated.
 *
 * After all 16 buckets are processed, memsets the whole `records[count]`
 * area (`table+0x88`, `count*0x30` bytes, `count` read fresh from
 * `table+0`) back to 0, then redundantly clears `table`'s own +4 field a
 * second time (same address as the very first store - literal retail
 * shape, not a copy/paste mistake on this side).
 *
 * Raw offset casts throughout.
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
 * @note Match: 99.86% (fuzzy) 2 (objcmp) 2 (rawdiff) equivalent
 *
 * Takes the table's next node, parses `data` into its bounds with
 * ParseResourceBlobAndComputeBounds and, if that succeeds, links it into
 * its bounds bucket under `key` (the string must outlive the table) and
 * copies the two bounds vectors out. Returns the parsed data, or NULL (the
 * node is then left allocated but unlinked).
 *
 * NonMatching: register numbering only (r0/r3 in the key hash sum).
 */
ParsedBlobHeader *InsertRenderSlotKeyRecordFast(RenderSlotKeyTable *table, const char *key, void *data, s32 dataSize, void *outVecA, void *outVecB) {
    RenderSlotKeyNode *node;
    void *result;
    u8 bucket;
    u32 count;

    count = table->count;
    node = &table->nodes[count];
    table->count = count + 1;

    result = ParseResourceBlobAndComputeBounds(data, dataSize, &node->body.bounds.vecA, &node->body.bounds.vecB);
    node->data = result;
    if (node->data != NULL) {
        // The bucket is computed before the type store; the later lookups
        // re-read node->bucketIndex, as retail does.
        bucket = (RENDER_SLOT_KEY_HASH(key) >> 3) & 0xF;
        node->type = 1;
        node->bucketIndex = bucket;
        node->key = key;

        node->next = table->linkBuckets[node->bucketIndex];
        table->linkBuckets[node->bucketIndex] = node;

        *(RawWords3 *) outVecA = node->body.bounds.vecA;
        *(RawWords3 *) outVecB = node->body.bounds.vecB;
    }

    return node->data;
}

// Artificial register-allocator perturbation: a wrapper around Z_Malloc with
// no confirmed basis in retail source. It only moves the copy's allocation
// into its own call boundary, which changes the register assignment.
static inline void *AllocRenderSlotCopy(s32 size) {
    return Z_Malloc(size);
}

/**
 * @note Address: 0x8013B860
 * @note Size: 0x108
 * @note Match: 99.85% (fuzzy) 2 (objcmp) 2 (rawdiff) equivalent
 *
 * Heap-copies `data`, takes the table's next node and builds its skeleton
 * from the copy with BuildAnimSkeleton; if that succeeds, links the node
 * into its record bucket under `key` (the string must outlive the table),
 * writes the skeleton data to `outData` and returns the node's skeleton,
 * like LookupRenderSlotKeyRecordSlow. Returns NULL if either step fails.
 *
 * NonMatching: register numbering only (`copy` and `dataSize` swap
 * r27/r31; r0/r4 in the key hash sum).
 */
AnimSkeleton *InsertRenderSlotKeyRecordSlow(RenderSlotKeyTable *table, const char *key, void *data, s32 dataSize, void **outData) {
    void *copy = AllocRenderSlotCopy(dataSize);
    RenderSlotKeyNode *node;
    s32 hash;
    s32 bucket;
    void *result;
    u32 count;

    if (copy != NULL) {
        memcpy(copy, data, dataSize);

        count = table->count;
        node = &table->nodes[count];
        table->count = count + 1;

        result = BuildAnimSkeleton(&node->body.skeleton, copy);
        node->data = result;
        if (result != NULL) {
            hash = RENDER_SLOT_KEY_HASH(key);
            // As in InsertRenderSlotKeyRecordFast: the bucket is computed
            // before the type store.
            bucket = (hash >> 3) & 0xF;
            node->type = 2;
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
