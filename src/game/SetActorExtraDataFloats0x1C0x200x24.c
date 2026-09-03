#include <dolphin/types.h>

/**
 * @note Address: 0x8008748C
 * @note Size: 0x1C
 *
 * Stores 3 floats into the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x1C/+0x20/+0x24 (a position-like
 * triple). Confirmed caller is MaybeConfigureRenderSlotFromCtx
 * (game/ConfigureRenderSlotFromCtx.c), forwarding 3 floats read from
 * immediately before its own `ctx` argument. Real field meaning
 * unconfirmed beyond the offsets/widths. True 100%. Graduated out of
 * the sweep pile.
 */
void MaybeSetActorExtraDataFloats0x1C0x200x24(void *actor, f32 x, f32 y, f32 z) {
    *(f32 *) ((u8 *) *(void **) ((u8 *) actor + 0x74) + 0x1C) = x;
    *(f32 *) ((u8 *) *(void **) ((u8 *) actor + 0x74) + 0x20) = y;
    *(f32 *) ((u8 *) *(void **) ((u8 *) actor + 0x74) + 0x24) = z;
}
