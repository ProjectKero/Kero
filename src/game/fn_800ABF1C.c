#include <dolphin/types.h>
#include "game/fn_800ABF1C.h"
#include "game/ActorManager.h"
#include "game/ActorInitValueSecondHopTargets.h"

/* Still fully unclaimed - real signature inferred from this file's own
 * call site (2 args: an entry pointer and g_actorManager's own
 * primaryWidget field). */
extern void fn_800BEB8C(void *entry, void *primaryWidget);

/**
 * @note Address: 0x800ABF1C
 * @note Size: 0x70
 * @note Match: 66.79% (fuzzy)
 *
 * Same pool-record indexing as game/ActivateActorManagerWidget.c (`entry = a + c*0x3A0`).
 * Extracts a 10-bit field from `b`'s own +0x1a u16 value
 * (`(value >> 6) & 0x3FF`, confirmed via ground-truth disasm) and
 * stores it into `entry`'s own +0x362 u16 field. If `d` is 0, calls
 * ForwardToFn800CD028() (its own real callers elsewhere are confirmed
 * 0-arg; `entry` survives as a genuine leftover/dead value in r3 at
 * this specific call site, not modeled as a real argument, matching
 * this project's own established convention for this exact function -
 * see game/ActorInitValueSecondHopTargets.c's own top comment).
 * Otherwise calls the still-unclaimed fn_800BEB8C(entry+0x70,
 * g_actorManager->primaryWidget). Always finishes by storing
 * `entry+0x70` into `a`'s own +0xc field. Was previously unclaimed;
 * confirmed 1 real caller (game/ActorEventHandlerCluster_8002C040.c's
 * OpForwardGlobalThreeValues2). Real struct/field names unconfirmed -
 * kept as raw offsets.
 */
void fn_800ABF1C(void *a, s32 b, s32 c, s32 d) {
    u8 *base = (u8 *) a;
    u8 *entry = base + c * 0x3A0;
    u16 value = *(u16 *) ((u8 *) b + 0x1a);

    *(u16 *) (entry + 0x362) = (u16) ((value >> 6) & 0x3FF);

    if (d == 0) {
        ForwardToFn800CD028();
    } else {
        fn_800BEB8C(entry + 0x70, g_actorManager->primaryWidget);
    }

    *(void **) (base + 0xc) = entry + 0x70;
}
