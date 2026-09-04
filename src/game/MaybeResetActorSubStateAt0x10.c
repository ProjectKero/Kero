#include <dolphin/types.h>

extern const f32 kZeroDuration;

/**
 * @note Address: 0x80032D94
 * @note Size: 0x20
 *
 * TRUE 100% - named the pooled float constant (kZeroDuration, a 0.0f
 * shared with SetRenderSlotFlags2 below and game/sweep/sweep_80032930.c/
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

/**
 * @note Address: 0x80032DB4
 * @note Size: 0x30
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80032C58_text.s).
 * Same ctx+0x74 render-slot pattern as MaybeConfigureRenderSlot - ORs
 * `flags` into a u16 at slot+0x56; if bit 0 of `flags` is set, also resets
 * the slot's own +0x10/+0x14 floats to kZeroDuration (a shared 0.0f
 * .sdata2 constant, also used by MaybeResetActorSubStateAt0x10 above and
 * game/sweep/sweep_80032930.c/sweep_80032C34.c) and clears a byte at
 * +0x50. True 100% - the kZeroDuration constant needed caching in a local
 * (`val`) to match retail's single load reused for both fields (see
 * game/InitRenderSlotFromTemplate.c's own comment for this same tell on a
 * plain scalar global).
 */
void MaybeSetRenderSlotFlags2(void *ctx, s32 flags) {
    u8 *slot = *(u8 **) ((u8 *) ctx + 0x74);

    *(u16 *) (slot + 0x56) |= flags;
    if (flags & 1) {
        f32 val = kZeroDuration;

        *(f32 *) (slot + 0x10) = val;
        *(s8 *) (slot + 0x50) = 0;
        *(f32 *) (slot + 0x14) = val;
    }
}
