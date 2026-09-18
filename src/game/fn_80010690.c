#include <dolphin/types.h>
#include "game/SwitchAnimChannel.h"
#include "game/MaybeSetTargetIdAndFlag.h"

extern void fn_80012E04(void *a, void *b, void *c, f32 d); /* still undecompiled */
/* AdvanceAnimTimerAndEvaluate's real signature is f32(void *ctx, f32 delta);
 * delta is genuinely consumed there, not dead. This call site sets up
 * no argument register at all - delta (f1) is whatever fn_80010690's
 * OWN caller left there, and fn_80010690 has no known caller anywhere
 * in the project yet, so where that value really comes from - and
 * whether fn_80010690 itself is silently missing an f32 parameter - is
 * unresolved, not a settled forwarding idiom; revisit once a real
 * caller turns up. `b` is genuinely unread here. */
extern f32 AdvanceAnimTimerAndEvaluate(void *ctx);

/**
 * @note Address: 0x80010690
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Dispatches on `b`'s own `+0x7A` state byte: state 0 clears
 * `b->0xB8` to 0 then calls the still-undecompiled
 * fn_80012E04(a, b, a+0x38, b->0x9C); state 1 forwards to
 * AdvanceAnimTimerAndEvaluate(a, <implicit delta forward>); any other
 * state does nothing.
 */
void fn_80010690(void *a, void *b) {
    u8 *a1 = (u8 *) a;
    u8 *b1 = (u8 *) b;

    switch (*(u8 *) (b1 + 0x7A)) {
    case 0:
        *(u32 *) (b1 + 0xB8) = 0;
        fn_80012E04(a1, b1, a1 + 0x38, *(f32 *) (b1 + 0x9C));
        break;
    case 1:
        AdvanceAnimTimerAndEvaluate(a1);
        break;
    }
}

/**
 * @note Address: 0x800106E4
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Writes `id` into ctx->0x74's +0x7A byte and ORs 0x50000000 into that
 * sub-object's first word, then finishes with SwitchAnimChannel(ctx, 0)
 * (the ctx pointer, not the sub-object).
 */
void MaybeSetTargetIdAndFlag(void *ctx, s8 id) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(s8 *) ((u8 *) sub + 0x7A) = id;
    *(s32 *) ((u8 *) sub + 0) |= 0x50000000;
    SwitchAnimChannel(ctx, 0);
}
