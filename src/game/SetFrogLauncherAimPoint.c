#include <dolphin/types.h>

#include "game/Actor.h"
#include "game/FrogLauncherExtraData.h"
#include "game/SetFrogLauncherAimPoint.h"
#include "game/FrogLauncher.h"


/**
 * @note Address: 0x8004D280
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Copies the 3 floats at `vec` into the frog launcher's aim point
 * (extra data +0x54). Called by OpInitFrogLauncher.
 */
void SetFrogLauncherAimPoint(Actor *actor, f32 *vec) {
    FrogLauncherExtraData *extraData = actor->extraData;
    extraData->aimPoint.x = vec[0];
    extraData->aimPoint.y = vec[1];
    extraData->aimPoint.z = vec[2];
}

/**
 * @note Address: 0x8004D254
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Appends to g_motionTrailBuffer (see include/game/MotionTrailBuffer.h):
 * writes `actor` into `actorEntries` and `time` into the parallel
 * `floatEntries`, both indexed by the `ptrCount` counter, then
 * increments that counter.
 */
void AppendMotionTrailActor(Actor *actor, f32 time) {
    s32 count = g_motionTrailBuffer.ptrCount;

    g_motionTrailBuffer.actorEntries[count] = actor;
    g_motionTrailBuffer.floatEntries[count] = time;

    count = g_motionTrailBuffer.ptrCount;
    g_motionTrailBuffer.ptrCount = count + 1;
}
