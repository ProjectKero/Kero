#include <dolphin/types.h>
#include <string.h>
#include "game/AllocActor.h"
#include "game/fn_8008787C.h"

/**
 * @note Address: 0x8008787C
 * @note Size: 0x94
 *
 * First-time decompile of a previously fully-unclaimed gap. Allocates
 * an actor of type 8 (`AllocActor(8, a, -1)`), sets its own +0x74
 * sub-object's own +0x4 byte to 0x1D (a per-instance "kind" tag),
 * zeroes a 0x24-byte block starting at that sub-object's own +0x10
 * offset, and stores (x, y, z) into that block's own +0x18/+0x1C/+0x20
 * fields (a Vec3 position, i.e. the sub-object's own +0x28/+0x2C/+0x30).
 * Real signature/argument roles already confirmed via
 * game/ActorEventHandlerCluster_8002A730.c's own MaybeForwardSoundParams5
 * caller (part of the batch-mined MaybeForwardSoundParamsN family -
 * "N ints/floats forwarded to a sound helper" per that file's own
 * comment, consistent with this spawning a positioned sound-emitter
 * actor). Real struct/field names/function name unconfirmed.
 */
s32 fn_8008787C(s32 a, f32 x, f32 y, f32 z) {
    void *obj = AllocActor(8, a, -1);
    u8 *sub = *(u8 **) ((u8 *) obj + 0x74);
    u8 *extra = sub + 0x10;

    sub[4] = 0x1D;
    memset(extra, 0, 0x24);
    *(f32 *) (extra + 0x18) = x;
    *(f32 *) (extra + 0x1C) = y;
    *(f32 *) (extra + 0x20) = z;

    return (s32) obj;
}
