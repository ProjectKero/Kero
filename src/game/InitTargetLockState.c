#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"

#include "game/GetSceneTextureId.h"
#include "game/InitTargetLockState.h"


/**
 * @note Address: 0x8008FDF4
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * `InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_3C)` is called before `ctx->0x74` is even fetched.
 * Clears ctx->0x74's +0x1E byte, then sets its +0x1C s16 field from
 * GetSceneTextureId(target->0x14) if a target was given, else to -1.
 * Returns ctx unchanged.
 */
void *InitTargetLockState(void *ctx, void *target) {
    void *sub;
    s32 result;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_3C);
    sub = *(void **) ((u8 *) ctx + 0x74);
    *(s8 *) ((u8 *) sub + 0x1E) = 0;
    if (target != NULL) {
        result = GetSceneTextureId(*(u16 *) ((u8 *) target + 0x14));
    } else {
        result = -1;
    }
    *(s16 *) ((u8 *) sub + 0x1C) = result;
    return ctx;
}
