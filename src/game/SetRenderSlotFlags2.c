#include <dolphin/types.h>

extern f32 kZeroDuration;

/**
 * @note Address: 0x80032DB4
 * @note Size: 0x30
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80032C58_text.s).
 * Same ctx+0x74 render-slot pattern as MaybeConfigureRenderSlot - ORs
 * `flags` into a u16 at slot+0x56; if bit 0 of `flags` is set, also resets
 * the slot's own +0x10/+0x14 floats to kZeroDuration (a shared 0.0f
 * .sdata2 constant, also used by game/MaybeResetActorSubStateAt0x10.c and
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
