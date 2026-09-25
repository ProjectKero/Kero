#include <dolphin/types.h>
#include "game/fn_80032C58.h"
#include "game/SharedConstants.h"


/**
 * @note Address: 0x80032C58
 * @note Size: 0x48
 * @note Match: 82.22% (fuzzy)
 *
 * Same `ctx+0x74` pattern as game/ResetActorSubStateAt0x10.c's own
 * sibling MaybeSetRenderSlotFlags2 (called right before this at this
 * function's own sole call site): ORs `a` into a u16 at `sub+0x2E`; if
 * bit 0 of `a` is set, also resets `sub+0x10`'s own record - `+0x0`
 * float to `kZeroDuration`, `+0x26` s16 to 0, `+0x22` copied from its
 * own `+0x2A` s16, `+0x28` s16 to 0 - and returns that record; otherwise
 * returns `sub` itself.
 *
 * NonMatching: logic/offsets fully confirmed - retail keeps `rec`
 * (`sub+0x10`) in its own separate register and stores its first field
 * with a plain `stfs`, while this folds the pointer arithmetic into an
 * auto-incrementing `stfsu` instead; the redundant `+0x26` reload
 * (matching retail's own real re-read, not a cached value) was needed
 * to avoid the compiler constant-folding it away entirely.
 */
void *fn_80032C58(void *ctx, s32 a) {
    u8 *sub = *(u8 **) ((u8 *) ctx + 0x74);

    *(u16 *) (sub + 0x2E) |= a;
    if (a & 1) {
        u8 *rec = sub + 0x10;
        s16 idx;

        *(f32 *) rec = kZeroDuration;
        *(s16 *) (rec + 0x26) = 0;
        idx = *(s16 *) (rec + 0x26);
        *(u16 *) (rec + 0x22) = *(s16 *) (rec + idx * 2 + 0x2A);
        *(u16 *) (rec + 0x28) = 0;
        return rec;
    }
    return sub;
}
