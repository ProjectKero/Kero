#include <dolphin/types.h>

extern void fn_8003E6B8(void *ctx, s32 code);

/**
 * @note Address: 0x8005426C
 * @note Size: 0xF0
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80053664_text.s).
 * Same ctx+0x74 nested render-slot pattern as MaybeConfigureRenderSlot
 * (game/RenderSlotFlags.c) - calls fn_8003E6B8(ctx, 4), then writes 4
 * caller-supplied floats into the slot's own fields (+0x38/+0x3C/+0x40/
 * +0x44 = a/c/d/b, not the call's own a/b/c/d order - confirmed by disasm,
 * not guessed) and clears a s16 field (+0x34). Sets flag bit 0x20
 * in ctx+0x10, then copies a run of 9 floats from ctx's own +0x44..0x64
 * into slot's own +0x48..0x68 (each destination = its own source offset
 * + 4, i.e. slot mirrors this block of ctx but shifted 4 bytes later in
 * its own layout - NOT a same-buffer history/ring shift, since source
 * and destination are 2 different objects; this just syncs ctx's current
 * block into the slot's copy). True 100%.
 */
void MaybeInitRenderSlotMotion(void *ctx, f32 a, f32 b, f32 c, f32 d) {
    u8 *slot;

    fn_8003E6B8(ctx, 4);
    slot = *(u8 **) ((u8 *) ctx + 0x74);
    *(s16 *) (slot + 0x34) = 0;
    *(f32 *) (slot + 0x38) = a;
    *(f32 *) (slot + 0x3C) = c;
    *(f32 *) (slot + 0x40) = d;
    *(f32 *) (slot + 0x44) = b;

    *(s32 *) ((u8 *) ctx + 0x10) |= 0x20;

    *(f32 *) (slot + 0x48) = *(f32 *) ((u8 *) ctx + 0x44);
    *(f32 *) (slot + 0x4C) = *(f32 *) ((u8 *) ctx + 0x48);
    *(f32 *) (slot + 0x50) = *(f32 *) ((u8 *) ctx + 0x4C);
    *(f32 *) (slot + 0x54) = *(f32 *) ((u8 *) ctx + 0x50);
    *(f32 *) (slot + 0x58) = *(f32 *) ((u8 *) ctx + 0x54);
    *(f32 *) (slot + 0x5C) = *(f32 *) ((u8 *) ctx + 0x58);
    *(f32 *) (slot + 0x60) = *(f32 *) ((u8 *) ctx + 0x5C);
    *(f32 *) (slot + 0x64) = *(f32 *) ((u8 *) ctx + 0x60);
    *(f32 *) (slot + 0x68) = *(f32 *) ((u8 *) ctx + 0x64);
}
