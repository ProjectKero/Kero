#include <dolphin/types.h>
#include "game/SwitchAnimChannel.h"
#include "game/MaybeSetTargetIdAndFlag.h"

extern void fn_80012E04(void *a, void *b, void *c, f32 d); /* still undecompiled */
#include "game/AdvanceAnimTimerAndEvaluate.h"

/**
 * @note Address: 0x80010690
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * `b`'s +0x7A byte is a state selector. The case-1 path calls
 * AdvanceAnimTimerAndEvaluate's own real 2-arg canonical signature
 * (f32(void *ctx, f32 delta)) - ground-truth disasm confirms no f1
 * setup happens anywhere in THIS function before that call, meaning
 * `delta` is whatever fn_80010690's OWN caller already left in f1 at
 * entry. fn_80010690 itself has no known caller anywhere in the
 * project yet, so its own 3rd (float) parameter added here to make
 * that forwarding explicit is a best-effort placeholder name/position,
 * not independently confirmed against a real caller - revisit once one
 * turns up. `b` is genuinely unread in the case-1 path.
 */
void fn_80010690(void *a, void *b, f32 delta) {
    u8 *a1 = (u8 *) a;
    u8 *b1 = (u8 *) b;

    switch (*(u8 *) (b1 + 0x7A)) {
    case 0:
        *(u32 *) (b1 + 0xB8) = 0;
        fn_80012E04(a1, b1, a1 + 0x38, *(f32 *) (b1 + 0x9C));
        break;
    case 1:
        AdvanceAnimTimerAndEvaluate(a1, delta);
        break;
    }
}

/**
 * @note Address: 0x800106E4
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 */
void MaybeSetTargetIdAndFlag(void *ctx, s8 id) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(s8 *) ((u8 *) sub + 0x7A) = id;
    *(s32 *) ((u8 *) sub + 0) |= 0x50000000;
    SwitchAnimChannel(ctx, 0);
}
