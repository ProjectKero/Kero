#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void fn_8008319C(s32 a, s32 b, s32 c, Vec *v1, Vec *v2);

/**
 * @note Address: 0x8002CF18
 * @note Size: 0x6C
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Builds 2 Vec3s (v1 from list[-6..-4], v2 from list[-3..-1]) and
 * forwards them plus g_actorManager's own +0xC field, list[-8], and
 * list[-7] to fn_8008319C (target not independently landed - signature
 * a working guess from this call site).
 */
void fn_8002CF18(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    Vec v1, v2;

    v1.x = *(f32 *) &args[-6];
    v1.y = *(f32 *) &args[-5];
    v1.z = *(f32 *) &args[-4];
    v2.x = *(f32 *) &args[-3];
    v2.y = *(f32 *) &args[-2];
    v2.z = *(f32 *) &args[-1];

    fn_8008319C(*(s32 *) ((u8 *) g_actorManager + 0xC), args[-8], args[-7], &v1, &v2);
}
