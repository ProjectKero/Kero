#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_8008EA6C(s32 a, f32 b, s32 c, s32 d);

/**
 * @note Address: 0x8002CDD0
 * @note Size: 0x44
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards
 * list[-4] (int), list[-3] (float), list[-2] and list[-1] (int) to
 * fn_8008EA6C (target not independently landed - signature a working
 * guess from this call site) and stores the returned value into
 * record->result.
 */
void fn_8002CDD0(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    record->result = fn_8008EA6C(args[-4], *(f32 *) &args[-3], args[-2], args[-1]);
}
