#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_800B0D84(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x80029694
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. Same shape as MaybeForwardConditionalCall1
 * (game/ForwardConditionalCall1.c) - if list[-2] is non-zero, calls
 * fn_800B0D84(list[-2], list[-1], 0).
 */
void MaybeForwardConditionalCall2(ActorEventRecord *dest, s32 *list) {
    if (list[-2] != 0) {
        fn_800B0D84(list[-2], list[-1], 0);
    }
}
