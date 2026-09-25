#include <dolphin/types.h>

/**
 * @note Address: 0x8007D324
 * @note Size: 0x10
 * @note Match: 100.00% (fuzzy)
 *
 * Returns ctx->0x74's own +0x21 byte field, sign-extended.
 */
s8 GetActorSubStateFlagByte(void *ctx) {
    u8 val = *(u8 *) ((u8 *) *(void **) ((u8 *) ctx + 0x74) + 0x21) & (u64) -1;
    s8 result = (s8) val;
    return result;
}
