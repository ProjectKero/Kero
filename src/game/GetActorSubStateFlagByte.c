#include <dolphin/types.h>

/**
 * @note Address: 0x8007D324
 * @note Size: 0x10
 *
 * NonMatching: real logic 100% correct, 2-instruction r0-vs-r3
 * register tie-break (same class as MaybeGetSignedByteField, see
 * game/GetSignedByteField.c), not chased. Returns ctx->0x74's own
 * +0x21 byte field, sign-extended. Sole bl caller at 0x8002D5E0, not
 * yet identified. Real struct/field names unconfirmed.
 */
s8 MaybeGetActorSubStateFlagByte(void *ctx) {
    return (s8) *(u8 *) ((u8 *) *(void **) ((u8 *) ctx + 0x74) + 0x21);
}
