#include <dolphin/types.h>
#include "game/PoolNodeList.h"
#include "game/fn_80134D70.h"
#include "game/ActorManager.h"
#include "game/Actor.h"
extern const f32 kHitReactionField0x28Zero;

/**
 * @note Address: 0x8004D908
 * @note Size: 0x94
 * @note Match: 99.73% (fuzzy)
 *
 * `ctx` is a real `Actor *` (game/Actor.h) - confirmed by its own
 * caller (game/UpdateHitReactionMovementState.c) independently reading
 * the same pointer's +0x16/+0x17 type/subtype bytes. The previous
 * version of this file called MaybeReleasePoolNode with only 1 argument
 * - a real bug, not a stylistic choice: retail's actual r4 at that `bl`
 * still holds `sub->0x40` from the earlier load used for the `!= 0`
 * check (nothing overwrites r4 in between), i.e. that field value
 * itself IS the real 2nd argument (`node`), confirmed via
 * MaybeReleasePoolNode's own real 2-param signature (game/ReleasePoolNode.c).
 * If ctx's own extra-data +0x40 pool-node handle is set, releases it via
 * MaybeReleasePoolNode(g_actorManager->0x48, node) and clears it. Always
 * ORs bit 0x40 into ctx's own flags, and if bit 0x800000 is also set,
 * dispatches via fn_80134D70(g_actorManager->0x44, ctx->unk18, ctx, 2)
 * (same call shape as MaybeCheckObjectTrigger's own dispatch).
 * Finishes by resetting the extra-data +0x28 float to
 * kHitReactionField0x28Zero and +0x26 byte to 2. Real extra-data
 * struct/field names unconfirmed.
 *
 * NonMatching, 2/37 insns (raw_bytes_match): retail computes
 * `g_actorManager->actorPool` directly into r3, then separately loads
 * `g_actorManager` into r5 for the 3rd arg; this compile instead loads
 * `g_actorManager` into r5 first and reuses it as the base for the r3
 * load. Tried a local `s32 actorPool` and a local `ActorManager *am`
 * alias for both uses - neither changed the allocation. Confirmed MWCC
 * call-argument register tiebreak, not reachable via source reordering.
 */
void MaybeFinishHitReaction(Actor *ctx) {
    void *sub = ctx->extraData;
    void *node = *(void **) ((u8 *) sub + 0x40);

    if (node != NULL) {
        MaybeReleasePoolNode((s32) g_actorManager->actorPool, node, g_actorManager);
        *(u32 *) ((u8 *) sub + 0x40) = 0;
    }
    ctx->flags |= 0x40;
    if (ctx->flags & 0x800000) {
        fn_80134D70((s32) g_actorManager->eventRecords, ctx->unk18, ctx, 2);
    }
    *(f32 *) ((u8 *) sub + 0x28) = kHitReactionField0x28Zero;
    *(s8 *) ((u8 *) sub + 0x26) = 2;
}

/**
 * @note Address: 0x8004D99C
 * @note Size: 0xC
 * @note Match: 100.00% (fuzzy)
 *
 * Reads a u16 from the actor's own extra-data buffer at +0x20. Reached
 * only through g_actorEventOpcodeTable via
 * game/ActorEventHandlerCluster_8002F1E8.c.
 */
s32 MaybeGetActorExtraDataShortField0x20(Actor *actor) {
    void *extraData = actor->extraData;
    return *(u16 *) ((u8 *) extraData + 0x20);
}
