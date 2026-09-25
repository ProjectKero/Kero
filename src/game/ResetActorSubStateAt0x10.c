#include <dolphin/types.h>
#include "game/SharedConstants.h"


/**
 * @note Address: 0x80032D94
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Clears ctx->0x74's own +0x51 byte, +0x10 float (stored twice - a
 * genuine retail redundancy, not an artifact), and +0x54 s16.
 */
void ResetActorSubStateAt0x10(void *ctx) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(s8 *) ((u8 *) sub + 0x51) = 0;
    *(f32 *) ((u8 *) sub + 0x10) = kZeroDuration;
    *(s16 *) ((u8 *) sub + 0x54) = 0;
    *(f32 *) ((u8 *) sub + 0x10) = kZeroDuration;
}

/**
 * @note Address: 0x80032DB4
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Same ctx+0x74 render-slot pattern as MaybeConfigureRenderSlot: ORs
 * `flags` into a u16 at slot+0x56; if bit 0 of `flags` is set, also
 * resets the slot's own +0x10/+0x14 floats to kZeroDuration and
 * clears a byte at +0x50.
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
