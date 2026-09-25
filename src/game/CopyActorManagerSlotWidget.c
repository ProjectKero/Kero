#include <dolphin/types.h>
#include <string.h>
#include "game/CopyActorManagerSlotWidget.h"
#include "game/fn_800ABE98.h"
#include "game/Actor.h"

extern void fn_800BEB8C(void *a, void *b); /* still fully unclaimed - real
                                              * 2-arg signature confirmed via
                                              * this caller's own disasm. */

/**
 * @note Address: 0x800ABE58
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Copies one player slot's per-actor-manager widget sub-struct
 * (`pool + slot*0x3A0 + 0x70`, the same 0x3A0-byte-stride, 4-slot layout
 * game/InitActorManager.c's own top comment establishes) from `srcSlot`
 * into `destSlot`.
 */
void CopyActorManagerSlotWidget(void *pool, s32 destSlot, s32 srcSlot) {
    memcpy((u8 *) pool + destSlot * 0x3A0 + 0x70, (u8 *) pool + srcSlot * 0x3A0 + 0x70, 0x3A0);
}

/**
 * @note Address: 0x800ABE98
 * @note Size: 0x84
 * @note Match: 100.00% (fuzzy)
 *
 * `a` is `g_actorManager` (a pool of the same 0x3A0-byte-stride, 4-slot
 * widget layout this file's own CopyActorManagerSlotWidget uses). `a`'s
 * own +0xc field caches a "current widget" pointer; this function
 * conditionally refreshes it. If `a->0xc`'s own +0x2f2 halfword is
 * 0xFFFF, or that value doesn't match `(b->renderSlotBits & 0xF) << 6`
 * (a bit-rearrangement of `b`'s own `renderSlotBits` halfword,
 * re-derived directly from the real `rlwinm` bit-rotate/mask via
 * ground-truth disasm), does nothing (returns the CURRENT `a->0xc`
 * unchanged). Otherwise, if `d`
 * is nonzero, calls fn_800BEB8C(a, a->0xc) (still fully unclaimed)
 * first; either way, refreshes `a->0xc` to `a + c*0x3A0 + 0x70` (the
 * `c`th slot's own widget sub-struct) and returns it. Was previously
 * unclaimed; sole real caller (game/ActorEventHandlerCluster_8002C040.c)
 * discards the return value - widened the pre-existing header's stale
 * `void` signature to `void*` since retail's own body always loads
 * a->0xc into r3 right before returning. Real struct/field names past
 * the confirmed Actor field unconfirmed - kept as raw offsets.
 */
void *fn_800ABE98(void *a, s32 b, s32 c, s32 d) {
    u8 *aB = (u8 *) a;
    u8 *cur = *(void **) (aB + 0xc);
    Actor *actor = (Actor *) b;

    if (*(u16 *) (cur + 0x2f2) != 0xFFFF &&
        *(u16 *) (cur + 0x2f2) == (u16) ((actor->renderSlotBits >> 6) & 0x3FF)) {
        if (d != 0) {
            fn_800BEB8C(aB + c * 0x3A0 + 0x70, cur);
        }

        *(void **) (aB + 0xc) = aB + c * 0x3A0 + 0x70;
    }

    return *(void **) (aB + 0xc);
}
