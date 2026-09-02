#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

/**
 * @note Address: 0x80027754
 * @note Size: 0x4C
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. Adds a stored position (g_levelData's own
 * `+0x2DC/+0x2E0/+0x2E4` floats) to `list[-3..-1]` and stores the sum
 * into `list[-4]`'s own `+0x38/+0x3C/+0x40` fields. No-op if
 * `list[-4]` or g_levelData is NULL.
 */
void MaybeAddStatePositionOffsetToTarget(ActorEventRecord *dest, s32 *list) {
    void *target = (void *) list[-4];
    void *state;

    if (target == NULL) {
        return;
    }

    state = g_levelData;
    if (state == NULL) {
        return;
    }

    *(f32 *) ((u8 *) target + 0x38) = *(f32 *) ((u8 *) state + 0x2DC) + *(f32 *) &list[-3];
    *(f32 *) ((u8 *) target + 0x3C) = *(f32 *) ((u8 *) state + 0x2E0) + *(f32 *) &list[-2];
    *(f32 *) ((u8 *) target + 0x40) = *(f32 *) ((u8 *) state + 0x2E4) + *(f32 *) &list[-1];
}
