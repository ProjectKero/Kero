#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8008E9C0(s32 a, f32 b);

/**
 * @note Address: 0x8002CD78
 * @note Size: 0x28
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards list[-2] and list[-1] (float) to fn_8008E9C0 (target not
 * independently landed - signature a working guess from this call
 * site).
 */
void fn_8002CD78(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_8008E9C0(args[-2], *(f32 *) &args[-1]);
}
