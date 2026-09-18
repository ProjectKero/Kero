#include <dolphin/types.h>
#include <stddef.h>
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
 * stores (x, y, z) into that block's own `posX`/`posY`/`posZ` fields
 * (+0x28/+0x2C/+0x30). `extra` (= extraData+0x10) is kept as a real
 * pointer reused across the memset AND the 3 float stores, matching
 * retail's own compiled shape (switching those 3 stores to direct
 * `sub->posX`-style struct access instead of reusing `extra` regresses
 * to a real 21-diff residual - MWCC recomputes the address from the
 * struct base instead of reusing the already-live pointer). The 3
 * offsets are still tied to the real struct fields via
 * `offsetof(ActorType8ExtraData, posX) - 0x10` rather than bare magic
 * numbers, so they stay correct if the struct ever gets fields
 * inserted before `posX`. Real signature/argument roles already
 * confirmed via game/ActorEventHandlerCluster_8002A730.c's own
 * OpForwardSoundParams5 caller (part of the batch-mined
 * MaybeForwardSoundParamsN family - "N ints/floats forwarded to a
 * sound helper" per that file's own comment, consistent with this
 * spawning a positioned sound-emitter actor). Real function name
 * unconfirmed.
 */
s32 fn_8008787C(s32 a, f32 x, f32 y, f32 z) {
    Actor *obj = (Actor *) AllocActor(8, a, -1);
    ActorType8ExtraData *sub = (ActorType8ExtraData *) obj->extraData;
    u8 *extra = (u8 *) sub + 0x10;

    sub->kind = 0x1D;
    memset(extra, 0, 0x24);
    *(f32 *) (extra + (offsetof(ActorType8ExtraData, posX) - 0x10)) = x;
    *(f32 *) (extra + (offsetof(ActorType8ExtraData, posY) - 0x10)) = y;
    *(f32 *) (extra + (offsetof(ActorType8ExtraData, posZ) - 0x10)) = z;

    return (s32) obj;
}
