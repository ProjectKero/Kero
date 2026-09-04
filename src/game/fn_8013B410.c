#include <dolphin/types.h>
#include <string.h>

/* Singly-linked hash-bucket node for the table at `mgrSub+0x48` (a
 * different, smaller table than game/fn_8013B4D0.c's own `mgrSub+8`
 * table, despite sharing the same {next, ???, key} header shape and hash
 * function). Only offsets 0x0/0x8/0xc are ever read here; the record
 * data returned to the caller starts at +0x10, real total size
 * unconfirmed. */
typedef struct KeyRecordNode {
    struct KeyRecordNode *next; /* 0x00 */
    u32 value;                  /* 0x08 */
    const char *key;            /* 0x0c */
} KeyRecordNode;

/**
 * @note Address: 0x8013B410
 * @note Size: 0xC0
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
 * bucket-array/hash/chain-walk shape as game/fn_8013B4D0.c (that one
 * uses a different, bigger table at `mgrSub+8` with a different node
 * layout) - almost certainly siblings of the same small string-keyed
 * hash-table utility. Real struct/field names beyond the confirmed
 * offsets are unconfirmed; sole confirmed caller is game/
 * AllocRenderSlotFromKey.c (as `fn_8013B410`, not yet renamed there).
 */
void *fn_8013B410(void *mgrSub, const char *key, u32 *outValue) {
    s32 hash = key[0] * 2 + (key[1] >> 1) + key[2] + key[3] + 0xD;
    u32 bucketOffset = ((u32) hash >> 1) & 0x3C;
    KeyRecordNode *node = *(KeyRecordNode **) ((u8 *) mgrSub + bucketOffset + 0x48);

    for (; node != NULL; node = node->next) {
        if (node->key != NULL && strcmp(node->key, key) == 0) {
            *outValue = node->value;
            return (u8 *) node + 0x10;
        }
    }
    return NULL;
}
