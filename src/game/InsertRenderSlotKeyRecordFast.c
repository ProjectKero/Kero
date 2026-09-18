#include <dolphin/types.h>
#include "game/ParseResourceBlobAndComputeBounds.h"

/* raw bulk-copy chunk - see game/AllocRenderSlotFromKey.c's own comment
 * for why a whole-struct assignment (not per-field stores) is needed to
 * get retail's real 2-register load/store pairing here. */
typedef struct {
    u32 w[3];
} RawWords3;

/* Same node layout/hash table as game/LookupRenderSlotKeyRecordFast.c's own KeyLinkNode
 * (mgrSub+8 bucket array), with the same extra `type`/`bucketIndex`
 * header fields game/InsertRenderSlotKeyRecordSlow.c's own KeyRecordNode has (confirmed
 * shared bump-allocated pool: both node kinds live in the very same
 * fixed-size 0x30-byte slot array at mgrSub+0x88/mgrSub+4, distinguished
 * only by this `type` tag - 1 here vs 2 for InsertRenderSlotKeyRecordSlow.c's kind). */
typedef struct KeyLinkNode {
    struct KeyLinkNode *next; /* 0x00 */
    u8 type;                   /* 0x04 */
    u8 bucketIndex;             /* 0x05 */
    u16 pad06;                   /* 0x06 */
    void *link;                   /* 0x08 */
    const char *key;               /* 0x0c */
    RawWords3 vecA;                 /* 0x10 */
    RawWords3 vecB;                  /* 0x1c */
} KeyLinkNode; /* size 0x30 */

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
 * bypassed retail's actual shape: retail stores `node->link = result`
 * unconditionally, RELOADS it from memory for the NULL test, and wraps
 * the entire hash/link/copy section in `if (node->link != NULL) { ... }`
 * with ONE unconditional `return node->link;` at the very end (the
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
void *InsertRenderSlotKeyRecordFast(void *mgrSub, const char *key, void *data, s32 dataSize, void *outVecA, void *outVecB) {
 /* still undecompiled */

    u8 *mgr = (u8 *) mgrSub;
    KeyLinkNode *node;
    void *result;
    s32 hash;
    KeyLinkNode **bucket;
    u32 count;

    count = *(u32 *) (mgr + 4);
    node = (KeyLinkNode *) (mgr + count * 0x30 + 0x88);
    *(u32 *) (mgr + 4) = count + 1;

    result = ParseResourceBlobAndComputeBounds(data, dataSize, &node->vecA, &node->vecB);
    node->link = result;
    if (node->link != NULL) {
        node->type = 1;
        hash = key[0] * 2 + (key[1] >> 1) + key[2] + key[3] + 0xD;
        node->bucketIndex = (u8) (((u32) hash >> 3) & 0xF);
        node->key = key;

        bucket = (KeyLinkNode **) (mgr + node->bucketIndex * 4 + 8);
        node->next = *bucket;
        *bucket = node;

        *(RawWords3 *) outVecA = node->vecA;
        *(RawWords3 *) outVecB = node->vecB;
    }

    return node->link;
}
