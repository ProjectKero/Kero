#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/ActorCode1DExtraData.h"
#include "game/RenderSlotFlags.h"
#include "game/SetActorExtraDataByteAsTevColor0.h"
#include "game/SharedConstants.h"
#include "game/fn_8005B3BC.h"

/**
 * @note Address: 0x8005B3BC
 * @note Size: 0xA0
 * @note Match: 100.00% (fuzzy)
 *
 * Subtype-0x1D init. Allocates the extra-data substruct also used by
 * this file's own siblings (game/ClearActorExtraDataFlag0x2At0x22.c's
 * ClearActorExtraDataFlag0x2At0x22/RestoreActorScaleAndFlags - same +0x20/+0x22/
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
 */
void fn_8005B3BC(s32 a, f32 b) {
    Actor *ctx = (Actor *) a;
    ActorCode1DExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_1D);
    extra = ctx->extraData;

    extra->launchSpeed = b;
    extra->linked = NULL;
    extra->state = 0;
    extra->timer = kHitReactionTimerZero;
    extra->flags |= 0x2;

    extra->baseScale = ctx->scale;
    extra->unk3E = 0;

    ctx->callback = SetActorExtraDataByteAsTevColor0;
    ctx->flags |= 0x20;
}
