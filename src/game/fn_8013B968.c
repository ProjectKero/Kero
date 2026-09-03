#include <dolphin/types.h>

/* raw bulk-copy chunk - see game/AllocRenderSlotFromKey.c's own comment
 * for why a whole-struct assignment (not per-field stores) is needed to
 * get retail's real 2-register load/store pairing here. */
typedef struct {
    u32 w[3];
} RawWords3;

/* Same node layout/hash table as game/fn_8013B4D0.c's own KeyLinkNode
 * (mgrSub+8 bucket array), with the same extra `type`/`bucketIndex`
 * header fields game/fn_8013B860.c's own KeyRecordNode has (confirmed
 * shared bump-allocated pool: both node kinds live in the very same
 * fixed-size 0x30-byte slot array at mgrSub+0x88/mgrSub+4, distinguished
 * only by this `type` tag - 1 here vs 2 for fn_8013B860.c's kind). */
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
 *
 * Insert counterpart of game/fn_8013B4D0.c's lookup, into the same
 * mgrSub+8 string-keyed hash table game/fn_8013B860.c's sibling
 * (fn_8013B410.c's table) shares its bump-allocated node pool with.
 * Forwards `data`/`dataSize` straight to the still-undecompiled
 * `fn_8013B5C4(data, dataSize, outVecA, outVecB)` (a real 4-arg call -
 * m2c's naive signature guessing would drop the trailing pointers) to
 * parse the 2 vectors directly into the new node's own `vecA`/`vecB`
 * fields, storing its return value as the node's own `link` handle. If
 * that parse fails (NULL), returns 0 without linking the node into the
 * table (the bump-allocated slot itself is never reclaimed either way -
 * same harmless "allocated but abandoned" case as game/fn_8013B860.c).
 * On success: tags the node `type=1` (vs. fn_8013B860.c's `type=2`),
 * hashes `key` and links it into its bucket exactly like fn_8013B860.c,
 * copies `vecA`/`vecB` out to `*outVecA`/`*outVecB` (raw word copies,
 * not float - same reasoning as game/fn_8013B4D0.c's own copy), and
 * returns the same `link` handle.
 *
 * Confirmed 6-arg (mgrSub, key, data, dataSize, outVecA, outVecB)
 * signature via disasm - matches the order every existing caller/extern
 * already guesses. Sole confirmed caller: game/AllocRenderSlotFromKey.c
 * (as `fn_8013B968`, not yet renamed there).
 */
void *fn_8013B968(void *mgrSub, const char *key, void *data, s32 dataSize, void *outVecA, void *outVecB) {
    extern void *fn_8013B5C4(void *data, s32 dataSize, void *outVecA, void *outVecB); /* still undecompiled */

    u8 *mgr = (u8 *) mgrSub;
    KeyLinkNode *node;
    void *result;
    s32 hash;
    u8 bucketIndex;
    KeyLinkNode **bucket;
    u32 count;

    count = *(u32 *) (mgr + 4);
    node = (KeyLinkNode *) (mgr + count * 0x30 + 0x88);
    *(u32 *) (mgr + 4) = count + 1;

    result = fn_8013B5C4(data, dataSize, &node->vecA, &node->vecB);
    node->link = result;
    if (result == NULL) {
        return NULL;
    }

    node->type = 1;
    hash = key[0] * 2 + (key[1] >> 1) + key[2] + key[3] + 0xD;
    bucketIndex = (u8) (((u32) hash >> 3) & 0xF);
    node->bucketIndex = bucketIndex;
    node->key = key;

    bucket = (KeyLinkNode **) (mgr + bucketIndex * 4 + 8);
    node->next = *bucket;
    *bucket = node;

    *(RawWords3 *) outVecA = node->vecA;
    *(RawWords3 *) outVecB = node->vecB;

    return node->link;
}
