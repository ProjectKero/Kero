#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void fn_80083E58(s32 a, s32 b, f32 c, f32 d, f32 e);

/**
 * @note Address: 0x8002D488
 * @note Size: 0x3C
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards g_actorManager's own +0xC field, list[-4], and list[-3..-1]
 * (3 floats) to fn_80083E58 (target not independently landed -
 * signature a working guess from this call site).
 */
void fn_8002D488(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_80083E58(*(s32 *) ((u8 *) g_actorManager + 0xC), args[-4], *(f32 *) &args[-3], *(f32 *) &args[-2],
                *(f32 *) &args[-1]);
}
