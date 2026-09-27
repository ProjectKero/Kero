#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/RenderSlotFlags.h"
#include "game/SharedConstants.h"
#include "game/fn_8005B3BC.h"

extern s32 SetActorExtraDataByteAsTevColor0(void *actor);

typedef struct { u32 a, b; } WordPair;

/**
 * @note Address: 0x8005B3BC
 * @note Size: 0xA0
 *
 * Subtype-0x1D init. Allocates the extra-data substruct also used by
 * this file's own siblings (game/ClearActorExtraDataFlag0x2At0x22.c's
 * MaybeClearActorExtraDataFlag0x2At0x22/fn_8005B354 - same +0x20/+0x22/
 * +0x24/+0x28/+0x30-0x38 fields, confirmed by that file's own reset
 * logic being this function's exact inverse): sets +0x40 to `b`, clears
 * the +0x28 linked-actor pointer, clears +0x20, resets the +0x24 timer
 * to kHitReactionTimerZero, ORs bit 0x2 into the +0x22 flags halfword,
 * caches ctx's own current scale into +0x30/+0x34/+0x38, clears +0x3E,
 * installs SetActorExtraDataByteAsTevColor0 as ctx's own callback
 * (+0x78), and ORs flag bit 0x20 into ctx's own flags word.
 *
 * Only confirmed caller: game/ActorEventHandlers_8002C040.c (forwards
 * an actor-event's stack[-2]/stack[-1]-as-float pair).
 *
 * @note Match: 100% (TRUE) - retail batches the scaleX/scaleY copy as
 * a single load-load-store-store (register-tiebreak lever: a named
 * WordPair struct-copy forces the same shape; plain 2 separate u32
 * copies left a 14/41-insn r5-vs-r6 register-allocation residual).
 */
void fn_8005B3BC(s32 a, f32 b) {
    Actor *ctx = (Actor *) a;
    u8 *extraData;

    InitCtxSubtypeAndAllocExtraData(ctx, 0x1D);
    extraData = (u8 *) ctx->extraData;

    *(f32 *) (extraData + 0x40) = b;
    *(u32 *) (extraData + 0x28) = 0;
    extraData[0x20] = 0;
    *(f32 *) (extraData + 0x24) = kHitReactionTimerZero;
    *(u16 *) (extraData + 0x22) |= 0x2;

    *(WordPair *) (extraData + 0x30) = *(WordPair *) &ctx->scaleX;
    *(u32 *) (extraData + 0x38) = *(u32 *) &ctx->scaleZ;
    extraData[0x3E] = 0;

    ctx->callback = SetActorExtraDataByteAsTevColor0;
    ctx->flags |= 0x20;
}
