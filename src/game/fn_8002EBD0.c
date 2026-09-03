#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>

extern void fn_80074188(s32 a, Vec *b, f32 c);

/**
 * @note Address: 0x8002EBD0
 * @note Size: 0x48
 *
 * Forwards list[-5], a Vec3 built from list[-4..-2], and list[-1] as a
 * float to fn_80074188. No result stored.
 */
void fn_8002EBD0(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    s32 a = args[-5];
    Vec v;

    v.x = *(f32 *) &args[-4];
    v.y = *(f32 *) &args[-3];
    v.z = *(f32 *) &args[-2];

    fn_80074188(a, &v, *(f32 *) &args[-1]);
}
