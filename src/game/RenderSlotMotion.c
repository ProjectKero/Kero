#include <dolphin/types.h>
#include "game/RenderSlotFlags.h"
#include "game/RenderSlot.h"

/**
 * @note Address: 0x8005426C
 * @note Size: 0xF0
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80053664_text.s).
 * Same ctx+0x74 nested render-slot pattern as MaybeConfigureRenderSlot
 * (game/RenderSlotFlags.c) - see include/game/RenderSlot.h. Calls
 * fn_8003E6B8(ctx, 4), then writes 4 caller-supplied floats into the
 * slot's own motionA/motionC/motionD/motionB fields (+0x38/+0x3C/+0x40/
 * +0x44 = a/c/d/b, not the call's own a/b/c/d order - confirmed by disasm,
 * not guessed) and clears unk34. Sets flag bit 0x20 in ctx+0x10, then
 * copies a run of 9 floats from ctx's own +0x44..0x64 into slot's own
 * motionSync[0..8] (+0x48..0x68) - each destination = its own source
 * offset + 4, i.e. slot mirrors this block of ctx but shifted 4 bytes
 * later in its own layout (NOT a same-buffer history/ring shift, since
 * source and destination are 2 different objects; this just syncs ctx's
 * current block into the slot's copy). motionSync[0]/[1..3] are the same
 * memory MaybeLinkRenderSlot writes as scale/target-position - one real
 * f32[9] array, not two competing fields. True 100%.
 */
void MaybeInitRenderSlotMotion(void *ctx, f32 a, f32 b, f32 c, f32 d) {
    RenderSlot *slot;

    fn_8003E6B8(ctx, 4);
    slot = *(RenderSlot **) ((u8 *) ctx + 0x74);
    slot->unk34 = 0;
    slot->motionA = a;
    slot->motionC = c;
    slot->motionD = d;
    slot->motionB = b;

    *(s32 *) ((u8 *) ctx + 0x10) |= 0x20;

    slot->motionSync[0] = *(f32 *) ((u8 *) ctx + 0x44);
    slot->motionSync[1] = *(f32 *) ((u8 *) ctx + 0x48);
    slot->motionSync[2] = *(f32 *) ((u8 *) ctx + 0x4C);
    slot->motionSync[3] = *(f32 *) ((u8 *) ctx + 0x50);
    slot->motionSync[4] = *(f32 *) ((u8 *) ctx + 0x54);
    slot->motionSync[5] = *(f32 *) ((u8 *) ctx + 0x58);
    slot->motionSync[6] = *(f32 *) ((u8 *) ctx + 0x5C);
    slot->motionSync[7] = *(f32 *) ((u8 *) ctx + 0x60);
    slot->motionSync[8] = *(f32 *) ((u8 *) ctx + 0x64);
}
