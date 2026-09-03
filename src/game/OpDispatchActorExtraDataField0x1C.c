#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeSetCurrentActorExtraDataShortField0x1C(s32 a);
extern void MaybeSetCurrentActorExtraDataField0x1CAndFlag0x26(s32 a, s32 b);

/**
 * @note Address: 0x8002DB84
 * @note Size: 0x48
 *
 * Tests `list[0]` itself (the forward argSlot right after this call's
 * base, not a `list[-N]` backward index) - 1 forwards list[-1] to the
 * already-named MaybeSetCurrentActorExtraDataShortField0x1C (real 1-arg
 * `(s16 value)` signature - this call site passes it as a full s32
 * without truncating, a historical prototype mismatch of the same kind
 * documented on several sibling files); 2 forwards list[-2],list[-1] to
 * the already-named MaybeSetCurrentActorExtraDataField0x1CAndFlag0x26
 * (game/SetCurrentActorContext.c); any other value is a no-op. No
 * result stored. Written as if/else-if (not switch) to match retail's
 * real compare order (tests ==1 before ==2 - a `switch` here compiles
 * the opposite order). True 100%.
 */
void OpDispatchActorExtraDataField0x1C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    if (args[0] == 1) {
        MaybeSetCurrentActorExtraDataShortField0x1C(args[-1]);
    } else if (args[0] == 2) {
        MaybeSetCurrentActorExtraDataField0x1CAndFlag0x26(args[-2], args[-1]);
    }
}
