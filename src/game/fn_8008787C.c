#include <dolphin/types.h>
#include <string.h>
#include "game/AllocActor.h"
#include "game/fn_8008787C.h"
#include "game/Actor.h"
#include "game/ActorType8ExtraData.h"

/**
 * @note Address: 0x8008787C
 * @note Size: 0x94
 *
 * First-time decompile of a previously fully-unclaimed gap. Allocates
 * a type-8 actor (`AllocActor(8, a, -1)`), sets its extraData's own
 * `kind` field (game/ActorType8ExtraData.h) to 0x1D (a per-instance
 * tag), zeroes a 0x24-byte block starting at extraData+0x10, and
 * stores (x, y, z) into that block's own +0x18/+0x1C/+0x20 offsets -
 * ActorType8ExtraData's own `posX`/`posY`/`posZ` fields (+0x28/+0x2C/
 * +0x30). `sub`/`extra` kept as raw offset-cast pointers rather than
 * real struct-field access - retail reuses the SAME already-computed
 * `extra` pointer for the memset AND the 3 float stores, which struct-
 * field syntax on the typed extraData pointer doesn't reproduce (tried;
 * regressed to a real 21-diff residual). Real signature/argument roles
 * already confirmed via game/ActorEventHandlerCluster_8002A730.c's own
 * OpForwardSoundParams5 caller (part of the batch-mined
 * MaybeForwardSoundParamsN family - "N ints/floats forwarded to a
 * sound helper" per that file's own comment, consistent with this
 * spawning a positioned sound-emitter actor). Real function name
 * unconfirmed.
 */
s32 fn_8008787C(s32 a, f32 x, f32 y, f32 z) {
    Actor *obj = (Actor *) AllocActor(8, a, -1);
    u8 *sub = (u8 *) obj->extraData;
    u8 *extra = sub + 0x10;

    sub[4] = 0x1D;
    memset(extra, 0, 0x24);
    *(f32 *) (extra + 0x18) = x;
    *(f32 *) (extra + 0x1C) = y;
    *(f32 *) (extra + 0x20) = z;

    return (s32) obj;
}
