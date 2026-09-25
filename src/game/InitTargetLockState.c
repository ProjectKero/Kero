#include <dolphin/types.h>
#include "game/RenderSlotFlags.h"

#include "game/GetActorManagerTextureId.h"


/**
 * @note Address: 0x8008FDF4
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * `InitCtxSubtypeAndAllocExtraData(ctx, 0x3C)` is called before `ctx->0x74` is even fetched.
 * Clears ctx->0x74's +0x1E byte, then sets its +0x1C s16 field from
 * GetActorManagerTextureId(target->0x14) if a target was given, else to -1.
 * Returns ctx unchanged.
 *
 * Was NonMatching (96.07%, 0x74 vs 0x70): the `result` local must stay
 * `s32` (matching GetActorManagerTextureId's real canonical s32 return,
 * see include/game/GetActorManagerTextureId.h) - narrowing it to `s16`
 * inserts a spurious truncation retail doesn't have. rawdiff IDENTICAL.
 */
void *InitTargetLockState(void *ctx, void *target) {
    void *sub;
    s32 result;

    InitCtxSubtypeAndAllocExtraData(ctx, 0x3C);
    sub = *(void **) ((u8 *) ctx + 0x74);
    *(s8 *) ((u8 *) sub + 0x1E) = 0;
    if (target != NULL) {
        result = GetActorManagerTextureId(*(u16 *) ((u8 *) target + 0x14));
    } else {
        result = -1;
    }
    *(s16 *) ((u8 *) sub + 0x1C) = result;
    return ctx;
}
