#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>

extern void fn_80049DC0(s32 a, Vec *b, f32 c);

/**
 * @note Address: 0x8002ED0C
 * @note Size: 0x48
 *
 * Same shape as game/fn_8002EBD0.c (list[-5], Vec3 from list[-4..-2],
 * list[-1] as float), forwarding to fn_80049DC0 instead.
 */
void fn_8002ED0C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    Vec v;

    v.x = *(f32 *) &args[-4];
    v.y = *(f32 *) &args[-3];
    v.z = *(f32 *) &args[-2];

    fn_80049DC0(args[-5], &v, *(f32 *) &args[-1]);
}
