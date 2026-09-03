#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80032B20(s32 a, f32 b);

/**
 * @note Address: 0x8002F2C8
 * @note Size: 0x28
 *
 * Forwards list[-2] and list[-1]-as-float to fn_80032B20. No result
 * stored.
 */
void fn_8002F2C8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_80032B20(args[-2], *(f32 *) &args[-1]);
}
