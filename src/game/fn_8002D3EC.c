#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80088098(s32 a, s32 b, s32 c, s32 d);

/**
 * @note Address: 0x8002D3EC
 * @note Size: 0x34
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards list[-4], list[-3], list[-2], list[-1] to fn_80088098
 * (target not independently landed - signature a working guess from
 * this call site).
 */
void fn_8002D3EC(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_80088098(args[-4], args[-3], args[-2], args[-1]);
}
