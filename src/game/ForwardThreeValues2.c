#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8007D644(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x8002D700
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. Forwards 3 argSlots values (see
 * game/ActorEventRecord.h) to a 3-arg target.
 */
void MaybeForwardThreeValues2(ActorEventRecord *dest, s32 *list) {
    fn_8007D644(list[-3], list[-2], list[-1]);
}
