#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>

extern void fn_80049E48(s32 a, Vec *b, f32 c);

/**
 * @note Address: 0x8002ED54
 * @note Size: 0x48
 *
 * Same shape as game/fn_8002EBD0.c, forwarding to fn_80049E48 instead.
 */
void fn_8002ED54(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    Vec v;

    v.x = *(f32 *) &args[-4];
    v.y = *(f32 *) &args[-3];
    v.z = *(f32 *) &args[-2];

    fn_80049E48(args[-5], &v, *(f32 *) &args[-1]);
}
