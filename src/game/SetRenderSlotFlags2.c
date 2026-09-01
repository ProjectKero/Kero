#include <dolphin/types.h>

extern f32 lbl_8029D074;

/**
 * @note Address: 0x80032DB4
 * @note Size: 0x30
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80032C58_text.s).
 * Same ctx+0x74 render-slot pattern as MaybeConfigureRenderSlot - ORs
 * `flags` into a u16 at slot+0x56; if bit 0 of `flags` is set, also resets
 * the slot's own +0x10/+0x14 floats to lbl_8029D074 and clears a byte at
 * +0x50. True 100% - the lbl_8029D074 constant needed caching in a local
 * (`val`) to match retail's single load reused for both fields (see
 * game/InitRenderSlotFromTemplate.c's own comment for this same tell on a
 * plain scalar global).
 */
void MaybeSetRenderSlotFlags2(void *ctx, s32 flags) {
    u8 *slot = *(u8 **) ((u8 *) ctx + 0x74);

    *(u16 *) (slot + 0x56) |= flags;
    if (flags & 1) {
        f32 val = lbl_8029D074;

        *(f32 *) (slot + 0x10) = val;
        *(s8 *) (slot + 0x50) = 0;
        *(f32 *) (slot + 0x14) = val;
    }
}
