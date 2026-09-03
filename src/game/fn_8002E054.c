#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80060B64(s32 a, s32 b, s32 c, f32 d, f32 e);

/**
 * @note Address: 0x8002E054
 * @note Size: 0x38
 *
 * Forwards list[-5], list[-4], list[-3] (raw) and list[-2], list[-1]
 * (reinterpreted as floats) to fn_80060B64. No result stored.
 */
void fn_8002E054(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_80060B64(args[-5], args[-4], args[-3], *(f32 *) &args[-2], *(f32 *) &args[-1]);
}
