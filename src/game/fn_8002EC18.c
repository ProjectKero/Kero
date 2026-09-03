#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>

extern void fn_800741E8(s32 a, Vec *b, f32 c);

/**
 * @note Address: 0x8002EC18
 * @note Size: 0x48
 *
 * Byte-for-byte identical shape to game/fn_8002EBD0.c, forwarding to
 * fn_800741E8 instead.
 */
void fn_8002EC18(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    s32 a = args[-5];
    Vec v;

    v.x = *(f32 *) &args[-4];
    v.y = *(f32 *) &args[-3];
    v.z = *(f32 *) &args[-2];

    fn_800741E8(a, &v, *(f32 *) &args[-1]);
}
