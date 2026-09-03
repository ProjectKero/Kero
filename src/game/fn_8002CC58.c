#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002CC58
 * @note Size: 0x4C
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * If either list[-4] (src) or list[-5] (dst) is NULL, returns
 * immediately. Otherwise adds src's own Vec3 at +0x38/+0x3C/+0x40 plus
 * list[-3..-1] into dst's own +0x38/+0x3C/+0x40.
 */
void fn_8002CC58(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *src = (u8 *) args[-4];
    u8 *dst = (u8 *) args[-5];

    if (src == NULL) {
        return;
    }
    if (dst == NULL) {
        return;
    }

    *(f32 *) (dst + 0x38) = *(f32 *) (src + 0x38) + *(f32 *) &args[-3];
    *(f32 *) (dst + 0x3C) = *(f32 *) (src + 0x3C) + *(f32 *) &args[-2];
    *(f32 *) (dst + 0x40) = *(f32 *) (src + 0x40) + *(f32 *) &args[-1];
}
