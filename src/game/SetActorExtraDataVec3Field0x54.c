#include <dolphin/types.h>
#include "game/MotionTrailBuffer.h"
#include "game/Actor.h"
#include "game/AppendMotionTrailActor.h"
#include "game/SetActorExtraDataVec3Field0x54.h"

extern MotionTrailBuffer g_motionTrailBuffer;

/**
 * @note Address: 0x8004D254
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Appends to g_motionTrailBuffer (see include/game/MotionTrailBuffer.h):
 * writes `actor` into `actorEntries` and `time` into the parallel
 * `floatEntries`, both indexed by the `ptrCount` counter, then
 * increments that counter. Needed both a struct-array-subscript access
 * (see kero_indexed_load_store_plateau) to fix a register tie-break AND
 * widening the loop-local `count` to `s32` (despite the field itself
 * being u16) to avoid MWCC re-masking the shift-by-2 as an explicit
 * 16-bit-source rlwinm. Address-contiguous with
 * SetActorExtraDataVec3Field0x54 below, fused into this file.
 */
void AppendMotionTrailActor(Actor *actor, f32 time) {
    s32 count = g_motionTrailBuffer.ptrCount;

    g_motionTrailBuffer.actorEntries[count] = actor;
    g_motionTrailBuffer.floatEntries[count] = time;

    count = g_motionTrailBuffer.ptrCount;
    g_motionTrailBuffer.ptrCount = count + 1;
}

/**
 * @note Address: 0x8004D280
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Writes 3 consecutive f32 fields (+0x54/+0x58/+0x5C, likely a Vec3)
 * into the actor's own extra-data buffer from a caller-supplied 3-float
 * array - same "Vec3 into extraData" shape as
 * game/SetActorExtraDataVec3Field0x18.c, but taking a pointer argument
 * instead of 3 separate argSlots values. Confirmed caller is
 * game/ActorEventHandlerCluster_8002E934.c's
 * OpForwardLookupPairResultToActorExtraDataVec3Field0x54.
 */
void SetActorExtraDataVec3Field0x54(Actor *actor, f32 *vec) {
    void *extraData = actor->extraData;
    *(f32 *) ((u8 *) extraData + 0x54) = vec[0];
    *(f32 *) ((u8 *) extraData + 0x58) = vec[1];
    *(f32 *) ((u8 *) extraData + 0x5C) = vec[2];
}
