#include <dolphin/types.h>

extern const f32 kZeroDuration;

/**
 * @note Address: 0x80032D94
 * @note Size: 0x20
 *
 * TRUE 100% - named the pooled float constant (kZeroDuration, a 0.0f
 * shared with game/SetRenderSlotFlags2.c and game/sweep/sweep_80032930.c/
 * sweep_80032C34.c - same .sdata2 slot, confirmed via ground-truth
 * relocation target) instead of a bare 0.0f literal, closing the old
 * anonymous-vs-named relocation gap. Clears ctx->0x74's own +0x51 byte,
 * +0x10 float (stored twice - a genuine retail redundancy, confirmed via
 * ground-truth disasm, not an m2c artifact), and +0x54 s16. Real
 * struct/field names unconfirmed. 1 caller found (0x8004D0A4), still
 * unclaimed.
 */
void MaybeResetActorSubStateAt0x10(void *ctx) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(s8 *) ((u8 *) sub + 0x51) = 0;
    *(f32 *) ((u8 *) sub + 0x10) = kZeroDuration;
    *(s16 *) ((u8 *) sub + 0x54) = 0;
    *(f32 *) ((u8 *) sub + 0x10) = kZeroDuration;
}
