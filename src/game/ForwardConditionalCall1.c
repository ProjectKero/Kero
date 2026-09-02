#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_800B0A70(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x80029660
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. If list[-2] is non-zero, calls
 * fn_800B0A70(list[-2], list[-1], 0) - a conditional 3-arg call with a
 * hardcoded 0 third argument.
 */
void MaybeForwardConditionalCall1(ActorEventRecord *dest, s32 *list) {
    if (list[-2] != 0) {
        fn_800B0A70(list[-2], list[-1], 0);
    }
}
