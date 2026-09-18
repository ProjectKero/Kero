#include <dolphin/types.h>
#include <string.h>
#include <game/GameHeap.h>
#include "game/fn_8012A628.h"

/* Same node layout/hash table as game/LookupRenderSlotKeyRecordSlow.c's own KeyRecordNode
 * (mgrSub+0x48 bucket array), but now with its full real size (0x30
 * bytes: a 0x10-byte header + a 0x20-byte payload record) and 2 more
 * confirmed header fields: `type` (a small tag, this function always
 * writes 2) and `bucketIndex` (the raw 0-15 hash bucket index, cached in
 * the node itself - NOT pre-scaled by 4 like game/LookupRenderSlotKeyRecordSlow.c's own
 * local bucket-offset variable). */
typedef struct KeyRecordNode {
    struct KeyRecordNode *next; /* 0x00 */
    u8 type;                    /* 0x04 */
    u8 bucketIndex;              /* 0x05 */
    u16 pad06;                   /* 0x06 */
    u32 value;                   /* 0x08 */
    const char *key;             /* 0x0c */
    u8 record[0x20];             /* 0x10 */
} KeyRecordNode; /* size 0x30 */

/**
 * @note Address: 0x8013B860
 * @note Size: 0x108
 * @note Match: 74.26% (fuzzy)
 *
 * Inserts a new entry into the same string-keyed hash table game/
 * LookupRenderSlotKeyRecordSlow.c looks up. `mgrSub` embeds a fixed-capacity bump-allocated
 * pool of `KeyRecordNode`s starting at `mgrSub+0x88` (indexed by a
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
void *InsertRenderSlotKeyRecordSlow(void *mgrSub, const char *key, void *data, s32 dataSize, u32 *outValue) {
    u8 *mgr = (u8 *) mgrSub;
    void *copy = GameHeapAlloc(dataSize);
    KeyRecordNode *node;
    void *result;
    s32 hash;
    KeyRecordNode **bucket;
    u32 count;

    if (copy == NULL) {
        goto fail;
    }
    memcpy(copy, data, dataSize);

    count = *(u32 *) (mgr + 4);
    node = (KeyRecordNode *) (mgr + count * 0x30 + 0x88);
    *(u32 *) (mgr + 4) = count + 1;

    result = fn_8012A628(node->record, copy);
    node->value = (u32) result;
    if (result == NULL) {
        goto fail;
    }

    node->type = 2;
    hash = key[0] * 2 + (key[1] >> 1) + key[2] + key[3] + 0xD;
    node->bucketIndex = (u8) (((u32) hash >> 3) & 0xF);
    node->key = key;

    bucket = (KeyRecordNode **) (mgr + node->bucketIndex * 4 + 0x48);
    node->next = *bucket;
    *bucket = node;

    *outValue = node->value;
    return result;

fail:
    return NULL;
}
