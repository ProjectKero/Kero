#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/ActorCode1EExtraData.h"
#include "game/SharedConstants.h"
#include "game/InitActorCode1E.h"
#include "game/RenderSlotFlags.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"

/**
 * @note Address: 0x8005AC24
 * @note Size: 0xC0
 * @note Match: 100.00% (fuzzy)
 *
 * Sets `ctx` up as a code 0x1E launcher (ActorCode1EExtraData): the actor
 * that records its phase logs, the actor itself and its position as home,
 * state 5 (TickActorCode1E puts it at rest), a yaw spread of 0x1E degrees and
 * a launch speed ceiling of 5.5. When ctx has flag 0x10000000 the grab radius
 * lbl_8029BD18 is scaled by its X scale. Returns ctx.
 */
Actor *InitActorCode1E(Actor *ctx) {
    ActorCode1EExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_1E);
    extra = ctx->extraData;
    extra->child = AllocChildActorWithShapeRecordBuffer(ctx);
    extra->owner = ctx;
    extra->home = extra->owner->pos;
    extra->flags = 0;
    extra->state = 5;
    extra->timer = kActorExtraDataDefaultZero;
    extra->launchYaw = 0;
    extra->yawSpread = 0x1E;
    extra->maxSpeed = kActorExtraDataDefaultTimeout;
    if (ctx->flags & 0x10000000) {
        lbl_8029BD18 *= ctx->scale.x;
    }
    ctx->flags |= 0x20;
    return ctx;
}
