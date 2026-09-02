#include <dolphin/types.h>

/**
 * @note Address: 0x8006DC6C
 * @note Size: 0xC
 *
 * true 100% - the `& (u64) -1` mask on the loaded byte is a red herring:
 * mathematically a no-op, but its mere presence perturbs MWCC's
 * register allocator enough to load the byte directly into r3 (matching
 * retail's `lbz r3,2(r3); extsb r3,r3`) instead of staging it through r0
 * (found via decomp-permuter). Returns ctx's own +2 byte field, sign-
 * extended. 4 direct bl callers found, none yet identified. Real
 * struct/field names unconfirmed.
 */
s8 MaybeGetSignedByteField(void *ctx) {
    u8 val = *(u8 *) ((u8 *) ctx + 2) & (u64) -1;
    s8 result = (s8) val;
    return result;
}
