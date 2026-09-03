#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeSetSlotVec3Field(void *ctx, void *values, s32 mode);
extern f32 lbl_8029CFE0;

/**
 * @note Address: 0x8002EAF8
 * @note Size: 0x48
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. Builds a 3-float array {list[-2], 0.0f,
 * list[-1]} (likely an X/0/Z ground position) and forwards it to
 * MaybeSetSlotVec3Field(list[-4], values, list[-3]) - the previously
 * unidentified only direct `bl` caller noted in that file's own
 * comment.
 */
void MaybeForwardSlotGroundPosition(ActorEventRecord *dest, s32 *list) {
    f32 values[3];

    values[0] = *(f32 *) &list[-2];
    values[1] = lbl_8029CFE0;
    values[2] = *(f32 *) &list[-1];

    MaybeSetSlotVec3Field((void *) list[-4], values, list[-3]);
}
