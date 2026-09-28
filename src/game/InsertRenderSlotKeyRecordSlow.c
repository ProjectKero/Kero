#include <dolphin/types.h>
#include "game/RenderSlotKeyTable.h"
#include <string.h>
#include <game/GameHeap.h>
#include "game/fn_8012A628.h"


/**
 * @note Address: 0x8013B860
 * @note Size: 0x108
 * @note Match: 71.30% (fuzzy)
 *
 * Inserts a new entry into the same string-keyed hash table game/
 * LookupRenderSlotKeyRecordSlow.c looks up. `mgrSub` embeds a fixed-capacity bump-allocated
 * pool of `RenderSlotKeyNode`s starting at `table->nodes` (indexed by a
 * running count at `mgrSub+4`, never freed/reused) - unlike the classic
 * free-list allocator elsewhere in this project (game/GameHeapAlloc.c),
 * this table only ever grows.
 *
 * Heap-copies `data`/`dataSize` (via GameHeapAlloc+memcpy) and forwards
 * the copy plus the new node's own payload area (+0x10) to the still-
 * undecompiled `fn_8012A628(dest, src)` (m2c/naive signature guessing
 * would have dropped this real 2nd argument - confirmed live via disasm,
 * `r4` is never clobbered between the memcpy and this call), which
 * presumably parses/installs the copied data into the record and returns
 * a handle stored at both the node's own `value` field and `*outValue`.
 * If that parse fails (NULL), returns 0 without linking the node into
 * the table at all (the bump-allocated slot itself is never reclaimed
 * either way - a real, harmless "allocated but abandoned" case, not
 * chased further). On success: tags the node `type=2`, hashes `key`
 * (same formula as game/LookupRenderSlotKeyRecordSlow.c) but keeps the RAW 0-15 bucket
 * index (not pre-scaled by 4) cached in the node itself, stores the
 * `key` pointer directly (not a copy - the caller's string must outlive
 * the table), links the node at the head of its bucket's chain, and
 * returns the same handle written to `*outValue`.
 *
 * Confirmed 5-arg (mgrSub, key, data, dataSize, outValue) signature via
 * disasm - matches the order every existing caller/extern already
 * guesses. Sole confirmed caller: game/AllocRenderSlotFromKey.c (as
 * `InsertRenderSlotKeyRecordSlow`, not yet renamed there).
 *
 * RE-VERIFIED 2026-09-03's "45/76 raw diffs" corrected-NonMatching flag:
 * found 2 real bugs. (1) the 2 separate `return NULL;` statements (the
 * GameHeapAlloc failure and the fn_8012A628 failure) each compiled to
 * their OWN "li r3,0; b <exit>" block instead of retail's single shared
 * tail - rewritten as `goto fail;`/one `fail: return NULL;` block,
 * matching retail's real single-fail-path shape and dropping the
 * function from 76 to 71 real instructions (matching retail's own count
 * exactly). (2) the bucket-link section used a locally-cached
 * `bucketIndex` value instead of rereading `node->bucketIndex` from
 * memory for both the `*bucket`/`node->next` address computations, unlike
 * retail's own confirmed double-reload. 42/71 raw diffs remain (down from
 * 45/76): the hash-computation reassociation and indexed-vs-displacement
 * bucket-address addressing, same residual class as game/LookupRenderSlotKeyRecordSlow.c's
 * own lookup counterpart - tried computing the shift term as its own
 * statement first (matching retail's apparent add order), regressed
 * (69 instructions, worse); reverted. Not chased further.
 */
void *InsertRenderSlotKeyRecordSlow(RenderSlotKeyTable *table, const char *key, void *data, s32 dataSize, u32 *outValue) {
    void *copy = GameHeapAlloc(dataSize);
    RenderSlotKeyNode *node;
    void *result;
    s32 hash;
    RenderSlotKeyNode **bucket;
    u32 count;

    if (copy == NULL) {
        goto fail;
    }
    memcpy(copy, data, dataSize);

    count = table->count;
    node = &table->nodes[count];
    table->count = count + 1;

    result = fn_8012A628(node->body.record, copy);
    node->data = result;
    if (result == NULL) {
        goto fail;
    }

    node->type = 2;
    hash = RENDER_SLOT_KEY_HASH(key);
    node->bucketIndex = (u8) (((u32) hash >> 3) & 0xF);
    node->key = key;

    bucket = &table->recordBuckets[node->bucketIndex];
    node->next = *bucket;
    *bucket = node;

    *outValue = (u32) node->data;
    return result;

fail:
    return NULL;
}
