#include <dolphin/types.h>
#include "game/RenderSlotKeyTable.h"
#include <string.h>


/**
 * @note Address: 0x8013B410
 * @note Size: 0xC0
 * @note Match: 80.17% (fuzzy)
 *
 * Hash-bucket lookup: hashes `key` (a 4-char string/FourCC-shaped key,
 * confirmed to be dereferenced as `const char *` here and fed straight
 * into `strcmp` - NOT the plain `s32` type every known caller/extern
 * declaration currently guesses, though that mistyping is harmless for
 * codegen since C passes arguments positionally by register) via
 * `key[0]*2 + (key[1]>>1) + key[2] + key[3] + 0xd`, then extracts a
 * 4-bit bucket index at bit position 1 (`(hash >> 1) & 0xF`, confirmed
 * via the `rlwinm r0,r0,31,26,29` idiom - rotate right 1, keep only the
 * 0x3C mask, i.e. the same 4-bit range pre-scaled by 4 for pointer-sized
 * bucket-array indexing) into a 16-entry bucket array at `mgrSub+0x48`.
 * Walks that bucket's singly-linked chain, `strcmp`-ing each node's own
 * `key` field (skipping any node whose `key` is NULL) until a match,
 * writing that node's own `value` field (+8) to `*outValue` and
 * returning a pointer to the node's own trailing record data (+0x10).
 * Returns NULL if the bucket chain is exhausted with no match. Same
 * bucket-array/hash/chain-walk shape as game/LookupRenderSlotKeyRecordFast.c (that one
 * uses a different, bigger table at `mgrSub+8` with a different node
 * layout) - almost certainly siblings of the same small string-keyed
 * hash-table utility. Real struct/field names beyond the confirmed
 * offsets are unconfirmed; sole confirmed caller is game/
 * AllocRenderSlotFromKey.c (as `LookupRenderSlotKeyRecordSlow`, not yet renamed there).
 *
 * RE-VERIFIED 2026-09-03's "31/56 raw diffs" corrected-NonMatching flag
 * via elfutil.py diff --full: the prior struct declared `value` at 0x08
 * (a comment claim only) but had NO filler between `next` (4 bytes) and
 * `value`, so the compiler actually packed `value` at 0x04/`key` at 0x08 -
 * a real struct-layout bug, confirmed by the compiled loop body reading
 * offsets 4/8 while retail's own disasm reads 8/0xc. Added the missing
 * `unk04` filler field, closing the loop body to byte-IDENTICAL (was
 * off-by-4 on every field read past `next`). 29/56 raw diffs remain,
 * entirely confined to the hash/bucket-address preamble (retail reuses
 * `key[1]>>1`'s own term earlier in the add chain and folds the bucket's
 * `+0x48` into a plain `lwz` displacement off a materialized pointer;
 * ours associates the same 5 additive terms in a different order and
 * picks `lwzx` indexed addressing instead) - tried an intermediate
 * `bucket`/`buckets` pointer variable and reassociating the hash sum, no
 * effect either way (MWCC folded back to the same codegen); not chased
 * further, real logic is 100% confirmed correct.
 */
void *LookupRenderSlotKeyRecordSlow(RenderSlotKeyTable *table, const char *key, u32 *outValue) {
    s32 hash = RENDER_SLOT_KEY_HASH(key);
    RenderSlotKeyNode *node = table->recordBuckets[((u32) hash >> 3) & 0xF];

    for (; node != NULL; node = node->next) {
        if (node->key != NULL && strcmp(node->key, key) == 0) {
            *outValue = (u32) node->data;
            return &node->body.skeleton;
        }
    }
    return NULL;
}
