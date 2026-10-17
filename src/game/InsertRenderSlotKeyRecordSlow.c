#include <dolphin/types.h>
#include "game/RenderSlotKeyTable.h"
#include "game/InsertRenderSlotKeyRecordFast.h"
#include "game/InsertRenderSlotKeyRecordSlow.h"
#include "game/LookupRenderSlotKeyRecordFast.h"
#include "game/LookupRenderSlotKeyRecordSlow.h"
#include "game/ResetRenderSlotLookupTable.h"
#include <string.h>
#include "doom/z_zone.h"
#include "game/AnimSkeleton.h"
#include "game/PersistentGameState.h"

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
