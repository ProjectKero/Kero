#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/ActorCode3CExtraData.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"

#include "game/GetSceneTextureId.h"
#include "game/InitTargetLockState.h"


/**
 * @note Address: 0x8008FDF4
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * `InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_3C)` is called before `ctx->extraData` is even fetched.
 * Clears the ActorCode3CExtraData state, then sets its kind from
 * GetSceneTextureId(target->shapeIndex) if a target was given, else to -1.
 * Returns ctx unchanged.
 */
void *InitTargetLockState(void *ctx, void *target) {
    ActorCode3CExtraData *sub;
    s32 result;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_3C);
    sub = ((Actor *) ctx)->extraData;
    sub->state = 0;
    if (target != NULL) {
        result = GetSceneTextureId(((Actor *) target)->shapeIndex);
    } else {
        result = -1;
    }
    sub->kind = result;
    return ctx;
}
