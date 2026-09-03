#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void fn_80083540(s32 a, s32 b, s32 c, f32 d, f32 e, f32 f, f32 g, f32 h, s32 i);

/**
 * @note Address: 0x8002CFA8
 * @note Size: 0x4C
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards g_actorManager's own +0xC field, list[-8], list[-7],
 * list[-6..-2] (5 floats), and list[-1] to fn_80083540 (target not
 * independently landed - signature a working guess from this call
 * site).
 */
void fn_8002CFA8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_80083540(*(s32 *) ((u8 *) g_actorManager + 0xC), args[-8], args[-7], *(f32 *) &args[-6],
                *(f32 *) &args[-5], *(f32 *) &args[-4], *(f32 *) &args[-3], *(f32 *) &args[-2], args[-1]);
}
