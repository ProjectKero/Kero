#include <dolphin/types.h>
#include "game/PoolNodeList.h"
#include "game/fn_80134D70.h"
extern void *g_actorManager;
extern const f32 kHitReactionField0x28Zero;

/**
 * @note Address: 0x8004D908
 * @note Size: 0x94
 *
 * Real logic 100% correct, confirmed via ground-truth disasm. The
 * previous version of this file called MaybeReleasePoolNode with only
 * 1 argument - a real bug, not a stylistic choice: retail's actual r4
 * at that `bl` still holds `sub->0x40` from the earlier load used for
 * the `!= 0` check (nothing overwrites r4 in between), i.e. that field
 * value itself IS the real 2nd argument (`node`), confirmed via
 * MaybeReleasePoolNode's own real 2-param signature (game/ReleasePoolNode.c).
 * If ctx->0x74's +0x40 pool-node handle is set, releases it via
 * MaybeReleasePoolNode(g_actorManager->0x48, node) and clears it. Always
 * ORs bit 0x40 into ctx->0x10, and if bit 0x800000 is also set,
 * dispatches via fn_80134D70(g_actorManager->0x44, ctx->0x18, ctx, 2)
 * (same call shape as MaybeCheckObjectTrigger's own dispatch).
 * Finishes by resetting ctx->0x74's +0x28 float to kHitReactionField0x28Zero and
 * +0x26 byte to 2. Real struct/field names unconfirmed.
 */
void MaybeFinishHitReaction(void *ctx) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);
    void *node = *(void **) ((u8 *) sub + 0x40);

    if (node != NULL) {
        MaybeReleasePoolNode(*(s32 *) ((u8 *) g_actorManager + 0x48), node);
        *(u32 *) ((u8 *) sub + 0x40) = 0;
    }
    *(s32 *) ((u8 *) ctx + 0x10) |= 0x40;
    if (*(s32 *) ((u8 *) ctx + 0x10) & 0x800000) {
        fn_80134D70(*(s32 *) ((u8 *) g_actorManager + 0x44), *(s16 *) ((u8 *) ctx + 0x18), ctx, 2);
    }
    *(f32 *) ((u8 *) sub + 0x28) = kHitReactionField0x28Zero;
    *(s8 *) ((u8 *) sub + 0x26) = 2;
}

/**
 * @note Address: 0x8004D99C
 * @note Size: 0xC
 *
 * Reads a u16 from the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x20. Reached only through
 * g_actorInitValueHandlers via game/ActorEventHandlerCluster_8002F1E8.c
 * (that file's own doc comment names this as its still-unconfirmed
 * getter target). True 100%. Graduated out of the sweep pile.
 */
u16 MaybeGetActorExtraDataShortField0x20(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    return *(u16 *) ((u8 *) extraData + 0x20);
}
