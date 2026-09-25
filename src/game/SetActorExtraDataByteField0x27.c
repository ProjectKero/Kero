#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/RenderSlotFlags.h"
#include "game/SetActorExtraDataByteField0x27.h"
#include "game/Actor.h"

#include "game/MaybeSpawnMarkerDecalSlot.h"

/**
 * @note Address: 0x8007494C
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Stores a byte into the actor's own extra-data buffer at +0x27.
 * Confirmed caller is OpForwardTwoValues33 (game/ForwardTwoValues33.c),
 * reached only through g_actorEventOpcodeTable.
 */
void MaybeSetActorExtraDataByteField0x27(Actor *actor, s32 value) {
    void *extraData = actor->extraData;
    *(s8 *) ((u8 *) extraData + 0x27) = value;
}

/**
 * @note Address: 0x80074958
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Calls InitCtxSubtypeAndAllocExtraData(ctx, 0x2A) (same shared dispatcher
 * game/RenderSlotFlags.c/RenderSlotMotion.c already call with codes
 * 0x41/4 - unported, a large jump-table-dispatched function), sets 2
 * fields on ctx's own extra-data buffer (`+0x24` = 4, `+0x27` = 0),
 * then calls MaybeSpawnMarkerDecalSlot with the global actor pool's own
 * `+0x1C` context, `ctx`, the extra-data pointer, and `ctx`'s own scale
 * X field. Sole caller (fn_8002DCD0, itself unnamed) not investigated -
 * real purpose/event meaning not confirmed, hence the Maybe prefix.
 */
void MaybeNotifyActorSoundEvent(Actor *ctx) {
    void *extraData;

    InitCtxSubtypeAndAllocExtraData(ctx, 0x2A);
    extraData = ctx->extraData;
    *(s8 *) ((u8 *) extraData + 0x24) = 4;
    *(s8 *) ((u8 *) extraData + 0x27) = 0;
    MaybeSpawnMarkerDecalSlot((void *) g_actorManager->field0x1C, ctx, extraData, ctx->scaleX);
}
