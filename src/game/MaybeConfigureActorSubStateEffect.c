#include <dolphin/types.h>

extern void fn_8003268C(void); /* still-undecompiled - real signature unconfirmed, referenced
                                 * here only by address as a sentinel/default-callback value. */
extern const f32 kZeroDuration; /* real 0.0f pooled constant, see game/MaybeResetActorSubStateAt0x10.c */

/**
 * @note Address: 0x80032A60
 * @note Size: 0x44
 *
 * First-time decompile of a previously fully-unclaimed gap. Real
 * signature `(void *actor, void *ctx, s8 kind, f32 duration)` confirmed
 * via m2c/ground-truth disasm. No landed caller found project-wide yet.
 *
 * Reaches into `actor`'s own +0x74 substruct and writes: `kind` to +0x5,
 * the shared 0.0f pooled constant to +0x8, `duration` to +0xC, and
 * `ctx` to +0x20 - UNLESS `ctx`'s own +0x78 field equals the address of
 * still-undecompiled `fn_8003268C` (a default/no-op sentinel callback),
 * in which case +0x14 is left untouched instead of being overwritten
 * with that sentinel. Also sets bit 0x20000000 in `actor`'s own +0x10
 * flags word and always returns 1 (success). Real struct/field names
 * beyond this confirmed shape are unconfirmed - note this does NOT
 * appear to be the same "render slot" substruct game/RenderSlotFlags.c's
 * own MaybeConfigureRenderSlot writes at the SAME actor+0x74/+0x20
 * offset pair (that one stores a small constant `4`, not a real
 * pointer, at +0x20) - likely a different actor-type's own +0x74
 * substruct layout, not a conflict.
 *
 * TRUE 100%.
 */
s32 MaybeConfigureActorSubStateEffect(void *actor, void *ctx, s8 kind, f32 duration) {
    void *callback = *(void **) ((u8 *) ctx + 0x78);
    u8 *sub = *(void **) ((u8 *) actor + 0x74);

    if (callback != (void *) fn_8003268C) {
        *(void **) (sub + 0x14) = callback;
    }
    sub[5] = kind;
    *(f32 *) (sub + 8) = kZeroDuration;
    *(f32 *) (sub + 0xC) = duration;
    *(void **) (sub + 0x20) = ctx;
    *(s32 *) ((u8 *) actor + 0x10) |= 0x20000000;
    return 1;
}
