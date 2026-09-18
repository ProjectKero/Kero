#include <dolphin/types.h>
#include "game/SwitchAnimChannel.h"
#include "game/MaybeSetTargetIdAndFlag.h"

extern void fn_80012E04(void *a, void *b, void *c, f32 d); /* still undecompiled */
/* AdvanceAnimTimerAndEvaluate's real, decompiled signature
 * (game/AdvanceAnimTimerAndEvaluate.c) is f32(void *ctx, f32 delta), and
 * `delta` is genuinely consumed there (a real per-frame timer-advance
 * computation, not dead - see that file's own doc comment). Confirmed
 * via ground-truth disasm (build/GKREB2/asm/game/fn_80010690.s): this
 * call site's `bl` has NO argument setup at all - r3 still holds this
 * function's own `a` unchanged since entry, and `delta` (f1) is
 * whatever value the CALLER of fn_80010690 itself left there.
 * UNRESOLVED: fn_80010690 itself has no known real caller anywhere in
 * the project yet (grepped project-wide, zero hits), so where the real
 * `delta` value ultimately originates - and whether fn_80010690's own
 * declared signature is silently missing an f32 parameter of its own,
 * the same class of multi-level threading bug found and fixed on
 * game/SetActorField0x17AndExtraDataShortField0x56.c - genuinely can't
 * be confirmed yet. Not the same as a settled "hidden forward idiom";
 * revisit once a real caller of fn_80010690 is found. `b`, this
 * function's OTHER parameter, is genuinely never read here at all
 * (dead, not passed to the callee in any register). */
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
 *
 * Confirmed via ground-truth disasm (matches m2c's translation, modulo
 * m2c misreading the final call's args - r3 is still the original ctx
 * at that point, not the sub-object, so it's really
 * SwitchAnimChannel(ctx, 0), the same call shape as
 * InitRenderSlotFromTemplate's own final call). Writes `id` into
 * ctx->0x74's +0x7A byte and ORs 0x50000000 into that sub-object's
 * first word, then finishes with SwitchAnimChannel(ctx, 0). Address-
 * contiguous with fn_80010690 above, fused into this file.
 */
void MaybeSetTargetIdAndFlag(void *ctx, s8 id) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(s8 *) ((u8 *) sub + 0x7A) = id;
    *(s32 *) ((u8 *) sub + 0) |= 0x50000000;
    SwitchAnimChannel(ctx, 0);
}
