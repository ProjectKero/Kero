#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_800776DC(s32 a, f32 b);

/**
 * @note Address: 0x8002D9D4
 * @note Size: 0x28
 *
 * Forwards list[-2] and list[-1] reinterpreted directly as a float (no
 * conversion, same idiom as game/ForwardFloatTwoValues1.c) to
 * fn_800776DC. No result stored.
 */
void fn_8002D9D4(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_800776DC(args[-2], *(f32 *) &args[-1]);
}
