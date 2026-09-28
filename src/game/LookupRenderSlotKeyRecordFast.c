#include <dolphin/types.h>
#include "game/RenderSlotKeyTable.h"
#include <string.h>



/**
 * @note Address: 0x8013B4D0
 * @note Size: 0xF4
 * @note Match: 84.39% (fuzzy)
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
 * same real struct-layout bug as game/LookupRenderSlotKeyRecordSlow.c's -
 * `link` was declared right after `next` with no filler, so it packed at
 * 0x04 instead of the real 0x08 (pushing `key`/`vecA`/`vecB` off by 4
 * too). Added the missing `unk04` filler field; the node-copy body (the
 * `vecA`/`vecB` field copies and `link` return) is now byte-IDENTICAL.
 * 24/71 raw diffs remain, same class as LookupRenderSlotKeyRecordSlow.c's own residual -
 * confined to the hash/bucket-address preamble, not chased further.
 */
void *LookupRenderSlotKeyRecordFast(RenderSlotKeyTable *table, const char *key, void *outVecA, void *outVecB) {
    s32 hash = RENDER_SLOT_KEY_HASH(key);
    RenderSlotKeyNode *node = table->linkBuckets[((u32) hash >> 3) & 0xF];

    for (; node != NULL; node = node->next) {
        if (node->key != NULL && strcmp(node->key, key) == 0) {
            *(RawWords3 *) outVecA = node->body.bounds.vecA;
            *(RawWords3 *) outVecB = node->body.bounds.vecB;
            return node->data;
        }
    }
    return NULL;
}
