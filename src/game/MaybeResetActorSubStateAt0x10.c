#include <dolphin/types.h>

/**
 * @note Address: 0x80032D94
 * @note Size: 0x20
 *
 * True 100% except 1 accepted anonymous-vs-named pooled-float-constant
 * relocation gap (0.0f - same class as game/Mtx33ToMtx44.c). Clears
 * ctx->0x74's own +0x51 byte, +0x10 float (stored twice - a genuine
 * retail redundancy, confirmed via ground-truth disasm, not an m2c
 * artifact), and +0x54 s16. Real struct/field names unconfirmed. 1
 * caller found (0x8004D0A4), still unclaimed.
 */
void MaybeResetActorSubStateAt0x10(void *ctx) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(s8 *) ((u8 *) sub + 0x51) = 0;
    *(f32 *) ((u8 *) sub + 0x10) = 0.0f;
    *(s16 *) ((u8 *) sub + 0x54) = 0;
    *(f32 *) ((u8 *) sub + 0x10) = 0.0f;
}
