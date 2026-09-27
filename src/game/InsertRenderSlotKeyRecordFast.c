#include <dolphin/types.h>
#include "game/RenderSlotKeyTable.h"
#include "game/ParseResourceBlobAndComputeBounds.h"



/**
 * @note Address: 0x8013B968
 * @note Size: 0x114
 * @note Match: 77.19% (fuzzy)
 *
 * Insert counterpart of game/LookupRenderSlotKeyRecordFast.c's lookup, into the same
 * mgrSub+8 string-keyed hash table game/InsertRenderSlotKeyRecordSlow.c's sibling
 * (LookupRenderSlotKeyRecordSlow.c's table) shares its bump-allocated node pool with.
 * Forwards `data`/`dataSize` straight to the still-undecompiled
 * `ParseResourceBlobAndComputeBounds(data, dataSize, outVecA, outVecB)` (a real 4-arg call -
 * m2c's naive signature guessing would drop the trailing pointers) to
 * parse the 2 vectors directly into the new node's own `vecA`/`vecB`
 * fields, storing its return value as the node's own `link` handle. If
 * that parse fails (NULL), returns 0 without linking the node into the
 * table (the bump-allocated slot itself is never reclaimed either way -
 * same harmless "allocated but abandoned" case as game/InsertRenderSlotKeyRecordSlow.c).
 * On success: tags the node `type=1` (vs. InsertRenderSlotKeyRecordSlow.c's `type=2`),
 * hashes `key` and links it into its bucket exactly like InsertRenderSlotKeyRecordSlow.c,
 * copies `vecA`/`vecB` out to `*outVecA`/`*outVecB` (raw word copies,
 * not float - same reasoning as game/LookupRenderSlotKeyRecordFast.c's own copy), and
 * returns the same `link` handle.
 *
 * Confirmed 6-arg (mgrSub, key, data, dataSize, outVecA, outVecB)
 * signature via disasm - matches the order every existing caller/extern
 * already guesses. Sole confirmed caller: game/AllocRenderSlotFromKey.c
 * (as `InsertRenderSlotKeyRecordFast`, not yet renamed there).
 *
 * RE-VERIFIED 2026-09-03's "38/77 raw diffs" corrected-NonMatching flag:
 * found a real bug. The single `if (result == NULL) return NULL;` early
 * return skipped the whole hash/link/output-copy tail on failure AND
 * bypassed retail's actual shape: retail stores `node->data = result`
 * unconditionally, RELOADS it from memory for the NULL test, and wraps
 * the entire hash/link/copy section in `if (node->data != NULL) { ... }`
 * with ONE unconditional `return node->data;` at the very end (the
 * failure path just branches past the whole guarded block straight to
 * that same final reload) - rewritten to match. Also matched
 * InsertRenderSlotKeyRecordSlow.c's own `node->bucketIndex` double-reload fix. Branch
 * structure and instruction count now match retail exactly (74
 * instructions both sides, single shared beq target). 39/74 raw diffs
 * remain (down from 38/77 - the byte count dropped even though the raw
 * count looks similar because the base instruction count also dropped
 * from 77 to 74), same hash-preamble/bucket-address residual class as
 * game/InsertRenderSlotKeyRecordSlow.c/LookupRenderSlotKeyRecordSlow.c - not chased further.
 */
void *InsertRenderSlotKeyRecordFast(RenderSlotKeyTable *table, const char *key, void *data, s32 dataSize, void *outVecA, void *outVecB) {
    RenderSlotKeyNode *node;
    void *result;
    s32 hash;
    RenderSlotKeyNode **bucket;
    u32 count;

    count = table->count;
    node = &table->nodes[count];
    table->count = count + 1;

    result = ParseResourceBlobAndComputeBounds(data, dataSize, &node->body.bounds.vecA, &node->body.bounds.vecB);
    node->data = result;
    if (node->data != NULL) {
        node->type = 1;
        hash = RENDER_SLOT_KEY_HASH(key);
        node->bucketIndex = (u8) (((u32) hash >> 3) & 0xF);
        node->key = key;

        bucket = &table->linkBuckets[node->bucketIndex];
        node->next = *bucket;
        *bucket = node;

        *(RawWords3 *) outVecA = node->body.bounds.vecA;
        *(RawWords3 *) outVecB = node->body.bounds.vecB;
    }

    return node->data;
}
