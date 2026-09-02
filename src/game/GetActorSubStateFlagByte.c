#include <dolphin/types.h>

/**
 * @note Address: 0x8007D324
 * @note Size: 0x10
 *
 * true 100% - same `& (u64) -1` red-herring mask as MaybeGetSignedByteField
 * (see game/GetSignedByteField.c) closes the same 2-instruction r0-vs-r3
 * register tie-break. Returns ctx->0x74's own +0x21 byte field,
 * sign-extended. Sole bl caller at 0x8002D5E0, not yet identified. Real
 * struct/field names unconfirmed.
 */
s8 MaybeGetActorSubStateFlagByte(void *ctx) {
    u8 val = *(u8 *) ((u8 *) *(void **) ((u8 *) ctx + 0x74) + 0x21) & (u64) -1;
    s8 result = (s8) val;
    return result;
}
