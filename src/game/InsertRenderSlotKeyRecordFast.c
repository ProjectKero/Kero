#include <dolphin/types.h>
#include "game/RenderSlotKeyTable.h"
#include "game/InsertRenderSlotKeyRecordFast.h"
#include "game/InsertRenderSlotKeyRecordSlow.h"
#include "game/LookupRenderSlotKeyRecordFast.h"
#include "game/LookupRenderSlotKeyRecordSlow.h"
#include "game/ResetRenderSlotLookupTable.h"
#include "game/ParseResourceBlobAndComputeBounds.h"

/**
 * @note Address: 0x8013B968
 * @note Size: 0x114
 * @note Match: 99.86% (fuzzy) 2 (objcmp) 2 (rawdiff)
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
    s32 hash;
    s32 bucket;
    u32 count;

    count = table->count;
    node = &table->nodes[count];
    table->count = count + 1;

    result = ParseResourceBlobAndComputeBounds(data, dataSize, &node->body.bounds.vecA, &node->body.bounds.vecB);
    node->data = result;
    if (node->data != NULL) {
        hash = RENDER_SLOT_KEY_HASH(key);
        // The bucket is computed before the type store; the later lookups
        // re-read node->bucketIndex, as retail does.
        bucket = ((u32) hash >> 3) & 0xF;
        node->type = 1;
        node->bucketIndex = (u8) bucket;
        node->key = key;

        node->next = table->linkBuckets[node->bucketIndex];
        table->linkBuckets[node->bucketIndex] = node;

        *(RawWords3 *) outVecA = node->body.bounds.vecA;
        *(RawWords3 *) outVecB = node->body.bounds.vecB;
    }

    return node->data;
}
