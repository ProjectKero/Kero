#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8005B3BC(s32 a, f32 b);

/**
 * @note Address: 0x8002E5E8
 * @note Size: 0x28
 *
 * Forwards list[-2] and list[-1]-as-float to fn_8005B3BC. No result
 * stored.
 */
void fn_8002E5E8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_8005B3BC(args[-2], *(f32 *) &args[-1]);
}
