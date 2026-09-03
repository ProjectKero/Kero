#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *fn_800CBF34(s32 a, s32 b, f32 c, s32 d, s32 e);

/**
 * @note Address: 0x8002B178
 * @note Size: 0x48
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards 5 argSlots
 * values (2 int, 1 float, 2 int, in that order) to fn_800CBF34 (target
 * not independently landed - signature a working guess from this call
 * site) and stores the returned pointer into record->result.
 */
void fn_8002B178(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    record->result = (s32) fn_800CBF34(args[-5], args[-4], *(f32 *) &args[-3], args[-2], args[-1]);
}
