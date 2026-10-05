#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Scene.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/SetActorExtraDataByteField0x27.h"
#include "game/Actor.h"
#include "game/ActorCode2AExtraData.h"

#include "game/SpawnMarkerDecalSlot.h"
#include "game/NotifyActorSoundEvent.h"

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
        ActorCode2AExtraData *extraData = actor->extraData;
    extraData->table = value;
}

/**
 * @note Address: 0x80074958
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Calls InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_2A), sets 2
 * fields on ctx's own extra-data buffer (`+0x24` = 4, `+0x27` = 0),
 * then calls SpawnMarkerDecalSlot with the global actor pool's own
 * `+0x1C` context, `ctx`, the extra-data pointer, and `ctx`'s own scale
 * X field. Sole caller (fn_8002DCD0, itself unnamed) not investigated -
 * real purpose/event meaning not confirmed, hence the Maybe prefix.
 */
void NotifyActorSoundEvent(Actor *ctx) {
        ActorCode2AExtraData *extraData;
    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_2A);
    extraData = ctx->extraData;
    extraData->state = 4;
    extraData->table = 0;
    SpawnMarkerDecalSlot((void *) g_scene->octree, ctx, ctx->scale.x);
}
