#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8002F544(s32 a, u16 b, f32 c, s32 d);

/**
 * @note Address: 0x8002C218
 * @note Size: 0x38
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards list[-4] raw, list[-3]'s own +0x14 u16 field, list[-2]
 * (float), and list[-1] to fn_8002F544 (target not independently
 * landed - signature a working guess from this call site).
 */
void fn_8002C218(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_8002F544(args[-4], *(u16 *) ((u8 *) args[-3] + 0x14), *(f32 *) &args[-2], args[-1]);
}
