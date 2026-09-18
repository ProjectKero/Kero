#include <dolphin/types.h>
#include <string.h>

/* raw bulk-copy chunk - see game/AllocRenderSlotFromKey.c's own comment
 * for why a whole-struct assignment (not per-field stores) is needed to
 * get retail's real 2-register load/store pairing here. */
typedef struct {
    u32 w[3];
} RawWords3;

/* Singly-linked hash-bucket node for the table at `mgrSub+8` (a
 * different, bigger table than game/LookupRenderSlotKeyRecordSlow.c's own `mgrSub+0x48`
 * table, despite sharing the same {next, ???, key} header shape and hash
 * function). `vecA`/`vecB` are almost certainly 3-float vectors (the
 * caller stores them straight into an actor's own position/target Vec3
 * fields), but retail moves them as raw words here (`lwz`/`stw`, never
 * `lfs`/`stfs`) - kept as `RawWords3` to match. */
typedef struct KeyLinkNode {
    struct KeyLinkNode *next; /* 0x00 */
    u32 unk04;                 /* 0x04, unconfirmed - never read by this function */
    void *link;               /* 0x08 */
    const char *key;          /* 0x0c */
    RawWords3 vecA;            /* 0x10 */
    RawWords3 vecB;            /* 0x1c */
} KeyLinkNode;

/**
 * @note Address: 0x8013B4D0
 * @note Size: 0xF4
 * @note Match: 65.31% (fuzzy)
 *
 * Same hash/bucket-array/chain-walk shape as game/LookupRenderSlotKeyRecordSlow.c (see its
 * own comment for the hash formula and bit-extraction idiom), but over a
 * bigger 16-entry bucket array at `mgrSub+8` whose nodes carry 2 extra
 * 3-word vectors instead of a single record pointer. On a match, copies
 * the node's own `vecA`/`vecB` (+0x10/+0x1c) out to `*outVecA`/
 * `*outVecB` and returns the node's own stored `link` pointer (+8, a
 * pointer to some OTHER heap object - not the node itself); returns NULL
 * if the bucket chain is exhausted with no match. Real struct/field
 * names beyond the confirmed offsets are unconfirmed; sole confirmed
 * caller is game/AllocRenderSlotFromKey.c (as `LookupRenderSlotKeyRecordFast`, not yet
 * renamed there), which also mistypes `key` as a plain `s32` - see
 * game/LookupRenderSlotKeyRecordSlow.c's own comment on that harmless-for-codegen mistype.
 *
 * RE-VERIFIED 2026-09-03's "35/71 raw diffs" corrected-NonMatching flag:
 * same real struct-layout bug as game/LookupRenderSlotKeyRecordSlow.c's own KeyRecordNode -
 * `link` was declared right after `next` with no filler, so it packed at
 * 0x04 instead of the real 0x08 (pushing `key`/`vecA`/`vecB` off by 4
 * too). Added the missing `unk04` filler field; the node-copy body (the
 * `vecA`/`vecB` field copies and `link` return) is now byte-IDENTICAL.
 * 24/71 raw diffs remain, same class as LookupRenderSlotKeyRecordSlow.c's own residual -
 * confined to the hash/bucket-address preamble, not chased further.
 */
void *LookupRenderSlotKeyRecordFast(void *mgrSub, const char *key, void *outVecA, void *outVecB) {
    s32 hash = key[0] * 2 + (key[1] >> 1) + key[2] + key[3] + 0xD;
    u32 bucketOffset = ((u32) hash >> 1) & 0x3C;
    KeyLinkNode *node = *(KeyLinkNode **) ((u8 *) mgrSub + bucketOffset + 8);

    for (; node != NULL; node = node->next) {
        if (node->key != NULL && strcmp(node->key, key) == 0) {
            *(RawWords3 *) outVecA = node->vecA;
            *(RawWords3 *) outVecB = node->vecB;
            return node->link;
        }
    }
    return NULL;
}
