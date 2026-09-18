#include <dolphin/types.h>
#include <string.h>
#include "game/AllocActor.h"
#include "game/fn_8008787C.h"
#include "game/Actor.h"
#include "game/ActorType8ExtraData.h"

/**
 * @note Address: 0x8008787C
 * @note Size: 0x94
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. Allocates
 * a type-8 actor (`AllocActor(8, a, -1)`), sets its extraData's own
 * `kind` field (game/ActorType8ExtraData.h) to 0x1D (a per-instance
 * tag), then fills its kind-0x1D data (`ActorType8Kind1DData`, embedded
 * at extraData+0x10) - zeroes it, then stores (x, y, z) into its real
 * `posX`/`posY`/`posZ` fields. Real signature/argument roles already
 * confirmed via game/ActorEventHandlerCluster_8002A730.c's own
 * OpForwardSoundParams5 caller (part of the batch-mined
 * MaybeForwardSoundParamsN family - "N ints/floats forwarded to a
 * sound helper" per that file's own comment, consistent with this
 * spawning a positioned sound-emitter actor). Real function name
 * unconfirmed.
 */
Actor *fn_8008787C(s32 a, f32 x, f32 y, f32 z) {
    Actor *obj = (Actor *) AllocActor(8, a, -1);
    ActorType8ExtraData *sub = (ActorType8ExtraData *) obj->extraData;
    ActorType8Kind1DData *extra = (ActorType8Kind1DData *) ((u8 *) sub + 0x10);

    sub->kind = 0x1D;
    memset(extra, 0, sizeof(ActorType8Kind1DData));
    extra->posX = x;
    extra->posY = y;
    extra->posZ = z;

    return obj;
}
