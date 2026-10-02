#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Scene.h"
#include "game/RenderSlotFlags.h"
#include "game/SetActorExtraDataByteField0x27.h"
#include "game/Actor.h"

#include "game/SpawnMarkerDecalSlot.h"

/**
 * @note Address: 0x8007494C
 * @note Size: 0xC
 * @note Match: 100.00% (fuzzy)
 *
 * Stores a byte into the actor's own extra-data buffer at +0x27.
 * Confirmed caller is OpSetActorExtraDataByteField0x27 (game/ForwardTwoValues33.c),
 * reached only through g_actorEventOpcodeTable.
 */
void SetActorExtraDataByteField0x27(Actor *actor, s32 value) {
    void *extraData = actor->extraData;
    *(s8 *) ((u8 *) extraData + 0x27) = value;
}

/**
 * @note Address: 0x80074958
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Calls InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_2A) (same shared dispatcher
 * game/RenderSlotFlags.c/RenderSlotMotion.c already call with codes
 * 0x41/4 - unported, a large jump-table-dispatched function), sets 2
 * fields on ctx's own extra-data buffer (`+0x24` = 4, `+0x27` = 0),
 * then calls SpawnMarkerDecalSlot with the global actor pool's own
 * `+0x1C` context, `ctx`, the extra-data pointer, and `ctx`'s own scale
 * X field. Sole caller (fn_8002DCD0, itself unnamed) not investigated -
 * real purpose/event meaning not confirmed, hence the Maybe prefix.
 */
void NotifyActorSoundEvent(Actor *ctx) {
    void *extraData;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_2A);
    extraData = ctx->extraData;
    *(s8 *) ((u8 *) extraData + 0x24) = 4;
    *(s8 *) ((u8 *) extraData + 0x27) = 0;
    SpawnMarkerDecalSlot((void *) g_scene->field0x1C, ctx, ctx->scale.x);
}
