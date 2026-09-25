#include <dolphin/types.h>
#include "game/ConfigureActorSubStateEffect.h"

extern void fn_8003268C(void); /* still-undecompiled - real signature unconfirmed, referenced
                                 * here only by address as a sentinel/default-callback value. */
extern const f32 kZeroDuration; /* real 0.0f pooled constant, see game/ResetActorSubStateAt0x10.c */

/**
 * @note Address: 0x80032A60
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Reaches into `actor`'s own +0x74 substruct and writes: `kind` to
 * +0x5, the shared 0.0f pooled constant to +0x8, `duration` to +0xC,
 * and `ctx` to +0x20 - unless `ctx`'s own +0x78 field equals the
 * address of fn_8003268C (a default/no-op sentinel callback), in
 * which case +0x14 is left untouched instead of being overwritten
 * with that callback. Also sets bit 0x20000000 in `actor`'s own +0x10
 * flags word and always returns 1.
 */
s32 ConfigureActorSubStateEffect(void *actor, void *ctx, s8 kind, f32 duration) {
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
