#include <dolphin/types.h>
#include "game/PoolNodeList.h"
#include "game/fn_80134D70.h"
#include "game/Scene.h"
#include "game/Actor.h"
extern const f32 kHitReactionField0x28Zero;

/**
 * @note Address: 0x8004D908
 * @note Size: 0x94
 * @note Match: 100.00% (fuzzy)
 *
 * If the actor's extra-data +0x40 pool-node handle is set, releases it
 * back to the scene's actor pool and clears it. Always ORs bit 0x40 into
 * the actor's flags, and if bit 0x800000 is also set, dispatches event
 * 2 for the actor through fn_80134D70. Finishes by resetting the
 * extra-data +0x28 float to zero and the +0x26 byte to 2.
 */
void MaybeFinishHitReaction(Actor *ctx) {
    void *sub = ctx->extraData;
    void *node = *(void **) ((u8 *) sub + 0x40);

    if (node != NULL) {
        ReleasePoolNode(g_scene->actorPool, node);
        *(u32 *) ((u8 *) sub + 0x40) = 0;
    }
    ctx->flags |= 0x40;
    if (ctx->flags & 0x800000) {
        fn_80134D70((s32) g_scene->eventRecords, ctx->unk18, ctx, 2);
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
